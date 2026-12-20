import math
p, t = map(float, input().split())
p *= 10**3
def air(p):
    return math.log10(p / 20) * 20
