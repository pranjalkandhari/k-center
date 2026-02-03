import pandas as pd

# Load CSVs
df1 = pd.read_csv("../archive/output_old.csv")
df2 = pd.read_csv("../archive/output_to_update.csv")

MERGED_FILE = "../archive/merged.csv"

# Columns that uniquely identify a row
key_cols = [
    "filename",
    "algorithm",
    "k",
    "dynamic_setting",
    "size",
    "random_run_id"
]

# Set index to keys
df1 = df1.set_index(key_cols)
df2 = df2.set_index(key_cols)

# Update df1 with df2 (replaces existing rows)
df1.update(df2)

# Add rows that exist only in df2
df_final = pd.concat([df1, df2[~df2.index.isin(df1.index)]])

# Reset index and save
df_final = df_final.reset_index()
df_final.to_csv(MERGED_FILE, index=False)
