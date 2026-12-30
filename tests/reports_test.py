"""Run against the supplied sample records without changing the working inventory."""
import datetime, shutil, tempfile, subprocess
import sys
from pathlib import Path

root = Path(__file__).resolve().parents[1]
binary = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else root / "build" / "smartbiz"
with tempfile.TemporaryDirectory() as tmp:
    data = Path(tmp)/'data'
    data.mkdir()
    for name in ['products.txt','sales.txt']:
        shutil.copy(root/'sample-data'/name, data)
    def run(inputs):
        return subprocess.run([binary], cwd=tmp, input=inputs+'0\n',
                              text=True, capture_output=True, check=True, timeout=5).stdout
    result = run('10\n2026-02-29\n2026-12-29\n10\n2026-12-28\n11\n\n11\n2025-01-01\n')
    for expected in ['Invalid date', 'Transactions: 3   Revenue: K389.00   Gross profit: K122.00',
                     'Transactions: 0   Revenue: K0.00', 'Low stock: 3', 'No stock snapshot']:
        assert expected in result, expected
    day = datetime.date.today().isoformat()
    snapshot = data/f'stock-{day}.txt'
    assert snapshot.read_text() in result
    snapshot.rename(data/'stock-2025-01-01.txt')
    assert 'DAILY STOCK REPORT' in run('11\n2025-01-01\n')
    for key,col in [('1',1),('2',4),('3',5)]:
        rows = [line.split('|') for line in (root/'sample-data/products.txt').read_text().splitlines()]
        rows.sort(key=lambda r:r[col].lower() if col==1 else int(r[col]))
        output = run('12\n'+key+'\n')
        positions = [output.index(r[0]+' ') for r in rows]
        assert positions == sorted(positions)
    for name in ['products.txt','sales.txt']:
        assert (root/'sample-data'/name).read_bytes() == (data/name).read_bytes()
    print('Daily sales, stock snapshots, validation, all three sorts and data preservation passed.')
