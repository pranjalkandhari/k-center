from pathlib import Path
from flask import Flask, jsonify, request, render_template, abort, current_app
import math
import heapq
import math
import subprocess
import json
import os
import pickle
import shutil
from PIL import Image
from pyppeteer import launch
import asyncio
from multiprocessing import Process, Queue
import re
import pandas as pd

df = pd.read_csv('../output.csv')

# Display the first few rows
print(df.head())

video_count = 0

for file in df['file'].unique():
    for algorithm in df['algorithm'].unique():
        for k in df['k'].unique():
            for dynamic_setting in df['dynamic_setting'].unique():
                frame_count = 0
                for size in df['size'].unique():
                    # Filter the DataFrame for this combination
                    subset = df[
                        (df['file'] == file) &
                        (df['algorithm'] == algorithm) &
                        (df['k'] == k) &
                        (df['dynamic_setting'] == dynamic_setting) &
                        (df['size'] == size)
                    ]
                    
                    # Continue if such a subset does not exist:
                    if subset.empty:
                        continue

                    # Here we can make 1 frame as data exists. 
                    
                    # print(file, algorithm, k, dynamic_setting, size)
                    # print(subset['k_centers'].values)
                    frame_count += 1
                print(file, algorithm, k, dynamic_setting)
                print(frame_count)
                video_count += 1
                pass

# subset = df[(df['k'] == 200) & (df['size'] < 200)]
# print(subset)

print("video_count", video_count)