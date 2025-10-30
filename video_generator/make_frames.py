import pandas as pd
import os
import asyncio
from pyppeteer import launch
from pathlib import Path
import math
import copy
import sys
import shutil

# Get absolute path to ../utils
current_dir = os.path.dirname(__file__)
utils_path = os.path.abspath(os.path.join(current_dir, "../utils"))
sys.path.append(utils_path)

from input_output import input_graph_and_node_coordinates

BASE_OUTPUT_FOLDER = os.path.join("frames_and_videos")
CSV_FILE_PATH = os.path.join("..", "output.csv")
BASE_INPUT_FOLDER = os.path.join("..", "data", "road_networks", "sequenceable_graphs")

MAP_WIDTH = 1280
MAP_HEIGHT = 960

EDGE_COLOR = "\"green\""
NON_CENTER_COLOR = "\"blue\""
CENTER_COLOR = "\"red\""
TRANSPARENT_COLOR = "\"transparent\""

INCREMENTAL_SETTING = "incremental_setting"
DECREMENTAL_SETTING = "decremental_setting"

RENDER_INCREMENTAL_SETTING_FIRST = True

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

# Making frames for the video
df = pd.read_csv(CSV_FILE_PATH)


# Function to get a row from the dataframe:
def get_row(file, algorithm, k, dynamic_setting, size):
    row = df[
        (df['file'] == file) &
        (df['algorithm'] == algorithm) &
        (df['k'] == k) &
        (df['dynamic_setting'] == dynamic_setting) &
        (df['size'] == size)
    ]
    return row.iloc[0].to_dict() if not row.empty else None


def compute_zoom_level(coords):
    """
    Estimate a Leaflet-like zoom level that fits all points inside a map view.

    Args:
        coords (list[tuple[float, float]]): List of (lat, lon)
        map_width (int): Map width in pixels
        map_height (int): Map height in pixels

    Returns:
        float: Estimated zoom level
    """
    map_width = MAP_WIDTH
    map_height = MAP_HEIGHT
    if not coords:
        raise ValueError("Coordinate list is empty.")

    # Extract min/max lat/lon
    lats = [lat for lat, _ in coords]
    lons = [lon for _, lon in coords]
    min_lat, max_lat = min(lats), max(lats)
    min_lon, max_lon = min(lons), max(lons)

    # Handle single point case
    if min_lat == max_lat and min_lon == max_lon:
        return 16  # arbitrary "nice" zoom for single point

    # Compute world coordinates (Web Mercator projection)
    def lat_to_y(lat):
        lat_rad = math.radians(lat)
        return math.log(math.tan(lat_rad / 2 + math.pi / 4))

    y_min = lat_to_y(min_lat)
    y_max = lat_to_y(max_lat)

    world_width = max_lon - min_lon
    world_height = y_max - y_min

    # Constants based on tile size (256 px)
    TILE_SIZE = 256

    # Calculate zoom required to fit width/height
    zoom_x = math.log2((360 * map_width) / (TILE_SIZE * world_width)) if world_width != 0 else 20
    zoom_y = math.log2((2 * math.pi * map_height) / (TILE_SIZE * world_height)) if world_height != 0 else 20

    zoom = min(zoom_x, zoom_y)
    zoom = max(0, min(zoom, 20))  # clamp to reasonable range

    return round(zoom, 2)-1


def make_empty_data():
    empty_data = {
        "vertices" : [

        ],
        "edges" : [

        ]
    }
    return empty_data


def add_edge_in_data(data, source, target):
    if (target < source):
        temp = target
        target = source
        source = temp
    new_edge = {"source": source, "target": target}
    data["edges"].append(new_edge)
    return new_edge


