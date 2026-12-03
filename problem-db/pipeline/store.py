"""Tiny storage layer: the same calls work on a local folder or a gs://bucket/prefix path."""
import json
import os

_gcs = None


def _client():
    global _gcs
    if _gcs is None:
        from google.cloud import storage  # imported lazily so local runs need no GCP libs
        _gcs = storage.Client()
    return _gcs


def _split(path):
    rest = path[len('gs://'):]
    bucket, _, key = rest.partition('/')
    return bucket, key


def join(base, *parts):
    return '/'.join([base.rstrip('/')] + [p.strip('/') for p in parts])


def exists(path):
    if path.startswith('gs://'):
        b, k = _split(path)
        return _client().bucket(b).blob(k).exists()
    return os.path.exists(path)


def read_text(path):
    if path.startswith('gs://'):
        b, k = _split(path)
        return _client().bucket(b).blob(k).download_as_text()
    with open(path, encoding='utf-8') as f:
        return f.read()


def write_text(path, text, content_type='application/json'):
    if path.startswith('gs://'):
        b, k = _split(path)
        _client().bucket(b).blob(k).upload_from_string(text, content_type=content_type)
        return
    os.makedirs(os.path.dirname(path) or '.', exist_ok=True)
    tmp = path + '.tmp'
    with open(tmp, 'w', encoding='utf-8') as f:
        f.write(text)
    os.replace(tmp, path)


def read_json(path):
    return json.loads(read_text(path))


def write_json(path, obj):
    write_text(path, json.dumps(obj, ensure_ascii=False))


def list_names(prefix):
    """All object/file paths under prefix (recursive)."""
    if prefix.startswith('gs://'):
        b, k = _split(prefix)
        return ['gs://%s/%s' % (b, bl.name) for bl in _client().list_blobs(b, prefix=k.rstrip('/') + '/')]
    out = []
    for root, _, files in os.walk(prefix):
        out += [os.path.join(root, f) for f in files if not f.endswith('.tmp')]
    return sorted(out)


def read_jsonl(path):
    return [json.loads(l) for l in read_text(path).splitlines() if l.strip()]
