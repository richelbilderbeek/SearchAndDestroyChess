"""Check that the game runs in a browser and responds to the mouse and keys."""
import sys
import time

from playwright.sync_api import sync_playwright

URL = "http://localhost:8000/index.html"


with sync_playwright() as p:
    browser = p.chromium.launch(args=["--use-gl=swiftshader", "--ignore-gpu-blocklist"])
    # About the size of the iframe on the website
    page = browser.new_page(viewport={"width": 660, "height": 712})
    errors = []
    page.on("pageerror", lambda e: errors.append(str(e)))
    page.goto(URL)
    time.sleep(3)
    canvas = page.locator("#canvas")
    box = canvas.bounding_box()
    if box is None or box["width"] < 100:
        sys.exit("The game has no visible canvas")
    at_start = canvas.screenshot()
    # Start the turn, as the website instructs
    page.mouse.click(box["x"] + box["width"] / 2, box["y"] + box["height"] / 2)
    page.keyboard.press("Enter")
    time.sleep(1)
    after_start = canvas.screenshot()
    # Show and hide the coordinates of the squares
    page.keyboard.press("c")
    time.sleep(0.5)
    with_coordinates = canvas.screenshot()
    page.keyboard.press("c")
    time.sleep(0.5)
    without_coordinates = canvas.screenshot()
    # Remove the fog and bring it back
    page.keyboard.press("f")
    time.sleep(0.5)
    without_fog = canvas.screenshot()
    page.keyboard.press("f")
    time.sleep(0.5)
    with_fog = canvas.screenshot()
    # Show and hide the captured pieces
    page.keyboard.press("p")
    time.sleep(0.5)
    with_captures = canvas.screenshot()
    page.keyboard.press("p")
    time.sleep(0.5)
    without_captures = canvas.screenshot()
    # Select a pawn of white, then move it forward
    square = box["width"] / 8
    page.mouse.click(box["x"] + 4.5 * square, box["y"] + 6.5 * square)
    time.sleep(0.5)
    page.mouse.click(box["x"] + 4.5 * square, box["y"] + 5.5 * square)
    time.sleep(1)
    after_move = canvas.screenshot()
    browser.close()

if errors:
    sys.exit(f"Page errors: {errors}")
if at_start == after_start:
    sys.exit("Starting the turn did not change the game")
if after_start == with_coordinates:
    sys.exit("Pressing C did not show the coordinates")
if after_start != without_coordinates:
    sys.exit("Pressing C again did not hide the coordinates")
if after_start == without_fog:
    sys.exit("Pressing F did not remove the fog")
if after_start != with_fog:
    sys.exit("Pressing F again did not bring back the fog")
if after_start == with_captures:
    sys.exit("Pressing P did not show the captured pieces")
if after_start != without_captures:
    sys.exit("Pressing P again did not hide the captured pieces")
if after_start == after_move:
    sys.exit("Moving a pawn did not change the game")
print("OK")