def increment_data(data, new_node, full_graph, vertex_coordinate_list, vertices_set):
    if (new_node >= len(full_graph)):
        print("DATA IS ALREADY FULL")
        return list([])
    edges_added = []
    lat = vertex_coordinate_list[new_node][0]
    lon = vertex_coordinate_list[new_node][1]
    data["vertices"].append({"node_id": new_node, "lat": lat, "lon": lon})
    vertices_set.add(new_node)

    # Now add edges to the data whoes both ends are included in the graph
    for node2, weight in full_graph[new_node]:
        # print("node2, weight")
        # print(node2, weight)
        if (node2 in vertices_set and new_node in vertices_set):
            # Now we add this edge:
            edges_added.append(add_edge_in_data(data, node2, new_node))
    return edges_added


def decrement_data(data):
    if (len(data["vertices"]) == 0):
        print("data is EMPTY")
        return list([])
    removed_node = data["vertices"].pop()
    removed_node_id = removed_node["node_id"]
    print("removed_node_id: ", removed_node_id)
    removed_edges = []
    while( (len(data["edges"]) > 0) and (data["edges"][-1]["target"] == removed_node_id) ):
        removed_edge = data["edges"].pop()
        removed_edges.append(removed_edge)
    return removed_edges


# Removes edges that have node ids >= size of the graph and returns the list of removed edges
def remove_node_in_data(data, size_of_graph):
    removed_edges = []
    while (len(data["edges"]) > 0 and data["edges"][-1]["target"] >= size_of_graph):
        removed_edges.append(data["edges"].pop())
    return removed_edges


async def on_console(msg):
    try:
        print(f"[JS] {msg.text()}")
    except Exception as e:
        print(f"[Console Log Error]: {e}")


def make_target_folder_name(file_name, algorithm, k, dynamic_setting):
    file_name_no_ext = os.path.splitext(file_name)[0]
    target_folder = os.path.join(BASE_OUTPUT_FOLDER, file_name_no_ext, algorithm, str(k), dynamic_setting)
    return target_folder


def delete_all_file_in_folder(target_folder):
    for filename in os.listdir(target_folder):
        file_path = os.path.join(target_folder, filename)
        if os.path.isfile(file_path) or os.path.islink(file_path):
            os.unlink(file_path)       # delete file or symlink
        elif os.path.isdir(file_path):
            shutil.rmtree(file_path)   # delete subfolder


