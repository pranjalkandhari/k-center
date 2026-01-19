import csv
from pathlib import Path

N = 10
CSV_TO_PRINT = Path(__file__).resolve().parent.parent / "archive" / "output_without_rn_08.csv"

with open(CSV_TO_PRINT, newline="", encoding="utf-8") as f:
    reader = csv.reader(f)
    header = next(reader)      # first line
    rows = []

    for i, row in enumerate(reader):
        if i >= N:
            break
        rows.append(row)

print(header)
for r in rows:
    print(r)
