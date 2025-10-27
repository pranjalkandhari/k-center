import pandas as pd
import os
import asyncio
from pyppeteer import launch
from pathlib import Path

import sys
# Get absolute path to ../utils
current_dir = os.path.dirname(__file__)
utils_path = os.path.abspath(os.path.join(current_dir, "../utils"))
sys.path.append(utils_path)

from input_output import input_graph_and_node_coordinates

BASE_OUTPUT_FOLDER = os.path.join("frames_and_videos")
CSV_FILE_PATH = os.path.join("..", "output.csv")
BASE_INPUT_FOLDER = os.path.join("..", "data", "road_networks", "sequenceable_graphs")


MOCK_DATA = {
    "vertices": [
        {"node_id": 0, "lat": 47.665, "lon": 9.170, "highlighted": True},
        {"node_id": 1, "lat": 47.666, "lon": 9.172, "highlighted": False},
        {"node_id": 2, "lat": 47.667, "lon": 9.174, "highlighted": False},
        {"node_id": 3, "lat": 47.668, "lon": 9.176, "highlighted": True},
        {"node_id": 4, "lat": 47.669, "lon": 9.178, "highlighted": False},
    ],
    "edges": [
        {"source": 0, "target": 1},
        {"source": 1, "target": 2},
        {"source": 2, "target": 3},
        {"source": 3, "target": 4},
        {"source": 0, "target": 4},
    ],
}

MOCK_DATA = {
    "vertices": [
        {"node_id": 100, "lat": 47.665, "lon": 9.170, "highlighted": True},
        # {"node_id": 11, "lat": 47.666, "lon": 9.172, "highlighted": False},
        # {"node_id": 12, "lat": 47.667, "lon": 9.174, "highlighted": False},
        # {"node_id": 13, "lat": 47.668, "lon": 9.176, "highlighted": True},
        # {"node_id": 14, "lat": 47.669, "lon": 9.178, "highlighted": False},
    ],
    "edges": [

    ]
}

# Making frames for the video
df = pd.read_csv(CSV_FILE_PATH)


# Function to get a row from the dataframe:
def get_row(df, file, algorithm, k, dynamic_setting, size):
    row = df[
        (df['file'] == file) &
        (df['algorithm'] == algorithm) &
        (df['k'] == k) &
        (df['dynamic_setting'] == dynamic_setting) &
        (df['size'] == size)
    ]
    return row.iloc[0].to_dict() if not row.empty else None


def make_empty_data():
    empty_data = {
        "vertices" : [

        ],
        "edges" : [

        ]
    }
    return empty_data


def add_node_in_data(data, node_id, lat, lon):
    data["vertices"].append({"node_id": node_id, "lat": lat, "lon": lon})


def add_edge_in_data(data, source, target):
    if (target < source):
        temp = target
        target = source
        source = temp
    data["edges"].append({"source": source, "target": target})


# Removes edges that have node ids >= size of the graph and returns the list of removed edges
def remove_invalid_edges(data, size_of_graph):
    removed_edges = []
    while (len(data["edges"]) > 0 and data["edges"][-1]["target"] >= size_of_graph):
        removed_edges.append(data["edges"].pop())
    return removed_edges


# async function to make frames
async def make_frames_async(data, setting, max_size, ):
    browser = await launch(
        headless=True,
        args=['--no-sandbox', '--disable-setuid-sandbox']
    )
    page = await browser.newPage()
    await page.setViewport({'width': 1280, 'height': 960, 'deviceScaleFactor': 2})

    url = Path('record.html').absolute().as_uri()
    await page.goto(url, waitUntil='load')

    # push your data (optional)
    await page.evaluate("(data)=>window.receiveData && window.receiveData(data)", data)

    # # wait until the page says all tiles are done compositing
    # await page.waitForFunction("() => window.appReady === true", timeout=30000)

    # # safety: ensure Leaflet reports zero tiles to load
    # await page.waitForFunction("() => window.map && window.map._tilesToLoad === 0", timeout=30000)

    await asyncio.sleep(2) # Wait for leaflet to render completely

    # screenshot only the map
    size = len(data["vertices"])
    print("Before loop")
    while ((setting == "incremental_setting" and size<max_size) or (setting == "decremental_setting" and size >= 1)):
        el = await page.querySelector('#map')
        print("Taking screenshot")
        await el.screenshot({'path': 'map_output.png'})

        if (setting == "incremental_setting"):
            # Add a node:
            add_node_in_data(data, size, 0, 0)
        else:
            size -= 1
        size = len(data["vertices"])

    await browser.close()

# Function to make frames
def make_frames(data, setting, max_size):
    asyncio.get_event_loop().run_until_complete(make_frames_async(data, setting, max_size))

# Calling make frames to 
# make_frames(MOCK_DATA, "incremental_setting", )

df['k'] = df['k'].astype(int)

unique_k = sorted(map(int, df['k'].unique().tolist()))
print(unique_k)

unique_dynamic_settings = sorted(df['dynamic_setting'].unique(), reverse=True)
print(unique_dynamic_settings)

unique_algorithms = sorted(df['algorithm'].unique())
print(unique_algorithms)


for file_name in os.listdir(BASE_INPUT_FOLDER):
    if file_name.endswith(".txt"):
        file_path = os.path.join(BASE_INPUT_FOLDER, file_name)
        print("FILE:")
        print(file_path)
        full_graph_and_node_coordinates = (input_graph_and_node_coordinates(os.path.join(BASE_INPUT_FOLDER, file_name)))
        full_graph = full_graph_and_node_coordinates[0]
        vertex_coordinate_list = full_graph_and_node_coordinates[1]
        print(len(full_graph))
        for dynamic_setting in unique_dynamic_settings:
            # We create base data here
            for algorithm in unique_algorithms:
                for k in unique_k:
                    print(dynamic_setting)
                    make_frames(make_empty_data(), dynamic_setting, 10)
                    break
                break
            break
        break

