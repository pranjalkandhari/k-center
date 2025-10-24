import asyncio
from pathlib import Path
from pyppeteer import launch
import csv
import os

BASE_FOLDER = os.path.join("frames_and_videos")
CSV_FILE_PATH = os.path.join("..", "output.csv")

MOCK_DATA = {
    "vertices": [
        {"node_id": 10, "lat": 47.665, "lon": 9.170, "highlighted": True},
        {"node_id": 11, "lat": 47.666, "lon": 9.172, "highlighted": False},
        {"node_id": 12, "lat": 47.667, "lon": 9.174, "highlighted": False},
        {"node_id": 13, "lat": 47.668, "lon": 9.176, "highlighted": True},
        {"node_id": 14, "lat": 47.669, "lon": 9.178, "highlighted": False},
    ],
    "edges": [
        {"source": 10, "target": 11},
        {"source": 11, "target": 12},
        {"source": 12, "target": 13},
        {"source": 13, "target": 14},
        {"source": 14, "target": 10},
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

async def make_frames_async(initial_data, setting):
    browser = await launch(
        headless=True,
        args=['--no-sandbox', '--disable-setuid-sandbox']
    )
    page = await browser.newPage()
    await page.setViewport({'width': 1280, 'height': 960, 'deviceScaleFactor': 2})

    url = Path('record.html').absolute().as_uri()
    await page.goto(url, waitUntil='load')

    # push your data (optional)
    await page.evaluate("(data)=>window.receiveData && window.receiveData(data)", initial_data)

    # # wait until the page says all tiles are done compositing
    # await page.waitForFunction("() => window.appReady === true", timeout=30000)

    # # safety: ensure Leaflet reports zero tiles to load
    # await page.waitForFunction("() => window.map && window.map._tilesToLoad === 0", timeout=30000)

    await asyncio.sleep(2) # Wait for leaflet to render completely

    # screenshot only the map
    el = await page.querySelector('#map')
    await el.screenshot({'path': 'map_output.png'})

    await browser.close()

def make_frames(initial_data, setting):
    asyncio.get_event_loop().run_until_complete(make_frames_async(initial_data, setting))

make_frames(MOCK_DATA, "increamental")

# Making frames for the video
with open(CSV_FILE_PATH, mode='r', newline='', encoding='utf-8') as csvfile:
    reader = csv.DictReader(csvfile)  # Automatically uses the first row as headers

    for row in reader:
        file_name = row['file']
        algorithm = row['algorithm']
        k = row['k']
        dynamic_setting = row['dynamic_setting']
        size = row['size']
        k_centers = row['k_centers']

        file_name_without_extension, _ = os.path.splitext(file_name)

        target_folder = os.path.join(
            BASE_FOLDER,
            file_name_without_extension,
            str(algorithm),
            str(k),
            str(dynamic_setting)
        )
        os.makedirs(target_folder, exist_ok=True)
        output_file = os.path.join(target_folder, f"size_{size}.png")

        if os.path.exists(output_file):
            print(f"File already exists: {output_file}")
            continue

        k = int(k)
        size = int(size)
        k_centers = [int(x) for x in k_centers.split()]