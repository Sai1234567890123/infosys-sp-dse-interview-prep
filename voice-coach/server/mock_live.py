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


async def run_mock(ws, run_tool, focus):
    await ws.send_json({'type': 'ready', 'model': 'mock'})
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
