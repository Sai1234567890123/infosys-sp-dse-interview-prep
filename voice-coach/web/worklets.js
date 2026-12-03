// AudioWorklet processors: microphone capture (to 16 kHz PCM) and playback with a
// pitch-preserving speed control (WSOLA time stretch), so 2x to 5x still sounds like a voice.

class MicCapture extends AudioWorkletProcessor {
  constructor() {
    super();
    this.ratio = sampleRate / 16000;
    this.pos = 0;
    this.buf = new Int16Array(640); // 40 ms at 16 kHz
    this.n = 0;
    this.on = true;
    this.port.onmessage = (e) => { if (e.data && 'on' in e.data) this.on = e.data.on; };
  }
  process(inputs) {
    const ch = inputs[0] && inputs[0][0];
    if (!ch) return true;
    // simple decimation with averaging (speech only, good enough for 16 kHz)
    let level = 0;
    while (this.pos < ch.length) {
      const i = Math.floor(this.pos);
      const j = Math.min(ch.length, Math.floor(this.pos + this.ratio));
      let s = 0;
      for (let k = i; k < Math.max(j, i + 1); k++) s += ch[k];
      s /= Math.max(1, j - i);
      level = Math.max(level, Math.abs(s));
      this.buf[this.n++] = Math.max(-32768, Math.min(32767, s * 32767));
      if (this.n === this.buf.length) {
        if (this.on) this.port.postMessage(this.buf.slice().buffer, []);
        this.n = 0;
      }
      this.pos += this.ratio;
    }
    this.pos -= ch.length;
    this.port.postMessage({ level });
    return true;
  }
}
registerProcessor('mic-capture', MicCapture);

class Player extends AudioWorkletProcessor {
  constructor() {
    super();
    this.speed = 1;
    this.N = 720;            // frame: 30 ms at 24 kHz
    this.Hs = this.N / 2;    // output hop
    this.tol = 240;          // search range for the best overlap
    this.win = new Float32Array(this.N);
    for (let i = 0; i < this.N; i++) this.win[i] = 0.5 - 0.5 * Math.cos(2 * Math.PI * i / this.N);
    this.reset();
    this.port.onmessage = (e) => {
      const d = e.data;
      if (d instanceof ArrayBuffer) this.push(d);
      else if (d.speed) { this.speed = d.speed; }
      else if (d.clear) this.reset();
      else if (d.flush) this.flushTail = true;
    };
  }
  reset() {
    this.inp = new Float32Array(0);  // unread input
    this.ip = 0;                     // nominal start of the next analysis frame (in this.inp)
    this.prev = -1;                  // actual start of the previous frame, -1 = none
    this.ola = new Float32Array(this.Hs);   // second half of the previous windowed frame
    this.out = [];                   // ready output chunks (Float32Array)
    this.outOff = 0;
    this.flushTail = false;
    this.playing = false;
  }
  push(ab) {
    const s16 = new Int16Array(ab);
    const f = new Float32Array(this.inp.length + s16.length);
    f.set(this.inp);
    for (let i = 0; i < s16.length; i++) f[this.inp.length + i] = s16[i] / 32768;
    this.inp = f;
    this.flushTail = false;
  }
  // produce output from input using WSOLA at this.speed
  stretch() {
    const N = this.N, Hs = this.Hs, Ha = Math.round(Hs * this.speed), inp = this.inp;
    let made = 0;
    while (made < 4) {
      let start = this.ip;
      if (this.prev >= 0) {
        const lo = Math.max(0, this.ip - this.tol), hi = this.ip + this.tol;
        if (hi + N > inp.length) break;            // wait for more audio
        const nat = this.prev + Hs;                  // natural continuation of the previous frame
        let best = -Infinity;
        for (let c = lo; c <= hi; c += 2) {
          let x = 0;
          for (let k = 0; k < Hs; k += 3) x += inp[nat + k] * inp[c + k];
          if (x > best) { best = x; start = c; }
        }
      } else if (start + N > inp.length) break;
      const frame = new Float32Array(Hs);
      for (let k = 0; k < Hs; k++) frame[k] = this.ola[k] + inp[start + k] * this.win[k];
      for (let k = 0; k < Hs; k++) this.ola[k] = inp[start + Hs + k] * this.win[Hs + k];
      if (this.prev >= 0) this.out.push(frame);
      this.prev = start;
      this.ip += Ha;
      made++;
    }
    // drop input we no longer need
    const keep = Math.max(0, Math.min(this.prev, this.ip - this.tol));
    if (keep > 24000) {
      this.inp = this.inp.slice(keep);
      this.ip -= keep; this.prev -= keep;
    }
  }
  process(_, outputs) {
    const o = outputs[0][0];
    if (this.speed === 1) {
      // straight playback (Live)
      let i = 0;
      while (i < o.length && this.inp.length) {
        const n = Math.min(o.length - i, this.inp.length);
        o.set(this.inp.subarray(0, n), i);
        this.inp = this.inp.subarray(n);
        i += n;
      }
      this.prev = -1; this.ip = 0;
      this.report(i > 0);
      return true;
    }
    let i = 0;
    while (i < o.length) {
      if (!this.out.length) {
        this.stretch();
        if (!this.out.length) {
          if (this.flushTail && this.ip < this.inp.length) {
            // end of the turn: play what is left without stretching
            const rest = this.inp.subarray(Math.max(0, this.prev + this.Hs));
            if (rest.length) this.out.push(rest.slice());
            this.inp = new Float32Array(0); this.ip = 0; this.prev = -1; this.ola.fill(0);
          }
          if (!this.out.length) break;
        }
      }
      const c = this.out[0];
      const n = Math.min(o.length - i, c.length - this.outOff);
      o.set(c.subarray(this.outOff, this.outOff + n), i);
      i += n; this.outOff += n;
      if (this.outOff >= c.length) { this.out.shift(); this.outOff = 0; }
    }
    this.report(i > 0);
    return true;
  }
  report(active) {
    if (active !== this.playing) { this.playing = active; this.port.postMessage({ playing: active }); }
  }
}
registerProcessor('player', Player);
