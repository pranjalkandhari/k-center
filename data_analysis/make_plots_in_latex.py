#!/usr/bin/env python3
import os

# Configuration
ROOT_DIR = "plots"  # folder that contains your 5 subfolders
IMAGE_EXTS = (".png", ".pdf", ".jpg", ".jpeg")  # allowed image types


def nice_caption(name: str) -> str:
    """Create a human-friendly caption from a file or folder name."""
    base = os.path.splitext(name)[0]
    base = base.replace("_", " ")
    return base


def iter_images(root):
    """
    Yield (relative_dir, filename) for all images under root.
    Example: ("plots/all_size_all_files", "max_dist.png")
    """
    for dirpath, dirnames, filenames in os.walk(root):
        dirnames.sort()
        filenames.sort()
        for fname in filenames:
            ext = os.path.splitext(fname)[1].lower()
            if ext in IMAGE_EXTS:
                # dirpath is like "plots/subfolder"
                yield dirpath, fname


def main():
    for dirpath, fname in iter_images(ROOT_DIR):
        rel_path = os.path.join(dirpath, fname)
        # Make path LaTeX-friendly (forward slashes)
        rel_path = rel_path.replace(os.sep, "/")

        # For labels, use folder and file names in a stable way
        folder_name = os.path.basename(dirpath)
        file_stem = os.path.splitext(fname)[0]

        caption_text = nice_caption(f"{folder_name} - {file_stem}")

        print(f"% ================== {folder_name} / {fname} ==================")
        print(f"% TODO: Write about Figure~\\ref{{fig:{folder_name}:{file_stem}}} here.")
        print("% (Explain what this specific plot shows and the key takeaway.)")
        print(r"\begin{figure}[htbp]")
        print(r"    \centering")
        print(f"    \\includegraphics[width=0.9\\textwidth]{{{rel_path}}}")
        print(f"    \\caption{{{caption_text}}}")
        print(f"    \\label{{fig:{folder_name}:{file_stem}}}")
        print(r"\end{figure}")
        print()  # blank line between figures


main()