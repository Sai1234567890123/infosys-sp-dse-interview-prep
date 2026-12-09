"""Quick rules that run on a finished speech fragment before the (slower) Gemini answer check.

Returns one of:
  "ignore"   - filler, a mic check or "give me a second": keep listening, save nothing
  "repeat"   - the candidate asked to hear the question again
  "advance"  - "skip" / "next question": save what we have and move on
  "complete" - an explicit pass ("I don't know"): save it as the answer
  "continue" - the sentence obviously isn't finished ("... and then"): keep listening
  None       - no rule applies: ask the model
"""
import re

FILLER = {'ah', 'ahem', 'alright', 'check', 'hello', 'hey', 'hi', 'hmm', 'mhm', 'mm', 'ok', 'okay', 'right',
          'so', 'sure', 'testing', 'uh', 'um', 'umm', 'well', 'yeah', 'yep', 'yes'}

_WHOLE = {
    'ignore': [r'(can|could|do) you hear me( now| clearly)?', r'(is )?(this|my mic) (working|on)',
               r'(just )?(a|one) (sec|second|moment|minute)', r'(please )?(let me think|hold on|wait)',
               r'give me (a )?(sec|second|moment|minute)( to think)?',
               r'(can|could) (i|you) (have|give me) (a|some) (sec|second|moment|time)( to think)?'],
    'advance': [r'(skip|pass)( this( one| question)?)?( please)?', r'(go to the )?next question( please)?',
                r'(let us|lets) move on'],
    'complete': [r'i (dont|do not) know( the answer)?', r'i (have|ve) no idea', r'i am not sure', r'im not sure'],
    'repeat': [r'(can|could|would) you (please )?(repeat|say that again)( the question| that| it)?( please)?',
               r'(please )?repeat( the question| that)?( please)?', r'(sorry )?what (was|is) the question( again)?',
               r'(sorry )?(come again|pardon)', r'say (it|that) again'],
}
_WHOLE = {k: re.compile('|'.join(f'(?:{p})' for p in v)) for k, v in _WHOLE.items()}
# an answer that stops on one of these is clearly still going
_TRAILING = re.compile(r"\b(and|and then|then|because|but|or|so that|which|like|for example|such as|"
                       r"the reason is|what i did was|what we did was|basically|so basically|first|the)$")


def words_of(text):
    return re.findall(r"[a-z0-9']+", text.lower().replace('’', "'"))


def quick_action(text):
    words = [w.replace("'", '') for w in words_of(text)]
    if not words:
        return 'ignore'
    joined = ' '.join(words)
    if all(w in FILLER or w.isdigit() for w in words):
        return 'ignore'
    for action in ('ignore', 'advance', 'complete', 'repeat'):
        if _WHOLE[action].fullmatch(joined):
            return action
    trimmed = re.sub(r'(\s+(um|uh|umm|hmm|mm))+$', '', joined)
    if _TRAILING.search(trimmed):
        return 'continue'
    return None


def offline_check(text):
    """Used when the Gemini check times out: real words count as an answer, filler doesn't."""
    real = [w for w in words_of(text) if w not in FILLER]
    if len(real) >= 3:
        return 'complete'
    if real and all(len(w) >= 3 or w.isdigit() for w in real):
        return 'complete'
    return 'continue'
