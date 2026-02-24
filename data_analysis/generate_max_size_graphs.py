"""Utilities for loading run output data for analysis and plotting."""

K_VALUE = None
# K_VALUE = 500
FILES_TO_CONSIDER = ["rn_01.txt", "rn_02.txt", "rn_03.txt", "rn_04.txt", "rn_05.txt", "rn_06.txt", "rn_07.txt"] #

FILERS_ALGORITHMS = True
ALGORITHMS_TO_CONSIDER = ["alpha_approximate_gonzalez_algorithm", "decremental_algorithm", "dynamic_alpha_gon", "dynamic_mdri"]

USE_ALL_SIZE = False

ALGORITHM_TO_LEGEND_MAP = {
    "alpha_approximate_gonzalez_algorithm": "α-Approximate Gonzalez",
    "decremental_2_approx": "Decremental",
    "decremental_algorithm": "Decremental Heuristic",
    "dynamic_alpha_gon": "Fully Dynamic Heuristic",
    "dynamic_mdri": "Dynamic MDRI",
    "fully_dynamic": "Fully Dynamic",
    "fully_dynamic_bfs": "Fully Dynamic BFS",
    "mdri": "MDRI",
}

ALGORITHM_TO_COLOR_MAP = {
    "alpha_approximate_gonzalez_algorithm": "#1f77b4",  # blue
    "decremental_2_approx":                "#ff7f0e",  # orange
    "decremental_algorithm":               "#2ca02c",  # green
    "dynamic_alpha_gon":                   "#d62728",  # red
    "dynamic_mdri":                        "#9467bd",  # purple
    "fully_dynamic":                       "#8c564b",  # brown
    "fully_dynamic_bfs":                   "#e377c2",  # pink
    "mdri":                                "#7f7f7f",  # gray
}

from pathlib import Path

import matplotlib.pyplot as plt
import pandas as pd
import numpy as np

# CSV produced by the run scripts; path is relative to repo root.
OUTPUT_CSV = Path(__file__).resolve().parent.parent / "archive" / "output.csv"
PLOTS_DIR = Path(__file__).resolve().parent / "plots"


OUTPUT_PARQUET = OUTPUT_CSV.with_suffix(".parquet")

def load_results(*, use_parquet: bool = True, skip_bad_rows: bool = True) -> pd.DataFrame:
    """
    Load the run outputs into a DataFrame.

    If use_parquet is True and the Parquet file exists, load that (fast).
    Otherwise, fall back to the CSV.
    """
    if use_parquet and OUTPUT_PARQUET.exists():
        return pd.read_parquet(OUTPUT_PARQUET)

    # Fallback: CSV
    if skip_bad_rows:
        return pd.read_csv(OUTPUT_CSV, on_bad_lines="skip", engine="python")
    return pd.read_csv(OUTPUT_CSV)


def average_metric_per_file_at_max_size(
    df: pd.DataFrame, metric_col: str, *, dynamic_setting: str | None = None, k_value: int | None = None,
) -> pd.DataFrame:
    """For each file, use its max size on x-axis and average metric across that file on y-axis."""
    df = df.copy()

    if k_value is not None:
        df["k"] = pd.to_numeric(df["k"], errors="coerce")
        df = df[df["k"] == k_value]

    if dynamic_setting is not None:
        df = df[df["dynamic_setting"] == dynamic_setting]

    # Normalize numeric columns.
    df["size"] = pd.to_numeric(df["size"], errors="coerce")
    df[metric_col] = pd.to_numeric(df[metric_col], errors="coerce")
    df[metric_col] = df[metric_col].replace([np.inf, -np.inf], np.nan)
    df = df.dropna(subset=["size", metric_col, "filename"])

    # Max size per file.
    max_size_per_file = df.groupby("filename", as_index=False)["size"].max().rename(columns={"size": "max_size"})

    # Average metric across all rows per algorithm and file.
    avg_metric_per_file = (
        df.groupby(["algorithm", "filename"], as_index=False)[metric_col].mean().rename(columns={metric_col: "avg_metric"})
    )

    # Attach the max size for that file.
    merged = avg_metric_per_file.merge(max_size_per_file, on="filename", how="left")
    merged = merged.rename(columns={"max_size": "size", "avg_metric": metric_col})
    return merged.sort_values(["algorithm", "size"])


