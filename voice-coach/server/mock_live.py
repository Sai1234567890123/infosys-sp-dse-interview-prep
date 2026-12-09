"""Fake Live model for local testing (MOCK_LIVE=1): no Google account needed.

It answers typed text by running the real search tool, sends a transcript and a short tone so
the browser's audio path (and the speed control) can be checked end to end.
"""
import json, math, struct
from fastapi import WebSocketDisconnect


def tone(seconds=1.2, rate=24000):
    out = bytearray()
    for i in range(int(seconds * rate)):
        f = 220 + 220 * i / (seconds * rate)  # rising pitch so speed changes are audible
        out += struct.pack('<h', int(6000 * math.sin(2 * math.pi * f * i / rate)))
    return bytes(out)


async def run_mock(ws, run_tool, focus, recorder=None, kb=None, interview_tool=None):
    await ws.send_json({'type': 'ready', 'model': 'mock', 'interview': bool(recorder)})
    if recorder:
        await run_mock_interview(ws, recorder, kb, interview_tool)
        return
    audio_bytes = 0
    try:
        while True:
            msg = await ws.receive()
            if msg.get('type') == 'websocket.disconnect':
                return
            if msg.get('bytes'):
                audio_bytes += len(msg['bytes'])
                if audio_bytes >= 16000 * 2 * 2:  # every ~2 s of mic audio
                    audio_bytes = 0
                    await ws.send_json({'type': 'transcript', 'who': 'you', 'text': '(mock heard 2 seconds of audio)'})
                continue
            m = json.loads(msg.get('text') or '{}')
            q = m.get('text') if m.get('type') == 'text' else (m.get('id') if m.get('type') == 'focus' else None)
            if not q:
                continue
            res, _ = run_tool('search_problems', {'query': q, 'k': 3}, set())
            await ws.send_json({'type': 'tool', 'name': 'search_problems', 'args': {'query': q}})
            top = res['results'][:1]
            if top:
                _, cards = run_tool('get_problem', {'id': top[0]['id']}, set())
                await ws.send_json({'type': 'cards', 'items': cards})
                text = f"Mock coach: the closest problem is {top[0]['id']}, {top[0].get('title', '')}. Key idea: {top[0].get('key_idea', '')}"
            else:
                text = 'Mock coach: nothing found.'
            await ws.send_json({'type': 'transcript', 'who': 'coach', 'text': text})
            await ws.send_bytes(tone())
            await ws.send_json({'type': 'turn_complete'})
    except WebSocketDisconnect:
        return


async def run_mock_interview(ws, rec, kb, interview_tool=None):
    """Fake interviewer: walks through the planned questions, one per candidate reply."""
    from interviews import public_question, kind_of
    qs = rec.rec['questions']
    step = 0
    resume = kind_of(rec.rec) == 'resume'

    async def say(text):
        await ws.send_json({'type': 'transcript', 'who': 'coach', 'text': text})
        rec.add('coach', text)
        await ws.send_bytes(tone(0.4))
        await ws.send_json({'type': 'turn_complete'})
        rec.flush()

    await say(f"Mock interviewer: hello! We have {len(qs)} question(s). Please introduce yourself.")
    try:
        while True:
            msg = await ws.receive()
            if msg.get('type') == 'websocket.disconnect':
                return
            if msg.get('bytes'):
                continue
            m = json.loads(msg.get('text') or '{}')
            if m.get('type') == 'code':
                rec.code(m.get('text', ''), m.get('note', ''))
                await say('Mock interviewer: thanks for the code. What is its time complexity?')
                continue
            if m.get('type') == 'nudge' and m.get('what') == 'done':
                await say('Mock interviewer: thanks, got it.')
                continue
            nudge_next = m.get('type') == 'nudge' and m.get('what') == 'next'
            if not nudge_next and (m.get('type') != 'text' or not m.get('text') or m['text'].startswith('(Time')):
                continue
            if not nudge_next:
                rec.add('you', m['text'])
                rec.flush()
            if resume:
                await ws.send_json({'type': 'tool', 'name': 'next_question', 'args': {}})
                res, cards = interview_tool('next_question', {}, rec)
                if cards:
                    await ws.send_json({'type': 'cards', 'items': cards})
                if res.get('none_left'):
                    await say('Mock interviewer: that is all, thank you!')
                    interview_tool('end_interview', {}, rec)
                    await ws.send_json({'type': 'interview_over', 'reason': 'done'})
                else:
                    await say(f"Mock interviewer: question {res['number']}. {res['question']}")
                continue
            if step < len(qs):
                d = kb.get(qs[step]['id'])
                await ws.send_json({'type': 'tool', 'name': 'show_question', 'args': {'id': d['id']}})
                await ws.send_json({'type': 'cards', 'items': [public_question(d)]})
                await say(f"Mock interviewer: question {step + 1}, {d.get('title', '')}. What is your approach?")
                step += 1
            else:
                await say('Mock interviewer: that is all, thank you!')
                await ws.send_json({'type': 'tool', 'name': 'end_interview', 'args': {}})
                await ws.send_json({'type': 'interview_over', 'reason': 'done'})
    except WebSocketDisconnect:
        return
