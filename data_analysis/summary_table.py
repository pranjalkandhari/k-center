from pathlib import Path
import pandas as pd
import numpy as np

# Paths
OUTPUT_CSV = Path(__file__).resolve().parent.parent / "archive" / "output.csv"
OUTPUT_PARQUET = OUTPUT_CSV.with_suffix(".parquet")

FILES_TO_CONSIDER = [
    "rn_01.txt",
    "rn_02.txt",
    "rn_03.txt",
    "rn_04.txt",
    "rn_05.txt",
]


def load_results(*, use_parquet: bool = True, skip_bad_rows: bool = True) -> pd.DataFrame:
    """
    Load the run outputs into a DataFrame.

    If use_parquet is True and the Parquet file exists, load that (fast).
    Otherwise, fall back to the CSV.
    """
    if use_parquet and OUTPUT_PARQUET.exists():
        return pd.read_parquet(OUTPUT_PARQUET)

    if skip_bad_rows:
        return pd.read_csv(OUTPUT_CSV, on_bad_lines="skip", engine="python")
    return pd.read_csv(OUTPUT_CSV)


def make_summary_table(
    df: pd.DataFrame,
    *,
    dynamic_setting: str | None = None,
    k_value: int | None = None,
    files_to_consider: list[str] | None = None,
) -> pd.DataFrame:
    """
    Returns a table with:
        algorithm | Average max distance | Average time (ms)
    """

    df = df.copy()

    # Filter by k if requested
    if k_value is not None:
        df["k"] = pd.to_numeric(df["k"], errors="coerce")
        df = df[df["k"] == k_value]

    # Filter by dynamic setting if requested
    if dynamic_setting is not None:
        df = df[df["dynamic_setting"] == dynamic_setting]
    
    # Filter by filenames if requested
    if files_to_consider is not None:
        df = df[df["filename"].isin(files_to_consider)]

    # Clean numeric columns
    df["max_dist"] = pd.to_numeric(df["max_dist"], errors="coerce")
    df["time_ms"] = pd.to_numeric(df["time_ms"], errors="coerce")

    df["max_dist"] = df["max_dist"].replace([np.inf, -np.inf], np.nan)
    df["time_ms"] = df["time_ms"].replace([np.inf, -np.inf], np.nan)

    df = df.dropna(subset=["algorithm", "max_dist", "time_ms"])

    # Group by algorithm and compute averages
    summary = (
        df.groupby("algorithm", as_index=False)
        .agg(
            avg_max_dist=("max_dist", "mean"),
            avg_time_ms=("time_ms", "mean"),
        )
        .sort_values("avg_max_dist")
    )

    # Rename columns for nicer output
    summary = summary.rename(
        columns={
            "algorithm": "Algorithm",
            "avg_max_dist": "Average max distance",
            "avg_time_ms": "Average time (ms)",
        }
    )

    return summary


if __name__ == "__main__":
    df = load_results()
    dynamic_setting = "decremental_setting"
    table = make_summary_table(
        df,
        dynamic_setting=dynamic_setting,  # or "decremental_setting"
        k_value=None,  # or None
        files_to_consider=FILES_TO_CONSIDER,
    )

    print("\nSummary Table:\n")
    latex_code = table.to_latex(
        index=False,
        float_format="%.2f",
        caption="Average max distance and runtime per algorithm.",
        label=f"tab:algorithm_summary_{dynamic_setting}",
        bold_rows=False,
    )

    print(latex_code)