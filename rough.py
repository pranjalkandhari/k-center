import csv

filename = "output.csv"

total_max_dist = 0.0
count = 0

with open(filename, newline="") as f:
    reader = csv.DictReader(f)
    for row in reader:
        # skip empty or missing values safely
        if row["max_dist"] != "":
            val = float(row["max_dist"])
            total_max_dist += val
            count += 1

avg_max_dist = total_max_dist / count if count > 0 else 0.0

print(f"Total max_dist   : {total_max_dist}")
print(f"Average max_dist : {avg_max_dist}")
