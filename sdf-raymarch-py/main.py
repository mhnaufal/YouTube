import os
os.system("")

import math
import time

MAX_X = 20
MAX_Y = 40

def circle(x: float, y: float) -> float:
    radius = 0.9
    a = (x * x) + (y * y)
    return math.sqrt(a) - radius

def sample(x: float, y: float) -> str:
    if circle(x, y) <= 0:
        return '\033[96m' + '#'
        # return '\033[96m' + str(x) + ' '
    else:
        return '\033[31m' + ' '

# while True:
buffers = []
for y in range(MAX_Y):
    for x in range(MAX_X):
        x1 = (x / MAX_X) * 2 - 1
        y1 = (y / MAX_Y * 2 - 1) * (2 * MAX_Y / MAX_X)
        
        # if (x1 >= -0.2 and x1 <= 0.2) or (y1 >= -0.2 and y1 <= 0.2):
        # print(x1)
        # if (x1 >= -0.3 and x1 <= 0.3):
        if (y1 == 0) and (x1 >= -1.0 and x1 <= -0.5):
            print(x1)
            continue
        else:
            buffers.append(sample(x1, y1))

    buffers.append('\n')

print('\033[2J' + ''.join(buffers))
time.sleep(1/30)