def plot_metric_vs_size(
    avg_df: pd.DataFrame, *, y_col: str, y_label: str, save_path: Path | None = None, title: str | None = None
) -> Path:
    """Plot average metric vs size with one line per algorithm."""
    save_path = save_path or (PLOTS_DIR / f"{y_col}_vs_size.png")
    save_path.parent.mkdir(parents=True, exist_ok=True)

    fig, ax = plt.subplots(figsize=(8, 5))
    for algorithm, group in avg_df.groupby("algorithm"):
        group = group.sort_values("size")
        ax.plot(group["size"], group[y_col], marker = "o", label=ALGORITHM_TO_LEGEND_MAP[algorithm], 
                color = ALGORITHM_TO_COLOR_MAP[algorithm])

    ax.set_xlabel("Maximum size of the graph")
    ax.set_ylabel(y_label)
    ax.set_title(title or f"{y_label} vs maximum graph size per algorithm")
    ax.grid(True, alpha=0.3)
    ax.legend(title="Algorithm")
    fig.tight_layout()
    fig.savefig(save_path, dpi=200)
    plt.close(fig)
    return save_path

def metric_vs_all_sizes(
    df: pd.DataFrame,
    metric_col: str,
    *,
    dynamic_setting: str | None = None,
    k_value: int | None = None,
) -> pd.DataFrame:
    """Use all size values on x-axis and the raw metric values on y-axis."""
    df = df.copy()

    # Filter by k if requested.
    if k_value is not None:
        df["k"] = pd.to_numeric(df["k"], errors="coerce")
        df = df[df["k"] == k_value]

    # Filter by dynamic setting if requested.
    if dynamic_setting is not None:
        df = df[df["dynamic_setting"] == dynamic_setting]

    # Normalize numeric columns.
    df["size"] = pd.to_numeric(df["size"], errors="coerce")
    df[metric_col] = pd.to_numeric(df[metric_col], errors="coerce")
    df[metric_col] = df[metric_col].replace([np.inf, -np.inf], np.nan)

    # Drop rows with missing key fields.
    df = df.dropna(subset=["size", metric_col, "algorithm"])

    # Keep only what plotting needs: algorithm, size, metric.
    return df[["algorithm", "size", metric_col]].sort_values(["algorithm", "size"])

if __name__ == "__main__":
    df = load_results()
    print(df["filename"].unique())
    print(df["k"].unique())
    # df = df[df["filename"].isin(FILES_TO_CONSIDER)]
    # if (FILERS_ALGORITHMS):
    #     df = df[df["algorithm"].isin(ALGORITHMS_TO_CONSIDER)]
    # metrics = [
    #     ("time_ms", "Time (ms)", "time vs graph size"),
    #     ("max_dist", "Maximum dist", "max dist vs graph size"),
    #     # ("avg_dist", "Average avg dist", "avg dist vs max file size per algorithm"),
    # ]
    # for setting in ("incremental_setting", "decremental_setting"):
    #     for metric_col, y_label, stem in metrics:
    #         avg = None
    #         if USE_ALL_SIZE:
    #             avg = metric_vs_all_sizes(
    #                 df,
    #                 metric_col,
    #                 dynamic_setting=setting,
    #                 k_value=K_VALUE,
    #             )
    #         else:
    #             avg = average_metric_per_file_at_max_size(
    #                 df,
    #                 metric_col,
    #                 dynamic_setting=setting,
    #                 k_value=K_VALUE,
    #             )
            
    #         if avg.empty:
    #             print(f"No data for setting '{setting}' and metric '{metric_col}', skipping.")
    #             continue
    #         filename = f"{metric_col}_vs_max_size_{setting}.png"
    #         if K_VALUE is not None:
    #             filename = f"{metric_col}_vs_max_size_{setting}_K_{K_VALUE}.png"
    #         output_file = plot_metric_vs_size(
    #             avg,
    #             y_col=metric_col,
    #             y_label=y_label,
    #             save_path=PLOTS_DIR / filename,
    #             title=f"{stem} ({setting})",
    #         )
    #         print(f"Saved plot to {output_file}")
