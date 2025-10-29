from flask import Flask, render_template, request, send_from_directory, url_for, abort
import os

app = Flask(__name__)

# ---------- Configuration ----------
BASE_VIDEO_DIR = "frames_and_videos"  # root folder containing all videos

# Dropdown data (strings, as requested)
FILE_LIST = ["rn_01", "rn_02"]              # e.g., ["rn_01", "rn_02"]
ALGORITHM_LIST = ["mdri", "alpha_algo"]     # e.g., ["mdri", "alpha_algo"]
K_LIST = ["1", "3", "5"]                    # strings, e.g., ["1", "3", "5"]
DYNAMIC_SETTING_LIST = ["incremental_setting", "decremental_setting"]

VIDEO_FILENAME = "video.mp4"  # fixed name per your spec


def list_all_video_paths(base_dir):
    """Return all video.mp4 file paths under base_dir (recursively)."""
    video_paths = []
    for root, dirs, files in os.walk(base_dir):
        for file in files:
            if file.lower() == "video.mp4":
                full_path = os.path.join(root, file)
                video_paths.append(full_path)
    return video_paths


def path_for_selection(f, algo, k, dyn):
    """Build the directory path for the selected combo."""
    return os.path.join(BASE_VIDEO_DIR, f, algo, k, dyn)


def combo_is_valid(f, algo, k, dyn):
    """Whitelist check so only known dropdown values are allowed."""
    return (
        f in FILE_LIST and
        algo in ALGORITHM_LIST and
        k in K_LIST and
        dyn in DYNAMIC_SETTING_LIST
    )


@app.route("/", methods=["GET", "POST"])
def index():
    # Determine current selections
    selected_file = FILE_LIST[0] if FILE_LIST else None
    selected_algo = ALGORITHM_LIST[0] if ALGORITHM_LIST else None
    selected_k = K_LIST[0] if K_LIST else None
    selected_dyn = DYNAMIC_SETTING_LIST[0] if DYNAMIC_SETTING_LIST else None

    if request.method == "POST":
        # Pull from form, but keep None if lists are empty
        selected_file = request.form.get("file") if FILE_LIST else None
        selected_algo = request.form.get("algorithm") if ALGORITHM_LIST else None
        selected_k = request.form.get("k") if K_LIST else None
        selected_dyn = request.form.get("dynamic_setting") if DYNAMIC_SETTING_LIST else None

        # If tampered values are posted, reset to first valid option to avoid confusion
        if FILE_LIST and selected_file not in FILE_LIST:
            selected_file = FILE_LIST[0]
        if ALGORITHM_LIST and selected_algo not in ALGORITHM_LIST:
            selected_algo = ALGORITHM_LIST[0]
        if K_LIST and selected_k not in K_LIST:
            selected_k = K_LIST[0]
        if DYNAMIC_SETTING_LIST and selected_dyn not in DYNAMIC_SETTING_LIST:
            selected_dyn = DYNAMIC_SETTING_LIST[0]

    # Check existence only if all lists are non-empty and selections exist
    video_exists = False
    video_url = None
    banner_message = None

    if all([FILE_LIST, ALGORITHM_LIST, K_LIST, DYNAMIC_SETTING_LIST,
            selected_file, selected_algo, selected_k, selected_dyn]):
        dir_path = path_for_selection(selected_file, selected_algo, selected_k, selected_dyn)
        file_path = os.path.join(dir_path, VIDEO_FILENAME)
        if os.path.exists(file_path):
            video_exists = True
            video_url = url_for(
                "serve_video",
                file=selected_file,
                algorithm=selected_algo,
                k=selected_k,
                dynamic_setting=selected_dyn
            )
        else:
            banner_message = "Frames for this combination do not exist"
    else:
        # One or more lists are empty → we can't locate anything
        banner_message = "Frames for this combination do not exist"

    return render_template(
        "index.html",
        FILE_LIST=FILE_LIST,
        ALGORITHM_LIST=ALGORITHM_LIST,
        K_LIST=K_LIST,
        DYNAMIC_SETTING_LIST=DYNAMIC_SETTING_LIST,
        selected_file=selected_file,
        selected_algo=selected_algo,
        selected_k=selected_k,
        selected_dyn=selected_dyn,
        video_exists=video_exists,
        video_url=video_url,
        banner_message=banner_message
    )


@app.route("/video")
def serve_video():
    # Get selections from query params
    f = request.args.get("file", "")
    algo = request.args.get("algorithm", "")
    k = request.args.get("k", "")
    dyn = request.args.get("dynamic_setting", "")

    # Validate to avoid directory traversal and ensure consistency
    if not combo_is_valid(f, algo, k, dyn):
        abort(404)

    dir_path = path_for_selection(f, algo, k, dyn)
    full_path = os.path.join(dir_path, VIDEO_FILENAME)
    if not os.path.exists(full_path):
        abort(404)

    return send_from_directory(directory=dir_path, path=VIDEO_FILENAME, as_attachment=False)

videos = list_all_video_paths(BASE_VIDEO_DIR)
print("Videos:")
for v in videos:
    print(v)

if __name__ == "__main__":
    # Run locally
    app.run(debug=True)