# async function to make frames
async def make_frames_async(data, dynamic_setting, max_size, full_graph, vertex_coordinate_list, file_name, algorithm, k):
    print("algorithm,k:", algorithm, k)
    target_folder = make_target_folder_name(file_name, algorithm, k, dynamic_setting)

    # Delete and recreate the folder
    # if os.path.exists(target_folder):
    #     print("DELETING OLD FILES")
    #     delete_all_file_in_folder(target_folder)
    if os.path.exists(target_folder):
        num_files = len(os.listdir(target_folder))
        if (num_files >= (len(full_graph)-3)):
            return
    os.makedirs(target_folder, exist_ok=True)

    browser = await launch(
        headless=True,
        args=['--no-sandbox', '--disable-setuid-sandbox']
    )
    page = await browser.newPage()
    

    await page.setViewport({'width': MAP_WIDTH, 'height': MAP_HEIGHT, 'deviceScaleFactor': 2})

    url = Path('record.html').absolute().as_uri()
    
    await page.goto(url, waitUntil='load')
    
    # push your data (optional)
    data_copy = copy.deepcopy(data)
    vertices_set = set()
    for new_node in range(0, len(full_graph)):
        increment_data(data_copy, new_node, full_graph, vertex_coordinate_list, vertices_set)
    await page.evaluate("(data)=>window.receiveData && window.receiveData(data)", data_copy)

    data_decrement = copy.deepcopy(data_copy)

    await page.evaluate(f"() => map.setZoom({compute_zoom_level(vertex_coordinate_list)})")

    await asyncio.sleep(2) # Wait for leaflet to render completely
    
    # page.on("console", on_console)
    # Color all nodes and edges for initial graph:
    for edge in data_copy["edges"]:
        source = edge["source"]
        target = edge["target"]
        if (dynamic_setting == INCREMENTAL_SETTING):
            await page.evaluate(f"changeEdgeColor({source}, {target})")
        else:
            await page.evaluate(f"changeEdgeColor({source}, {target}, {EDGE_COLOR})")
    for node in range(0, len(full_graph)):
        if (dynamic_setting == INCREMENTAL_SETTING):
            await page.evaluate(f"changeNodeColor({node})")
        else:
            await page.evaluate(f"changeNodeColor({node}, {NON_CENTER_COLOR})")
    

    non_center_update_color = NON_CENTER_COLOR
    edge_update_color = EDGE_COLOR
    if (dynamic_setting == DECREMENTAL_SETTING):
        non_center_update_color = TRANSPARENT_COLOR
        edge_update_color = TRANSPARENT_COLOR
        data = data_decrement
        
    size = len(data["vertices"])
    frame_ctr = 0
    vertices_set = set()

    print("size: ", size)
    
    while ((dynamic_setting == INCREMENTAL_SETTING and size<max_size) or (dynamic_setting == DECREMENTAL_SETTING and size >= 1)):
        print("WHILE LOOP")
        k_centers = set()
        node_affected = len(data["vertices"])
        if (dynamic_setting == DECREMENTAL_SETTING):
            node_affected -= 1
        edges_affected = []
        if (dynamic_setting == INCREMENTAL_SETTING):
            edges_affected = increment_data(data, node_affected, full_graph, vertex_coordinate_list, vertices_set)
        else:
            edges_affected = decrement_data(data)
        size = len(data["vertices"])

        row = get_row(file_name,algorithm, k, dynamic_setting, size)
        print("row:", row)
        if (row):
            k_centers_str = row["k_centers"]
            k_centers = set(map(int, k_centers_str.split()))
        print("k_centers:", k_centers)
        
        print(edges_affected)
        await page.evaluate(f"changeNodeColor({node_affected}, {non_center_update_color})")
        # Color all k centers to CENTER_COLOR:
        for k_center in k_centers:
            await page.evaluate(f"changeNodeColor({k_center}, {CENTER_COLOR})")

        print("Node: ", node_affected)
        
        for edge in edges_affected:
            print("EDGE: ", edge)
            source = edge["source"]
            target = edge["target"]
            print(source, target)
            await page.evaluate(f"changeEdgeColor({source}, {target} ,{edge_update_color})")
        print("===================")
        

        el = await page.querySelector('#map')
        print("Taking screenshot")
        output_file_path = os.path.join(target_folder, f"frame_{frame_ctr}.png")
        await el.screenshot({'path': output_file_path})
        frame_ctr += 1

        # Make all k centers back to NON_CENTER_COLOR:
        for k_center in k_centers:
            await page.evaluate(f"changeNodeColor({k_center}, {NON_CENTER_COLOR})")

    await browser.close()

# Function to make frames
def make_frames(data, setting, max_size, full_graph, vertex_coordinate_list,file_name, algorithm, k):
    asyncio.get_event_loop().run_until_complete(make_frames_async(data, setting, max_size, full_graph, vertex_coordinate_list, file_name, algorithm, k))


df['k'] = df['k'].astype(int)

unique_k = sorted(map(int, df['k'].unique().tolist()))
print(unique_k)

unique_dynamic_settings = sorted(df['dynamic_setting'].unique(), reverse=RENDER_INCREMENTAL_SETTING_FIRST)
print(unique_dynamic_settings)

unique_algorithms = sorted(df['algorithm'].unique())
print(unique_algorithms)


for file_name in sorted(os.listdir(BASE_INPUT_FOLDER), reverse=True):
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
                    data = make_empty_data()
                    make_frames(data, dynamic_setting, len(full_graph), full_graph, vertex_coordinate_list, file_name ,algorithm, k)
