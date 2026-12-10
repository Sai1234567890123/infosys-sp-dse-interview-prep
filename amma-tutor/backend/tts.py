"""Natural Telugu voice with dialects: Gemini TTS through Cloud Text-to-Speech (te-IN is GA).
The style prompt sets the accent (Telangana, Godavari/Coastal, Rayalaseema, Uttarandhra).
Replies are cached in memory, so repeated lesson lines cost nothing after the first time.
"""
import base64, collections, hashlib, logging, os

log = logging.getLogger('amma.tts')
TTS_MODEL = os.environ.get('TTS_MODEL', 'gemini-2.5-flash-tts')

DIALECTS = {
    'standard': 'standard, clear Telugu as spoken in Andhra Pradesh and Telangana',
    'telangana': 'the Telangana dialect of Telugu, the way people in Hyderabad and Warangal talk at home',
    'coastal': 'the Coastal Andhra (Godavari and Krishna districts) dialect of Telugu',
    'rayalaseema': 'the Rayalaseema dialect of Telugu, like people from Kurnool, Kadapa, Anantapur and Chittoor',
    'uttarandhra': 'the Uttarandhra (Srikakulam, Vizianagaram, Visakhapatnam) dialect of Telugu',
}
VOICES = {'female': 'Kore', 'male': 'Charon', 'female2': 'Aoede', 'male2': 'Puck'}

_client = None
_cache = collections.OrderedDict()


def synth(text, dialect='standard', voice='female', lang='te-IN'):
    """Returns MP3 bytes."""
    global _client
    key = hashlib.sha1(f'{text}|{dialect}|{voice}|{lang}'.encode()).hexdigest()
    if key in _cache:
        _cache.move_to_end(key)
        return _cache[key]
    from google.cloud import texttospeech as tts
    if _client is None:
        _client = tts.TextToSpeechClient()
    accent = DIALECTS.get(dialect, DIALECTS['standard'])
    if lang.startswith('en'):
        style = 'Say this slowly and clearly in Indian English, like a patient teacher, so a beginner can repeat it.'
    else:
        style = (f'Speak in {accent}. You are a loving, patient son or daughter explaining something to an elderly '
                 'mother. Warm, gentle, a little slow, clear pauses between steps. Natural spoken Telugu, not bookish.')
    r = _client.synthesize_speech(
        input=tts.SynthesisInput(text=text, prompt=style),
        voice=tts.VoiceSelectionParams(language_code=lang, name=VOICES.get(voice, 'Kore'), model_name=TTS_MODEL),
        audio_config=tts.AudioConfig(audio_encoding=tts.AudioEncoding.MP3))
    audio = r.audio_content
    _cache[key] = audio
    while len(_cache) > 400:
        _cache.popitem(last=False)
    return audio
