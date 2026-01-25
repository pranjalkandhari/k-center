import csv

ADD_EXTRA_FILE = True

original_file = "../archive/output_without_rn_08.csv"
extra_file = "../archive/output_dec_2_app.csv"
final_file = "../archive/output.csv"

if (extra_file== ""):
    ADD_EXTRA_FILE = False

remove_algorithms = {}
remove_file = {""}

def read_and_clean_csv(path):
    """Read CSV and remove overflow columns caused by bad formatting."""
    with open(path, newline="") as f:
        reader = csv.DictReader(f)
        fieldnames = reader.fieldnames
        rows = []

        for row in reader:
            # Remove extra columns (stored under key None)
            row.pop(None, None)
            rows.append(row)

    return fieldnames, rows


# --- Step 1: read + filter original file ---
fieldnames, original_rows = read_and_clean_csv(original_file)

filtered_rows = [
    row for row in original_rows
    if row.get("filename") not in remove_file
]

if (ADD_EXTRA_FILE):
    # --- Step 2: read extra (correct) rows ---
    extra_fieldnames, extra_rows = read_and_clean_csv(extra_file)

    # --- Safety check: column match ---
    if extra_fieldnames != fieldnames:
        raise ValueError(
            "Column mismatch between original and extra CSV files.\n"
            f"Original: {fieldnames}\n"
            f"Extra:    {extra_fieldnames}"
        )

# --- Step 3: write merged output ---
with open(final_file, "w", newline="") as f:
    writer = csv.DictWriter(f, fieldnames=fieldnames)
    writer.writeheader()
    writer.writerows(filtered_rows)
    if (ADD_EXTRA_FILE):
        writer.writerows(extra_rows)

print("Merge complete.")
print(f"Removed algorithms: {remove_algorithms}")
print(f"Original file: {original_file}")
print(f"Extra file: {extra_file}")
print(f"Final output: {final_file}")
