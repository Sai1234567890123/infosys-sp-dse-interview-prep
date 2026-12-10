"""Tiny UI driver for the emulator test: find a view by text or description and tap it.
    python3 ui.py tap "అన్ని పాఠాలు"      (exit 1 if not found)
    python3 ui.py has "Display"
"""
import re, subprocess, sys, time, xml.etree.ElementTree as ET


def dump():
    subprocess.run(['adb', 'shell', 'uiautomator', 'dump', '/sdcard/ui.xml'], capture_output=True)
    out = subprocess.run(['adb', 'shell', 'cat', '/sdcard/ui.xml'], capture_output=True).stdout.decode('utf-8', 'replace')
    out = out[out.find('<?xml'):] if '<?xml' in out else out
    try:
        return ET.fromstring(out)
    except ET.ParseError:
        return None


def find(want):
    for _ in range(3):
        root = dump()
        if root is not None:
            for n in root.iter('node'):
                for k in ('content-desc', 'text'):
                    v = n.get(k) or ''
                    if v and (v == want or want in v):
                        return n
        time.sleep(1)
    return None


def main():
    cmd, want = sys.argv[1], sys.argv[2]
    n = find(want)
    if n is None:
        print(f'NOT FOUND: {want}'); sys.exit(1)
    if cmd == 'tap':
        x1, y1, x2, y2 = map(int, re.findall(r'\d+', n.get('bounds')))
        subprocess.run(['adb', 'shell', 'input', 'tap', str((x1 + x2) // 2), str((y1 + y2) // 2)])
    print(f'OK {cmd}: {want}')


main()
