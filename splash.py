"""Pack the boot artwork and panel signature into four-bit colour / four-bit length runs."""
from itertools import groupby
from pathlib import Path

from PIL import Image


def wordmark(cover):
    # Only the five lightest inks belong to the lettering. Resample coverage,
    # not the textured background, so the strokes stay clean on the cream panel.
    ink = cover.point([0] * 11 + [62, 130, 191, 235, 255] + [0] * 240, 'L')
    mark = Image.new('L', (130, 27))
    mark.paste(ink.crop((51, 79, 191, 141)).resize((75, 27), Image.Resampling.LANCZOS))
    # Keep the year at native resolution: its serifs are a single pixel wide.
    x = 81
    for left, right in ((91, 99), (107, 116), (124, 133), (142, 150)):
        mark.paste(ink.crop((left, 148, right, 161)), (x, 7))
        x += right - left + 5
    return mark.point(lambda value: min(15, round(value / 15.5)))


def emit_runs(name, image):
    print(f'static const uint8_t {name}_runs[] = {{')
    pixels = image.load()
    offset = 0
    rows = []
    for y in range(image.height):
        rows.append(offset)
        row = []
        for colour, run in groupby(pixels[x, y] for x in range(image.width)):
            length = sum(1 for _ in run)
            while length:
                count = min(16, length)
                row.append(str(((count - 1) << 4) | colour))
                length -= count
        print('    ' + ','.join(row) + ',')
        offset += len(row)
    print('};')
    if name == 'lights':  # The zoom skips source rows.
        print('static const uint16_t lights_rows[] = {' + ','.join(map(str, rows)) + '};')


for name in ('lights', 'zebra', 'splash'):
    path = Path('app') / f'{name}.png'
    with Image.open(path) as image:
        if image.size != (240, 240) or image.mode != 'P' or image.getextrema()[1] > 15:
            raise SystemExit(f'{path}: expected a 240×240 indexed PNG with colours 0–15')
        palette = image.getpalette()
        print(f'static const uint16_t {name}_colours[16] = {{')
        for i in range(0, min(len(palette), 48), 3):
            r, g, b = palette[i:i + 3]
            print(f'    RGB({r}, {g}, {b}),')
        print('};')
        emit_runs(name, image)
        if name == 'splash':
            mark = wordmark(image)
            print(f'enum {{ WORDMARK_WIDTH = {mark.width}, WORDMARK_HEIGHT = {mark.height} }};')
            emit_runs('wordmark', mark)
