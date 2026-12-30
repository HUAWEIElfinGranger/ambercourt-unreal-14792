from pathlib import Path
import hashlib
root=Path(__file__).resolve().parent.parent
items=(root/'SHA256SUMS.txt').read_text('utf8').splitlines()
if not items:raise ValueError('empty list')
for row in items:
    digest,rel=row.split('  ',1)
    p=(root/rel).resolve()
    if root not in p.parents or hashlib.sha256(p.read_bytes()).hexdigest()!=digest:raise ValueError(rel)
print('FILES PASS',len(items))
