import os
os.system("")

import math
import time

def circle(x: float, y: float) -> float:
    radius = 0.5
    a = (x * x) + (y * y)
    return math.sqrt(a) - radius

def sample(x: float, y: float) -> str:
    if circle(x, y) <= 0:
        return '\033[96m' + '#'
    else:
        return '\033[31m' + ' '

while True:
    buffers = []
    for y in range(20):
        for x in range(40):
            x1 = x / 40 * 2 - 1
            y1 = (y / 20 * 2 - 1) * (2 * 20 / 40)
            buffers.append(sample(x1, y1))
        buffers.append('\n')

    print('\033[2J' + ''.join(buffers))
    time.sleep(1/30)
