import pandas as pd

df = pd.read_csv("../archive/output.csv", on_bad_lines="skip", engine="python")
df.to_parquet("../archive/output.parquet", compression="snappy")