"""Utilities for loading run output data for analysis and plotting."""

K_VALUE = None
K_VALUE = 200

from pathlib import Path

import matplotlib.pyplot as plt
import pandas as pd
import numpy as np

# CSV produced by the run scripts; path is relative to repo root.
OUTPUT_CSV = Path(__file__).resolve().parent.parent / "archive" / "output.csv"
PLOTS_DIR = Path(__file__).resolve().parent / "plots"


def load_results(csv_path: Path = OUTPUT_CSV, *, skip_bad_rows: bool = True) -> pd.DataFrame:
    """Load the run outputs CSV into a DataFrame."""
    if skip_bad_rows:
        # Skip malformed rows (wrong column count) to keep analysis running.
        return pd.read_csv(csv_path, on_bad_lines="skip", engine="python")
    return pd.read_csv(csv_path)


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
        ax.plot(group["size"], group[y_col], marker="o", label=algorithm)

    ax.set_xlabel("Size")
    ax.set_ylabel(y_label)
    ax.set_title(title or f"{y_label} vs size per algorithm")
    ax.grid(True, alpha=0.3)
    ax.legend(title="Algorithm")
    fig.tight_layout()
    fig.savefig(save_path, dpi=200)
    plt.close(fig)
    return save_path


if __name__ == "__main__":
    df = load_results()
    metrics = [
        ("time_ms", "Average time (ms)", "time vs max file size per algorithm"),
        ("max_dist", "Average max dist", "max dist vs max file size per algorithm"),
        ("avg_dist", "Average avg dist", "avg dist vs max file size per algorithm"),
    ]
    for setting in ("incremental_setting", "decremental_setting"):
        for metric_col, y_label, stem in metrics:
            avg = average_metric_per_file_at_max_size(df, metric_col, dynamic_setting=setting, k_value=K_VALUE)
            if avg.empty:
                print(f"No data for setting '{setting}' and metric '{metric_col}', skipping.")
                continue
            filename = f"{metric_col}_vs_size_max_per_file_{setting}.png"
            if K_VALUE is not None:
                filename = f"{metric_col}_vs_size_max_per_file_{setting}_K_{K_VALUE}.png"
            output_file = plot_metric_vs_size(
                avg,
                y_col=metric_col,
                y_label=y_label,
                save_path=PLOTS_DIR / filename,
                title=f"{stem} ({setting})",
            )
            print(f"Saved plot to {output_file}")
