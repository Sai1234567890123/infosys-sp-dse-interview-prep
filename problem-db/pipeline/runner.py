"""Compile and test model-written C++: samples, then a random stress test against a brute force.

Every problem is tested as a stdin/stdout program:
  solution  = the program shown to the student (for LeetCode: class Solution + a small driver main)
  brute     = a slow, obviously-correct program reading the same input
  gen       = prints one small random input, seeded by argv[1]
  checker   = optional, for problems with many valid answers: checker <input> <answer> <reference> exits 0 if OK
"""
import os
import resource
import shutil
import subprocess
import tempfile

GXX = os.environ.get('GXX', 'g++')
CFLAGS = ['-std=c++17', '-O2', '-pipe']


def _limits():
    mem = 1024 * 1024 * 1024
    resource.setrlimit(resource.RLIMIT_AS, (mem, mem))
    resource.setrlimit(resource.RLIMIT_FSIZE, (64 << 20, 64 << 20))
    resource.setrlimit(resource.RLIMIT_NPROC, (512, 512))


def compile_cpp(src, path_noext):
    with open(path_noext + '.cpp', 'w', encoding='utf-8') as f:
        f.write(src)
    p = subprocess.run([GXX] + CFLAGS + ['-o', path_noext, path_noext + '.cpp'],
                       capture_output=True, text=True, timeout=120)
    return p.returncode == 0, p.stderr[-3000:]


def run(binary, inp, timeout=3.0, args=()):
    try:
        p = subprocess.run([binary] + list(args), input=inp, capture_output=True, text=True,
                           timeout=timeout, preexec_fn=_limits)
    except subprocess.TimeoutExpired:
        return None, 'time limit (%.1fs)' % timeout
    if p.returncode != 0:
        return None, 'runtime error (exit %d): %s' % (p.returncode, p.stderr[-500:])
    return p.stdout, ''


def _tok(s):
    return s.split()


def same(a, b):
    """Token compare; numbers that look like floats compare with 1e-6 tolerance."""
    ta, tb = _tok(a), _tok(b)
    if len(ta) != len(tb):
        return False
    for x, y in zip(ta, tb):
        if x == y:
            continue
        if x.lower() in ('yes', 'no') and x.lower() == y.lower():
            continue
        try:
            fx, fy = float(x), float(y)
        except ValueError:
            return False
        if ('.' not in x and '.' not in y) or abs(fx - fy) > 1e-6 * max(1.0, abs(fy)):
            return False
    return True


def short(s, n=600):
    s = s or ''
    return s if len(s) <= n else s[:n] + '...(cut)'


class Tester:
    def __init__(self, code, stress_runs=150):
        self.code = code
        self.stress_runs = stress_runs
        self.dir = tempfile.mkdtemp(prefix='pdb_')
        self.bins = {}

    def close(self):
        shutil.rmtree(self.dir, ignore_errors=True)

    def build(self):
        """Compile every part. Returns '' or an error message for the model."""
        for name in ('solution', 'brute', 'gen', 'checker'):
            src = (self.code.get(name) or '').strip()
            if not src:
                continue
            ok, err = compile_cpp(src, os.path.join(self.dir, name))
            if not ok:
                return 'compile error in %s:\n%s' % (name, err)
            self.bins[name] = os.path.join(self.dir, name)
        if 'solution' not in self.bins:
            return 'no solution code'
        return ''

    def check(self, inp, got, ref):
        if 'checker' in self.bins:
            fi, fo, fr = (os.path.join(self.dir, n) for n in ('c_in', 'c_out', 'c_ref'))
            for fn, s in ((fi, inp), (fo, got), (fr, ref)):
                with open(fn, 'w') as f:
                    f.write(s)
            out, err = run(self.bins['checker'], '', 10, (fi, fo, fr))
            return out is not None
        return same(got, ref)

    def samples(self, tests):
        for i, t in enumerate(tests):
            got, err = run(self.bins['solution'], t['input'])
            if got is None:
                return 'sample %d: %s\ninput:\n%s' % (i + 1, err, short(t['input']))
            if not self.check(t['input'], got, t['output']):
                return 'sample %d wrong answer\ninput:\n%s\nexpected:\n%s\ngot:\n%s' % (
                    i + 1, short(t['input']), short(t['output']), short(got))
        return ''

    def stress(self):
        """Returns (error, saved_cases). saved_cases = a few generated tests with the brute's answers."""
        if not ('brute' in self.bins and 'gen' in self.bins):
            return '', []
        saved = []
        for seed in range(1, self.stress_runs + 1):
            inp, err = run(self.bins['gen'], '', 5, (str(seed),))
            if inp is None:
                return 'generator failed with seed %d: %s' % (seed, err), saved
            ref, err = run(self.bins['brute'], inp, 10)
            if ref is None:
                return 'brute force failed on seed %d: %s\ninput:\n%s' % (seed, err, short(inp)), saved
            got, err = run(self.bins['solution'], inp)
            if got is None or not self.check(inp, got, ref):
                return ('stress test seed %d: solution and brute force disagree (either may be wrong)\n'
                        'input:\n%s\nbrute:\n%s\nsolution:\n%s' % (seed, short(inp), short(ref), short(got or err))), saved
            if len(saved) < 5 and len(inp) < 1500:
                saved.append({'input': inp, 'output': ref})
        return '', saved
