import os
import re
import cv2

def make_video_from_frames(folder_path, output_name="output_video.mp4", fps=3):
    # Get all files that look like frame_X.png
    files = [f for f in os.listdir(folder_path) if re.match(r"frame_(\d+)\.png$", f)]

    if not files:
        raise ValueError("No frames found in the folder with pattern frame_*.png")

    # Sort by the frame number (numeric, not lexicographic)
    files.sort(key=lambda x: int(re.search(r"frame_(\d+)\.png$", x).group(1)))

    # Read the first frame to get width and height
    first_frame_path = os.path.join(folder_path, files[0])
    frame = cv2.imread(first_frame_path)
    if frame is None:
        raise ValueError(f"Could not read first frame: {first_frame_path}")

    height, width, channels = frame.shape

    # Define the output video path (same folder)
    output_path = os.path.join(folder_path, output_name)

    # Define the codec and create VideoWriter object
    fourcc = cv2.VideoWriter_fourcc(*"mp4v")  # you can also try 'XVID'
    video_writer = cv2.VideoWriter(output_path, fourcc, fps, (width, height))

    for filename in files:
        frame_path = os.path.join(folder_path, filename)
        img = cv2.imread(frame_path)
        if img is None:
            print(f"Warning: could not read {frame_path}, skipping.")
            continue
        video_writer.write(img)

    video_writer.release()
    print(f"Video saved to: {output_path}")

# Example usage:
# make_video_from_frames("/path/to/your/folder", output_name="my_video.mp4", fps=30)
