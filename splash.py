"""Pack the boot artwork into four-bit colour / four-bit length runs."""
from itertools import groupby
from pathlib import Path

from PIL import Image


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
