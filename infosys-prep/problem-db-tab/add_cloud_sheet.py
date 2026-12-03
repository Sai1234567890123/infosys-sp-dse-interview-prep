"""Write the "Cloud DB (new)" sheet (2nd sheet) of infosys_sp_dse_prep_full.xlsx from website/cloud_db.json.
Usage: python3 add_cloud_sheet.py CLOUD_DB_JSON XLSX"""
import json, sys, openpyxl
from openpyxl.styles import Font, PatternFill
src, xlsx = sys.argv[1], sys.argv[2]
import os
d = json.load(open(src, encoding='utf-8'))
if 'parts' in d:
    d['items'] = [x for nm in d['parts'] for x in json.load(open(os.path.join(os.path.dirname(src), nm), encoding='utf-8'))]
wb = openpyxl.load_workbook(xlsx)
if 'Cloud DB (new)' in wb.sheetnames:
    del wb['Cloud DB (new)']
ws = wb.create_sheet('Cloud DB (new)', 1)
cols = ['id', 'src', 'title', 'url', 'rating', 'difficulty', 'match_pct', 'prediction_index', 'nearest_infosys_question',
        'patterns', 'topics', 'brief', 'key_idea', 'steps', 'complexity', 'dry_run', 'notes', 'cpp', 'tests']
ws.append(['ID', 'Source', 'Title', 'Link', 'Rating', 'Difficulty', 'Match %', 'Prediction index',
           'Closest Infosys question', 'Patterns', 'Topics', 'Brief', 'Key idea', 'Steps', 'Complexity', 'Dry run',
           'Notes', 'C++', 'Tests'])
clean = lambda s: ''.join(c for c in s if c in '\t\n\r' or ord(c) >= 32)[:32000]
for r in d['items']:
    row = []
    for c in cols:
        v = r.get(c)
        if c == 'src':
            v = {'cf': 'Codeforces', 'lc': 'LeetCode'}.get(v, v)
        if isinstance(v, list):
            v = json.dumps(v, ensure_ascii=False) if c == 'tests' else ', '.join(v)
        row.append(clean(v) if isinstance(v, str) else v)
    ws.append(row)
for c in ws[1]:
    c.font = Font(bold=True, color='FFFFFF'); c.fill = PatternFill('solid', fgColor='1F4E78')
ws.freeze_panes = 'C2'; ws.auto_filter.ref = ws.dimensions
for col, w in zip('ABCDEFGHIJKLMNOPQRS', [11, 11, 34, 40, 8, 10, 9, 10, 40, 30, 28, 50, 50, 50, 22, 40, 40, 60, 40]):
    ws.column_dimensions[col].width = w
wb.save(xlsx)
print(ws.max_row - 1, 'rows written to', xlsx)
