"""Pack the two boot screens into four-bit colour / four-bit length runs."""
from itertools import groupby
from pathlib import Path

from PIL import Image


for name in ('lights', 'splash'):
    path = Path('app') / f'{name}.png'
    with Image.open(path) as image:
        if image.size != (240, 240) or image.mode != 'P' or image.getextrema()[1] > 15:
            raise SystemExit(f'{path}: expected a 240×240 indexed PNG with colours 0–15')
        palette = image.getpalette()
        print(f'static const uint16_t {name}_colours[] = {{')
        for i in range(0, len(palette), 3):
            r, g, b = palette[i:i + 3]
            print(f'    RGB({r}, {g}, {b}),')
        print('};')
        print(f'static const uint8_t {name}_runs[] = {{')
        pixels = image.load()
        for y in range(image.height):
            row = []
            for colour, run in groupby(pixels[x, y] for x in range(image.width)):
                length = sum(1 for _ in run)
                while length:
                    count = min(16, length)
                    row.append(str(((count - 1) << 4) | colour))
                    length -= count
            print('    ' + ','.join(row) + ',')
        print('};')
