#!/usr/bin/env python3
"""Play the WebAssembly game on the 'Play' page of a built website.

Usage: test_play_page.py <URL of the play page>

The board must be hidden, until a click starts the turn of white.
White moves a pawn with the mouse, after which the board is hidden again.
Then, black starts his/her turn with the keyboard and removes the fog:
the pawn of white must be seen.
"""
import base64
import sys
import time

import cv2
import numpy
from playwright.sync_api import sync_playwright

TIMEOUT_SECS = 60
MAX_DIFFERENCE = 15


def blur(picture):
    """A browser may draw a picture half a pixel off: make this matter less"""
    return cv2.GaussianBlur(picture, (7, 7), 2)


def find(shot, name, size):
    """Get the columns and rows of the squares with this picture."""
    picture = cv2.imread(f"Sprites/{name}.png", cv2.IMREAD_UNCHANGED)
    mask = numpy.ones(picture.shape[:2], numpy.uint8)
    if picture.shape[2] == 4:
        mask = (picture[:, :, 3] > 250).astype(numpy.uint8)
    picture = blur(cv2.resize(picture[:, :, :3], (size, size),
                              interpolation=cv2.INTER_AREA))
    mask = cv2.resize(mask, (size, size), interpolation=cv2.INTER_NEAREST)
    # Outlines are drawn at the edges of the squares
    edge = size // 8
    mask[:edge], mask[-edge:], mask[:, :edge], mask[:, -edge:] = 0, 0, 0, 0
    mask = cv2.erode(mask, numpy.ones((5, 5), numpy.uint8))
    border = cv2.copyMakeBorder(blur(shot), 1, 1, 1, 1, cv2.BORDER_REPLICATE)

    def get_difference(left, top):
        square = border[top:top + size, left:left + size]
        return cv2.absdiff(square, picture)[mask > 0].mean()

    return [(column, row) for row in range(8) for column in range(8)
            if min(get_difference(column * size + x, row * size + y)
                   for x in range(3) for y in range(3)) < MAX_DIFFERENCE]


def main():
    url = sys.argv[1]
    errors = []
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch()
        page = browser.new_page(viewport={"width": 1280, "height": 1200})
        page.on("pageerror", lambda error: errors.append(str(error)))
        page.on("console", lambda m: print(f"console: {m.text}"))
        page.goto(url)
        frame = page.locator("iframe")
        size = int(frame.bounding_box()["width"]) // 8

        def wait_for(what, name, is_good):
            print(f"Waiting for {what}")
            deadline = time.time() + TIMEOUT_SECS
            while True:
                data = numpy.frombuffer(frame.screenshot(), numpy.uint8)
                shot = cv2.imdecode(data, cv2.IMREAD_COLOR)
                squares = find(shot, name, size)
                if is_good(shot, squares):
                    break
                if time.time() > deadline:
                    # To see what went wrong, convert this text to a picture
                    small = cv2.resize(shot, (320, 320))
                    print(base64.b64encode(cv2.imencode(".jpg", small)[1]))
                    raise AssertionError(f"No {what}, but {squares}")
                time.sleep(0.1)
            assert not errors, errors
            print(f"  {squares}")

        def click(column, row):
            frame.click(position={"x": (column + 0.5) * size,
                                  "y": (row + 0.5) * size})

        def is_hidden(shot, squares):
            """The board is hidden: it is gray, with texts on it"""
            return (not squares and shot[2, 2].tolist() == [143] * 3)

        wait_for("the hidden board", "pw", is_hidden)
        click(4, 4)
        pawns = [(column, 6) for column in range(8)]
        wait_for("the pawns of white", "pw", lambda _, s: s == pawns)
        fog = [(column, row) for row in range(4) for column in range(8)]
        wait_for("the fog", "qm", lambda _, s: s == fog)
        click(4, 6)
        click(4, 4)
        wait_for("the hidden board", "pw", is_hidden)
        page.keyboard.press("Enter")
        pawns = [(column, 6) for column in range(8)]
        wait_for("the pawns of black", "pb", lambda _, s: s == pawns)
        page.keyboard.press("f")
        pawns = [(c, 3 if c == 3 else 1) for c in range(8)]
        wait_for("the pawns of white", "pw",
                 lambda _, s: sorted(s) == sorted(pawns))
        browser.close()
    print("OK: the game can be played")


if __name__ == "__main__":
    main()
