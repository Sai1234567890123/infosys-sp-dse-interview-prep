"""Tests for the turn rules and the interviewer's answer flow, with a fake session and room (no LiveKit needed).
Run: python -m unittest test_worker.py"""
import asyncio, json, types, unittest
from unittest import mock

from turn_rules import offline_check, quick_action


class Rules(unittest.TestCase):
    def test_quick(self):
        cases = {'um': 'ignore', 'can you hear me': 'ignore', 'give me a second to think': 'ignore',
                 'next question please': 'advance', 'skip': 'advance', "I don't know": 'complete',
                 'could you repeat the question': 'repeat', 'sorry what was the question': 'repeat',
                 'I built it with Redis and then': 'continue', 'we cached it because': 'continue',
                 'I used Redis for caching': None, 'Hash map': None}
        for text, want in cases.items():
            self.assertEqual(quick_action(text), want, text)

    def test_offline(self):
        self.assertEqual(offline_check('I used a hash map'), 'complete')
        self.assertEqual(offline_check('BFS'), 'complete')
        self.assertEqual(offline_check('uh ok'), 'continue')


class FakeHandle:
    def __init__(self): self.f = asyncio.get_event_loop().create_future(); self.f.set_result(None)
    def done(self): return True
    def exception(self): return None
    def add_done_callback(self, cb): cb(self)
    async def wait_for_playout(self): return None


class FakeSession:
    def __init__(self): self.said, self.user_state = [], 'listening'
    def say(self, text, **kw): self.said.append(text); return FakeHandle()


class FakeRoom:
    def __init__(self):
        self.sent = []
        async def publish_data(payload, **kw): self.sent.append(json.loads(payload))
        self.local_participant = types.SimpleNamespace(publish_data=publish_data)


def make(answers=()):
    import interviewer
    saved = []
    async def api(method, body=None):
        saved.append(body); return {'saved': True}
    plan = {'identity': 'cand', 'questions': [{'text': 'Q one?'}, {'text': 'Q two?'}], 'answers': list(answers), 'minutes': 10}
    checker = mock.MagicMock()
    ag = interviewer.Interviewer(FakeRoom(), plan, api, checker)
    sess = FakeSession()
    return ag, sess, saved


def msg(text):
    return types.SimpleNamespace(text_content=text)


class Flow(unittest.IsolatedAsyncioTestCase):
    async def run_turn(self, ag, text):
        from livekit.agents.llm import StopResponse
        with self.assertRaises(StopResponse):
            await ag.on_user_turn_completed(None, msg(text))
        await asyncio.sleep(0)

    async def test_full_interview(self):
        ag, sess, saved = make()
        with mock.patch.object(type(ag), 'session', new_callable=mock.PropertyMock, return_value=sess):
            await ag.ask(first=True)
            self.assertIn('Q one?', sess.said[-1])
            await self.run_turn(ag, 'um')                         # filler: nothing saved
            self.assertEqual(saved, [])
            await self.run_turn(ag, 'I designed the schema and then')  # unfinished: held
            self.assertEqual(ag.held, 'I designed the schema and then')
            ag.judge = mock.AsyncMock(return_value='complete')
            await self.run_turn(ag, 'indexed the user id column')       # finished: both pieces saved together
            self.assertEqual(saved[-1], {'index': 0, 'text': 'I designed the schema and then indexed the user id column'})
            self.assertEqual(ag.index, 1)
            self.assertIn('Q two?', sess.said[-1])
            await self.run_turn(ag, 'can you repeat that')
            self.assertIn('again', sess.said[-1])
            await self.run_turn(ag, 'next question')                    # explicit skip saves and finishes
            await asyncio.sleep(0.01)
            self.assertEqual(saved[-1]['index'], 1)
            kinds = [m['kind'] for m in ag.room.sent]
            self.assertIn('complete', kinds)
            self.assertTrue(ag.finished)

    async def test_resume_after_reconnect(self):
        ag, sess, saved = make(answers=['first answer'])
        self.assertEqual(ag.index, 1)

    async def test_speech_resumed_during_check(self):
        ag, sess, saved = make()
        with mock.patch.object(type(ag), 'session', new_callable=mock.PropertyMock, return_value=sess):
            await ag.ask()
            async def slow(text):
                ag.voice_turns += 1  # the candidate started talking while we were checking
                return 'complete'
            ag.judge = slow
            await self.run_turn(ag, 'I used Kafka for the queue')
            self.assertEqual(saved, [])
            self.assertEqual(ag.held, 'I used Kafka for the queue')

    async def test_finish_button_is_idempotent(self):
        ag, sess, saved = make()
        with mock.patch.object(type(ag), 'session', new_callable=mock.PropertyMock, return_value=sess):
            await ag.ask()
            ag.held = 'my answer'
            req = types.SimpleNamespace(caller_identity='cand', payload='0')
            r1 = await ag.rpc_finish(req)
            r2 = await ag.rpc_finish(req)
            self.assertEqual(r1, r2)
            self.assertEqual(len(saved), 1)
            from livekit import rtc
            with self.assertRaises(rtc.RpcError):
                await ag.rpc_finish(types.SimpleNamespace(caller_identity='someone-else', payload='1'))


if __name__ == '__main__':
    unittest.main()
