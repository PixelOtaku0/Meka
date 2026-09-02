import math
from math import sin, cos

PI          = math.pi
TWO_PI      = 2.0 * math.pi

SEGMENTS    = 16
RINGS       = 8

DPHI        = PI / RINGS
DTHETA      = TWO_PI / SEGMENTS

idx         = 0

vertices    = []
indices     = []

for i in range(SEGMENTS):
    for j in range(RINGS):
        
        # Compute current phi and theta values
        phi0    = i * DPHI
        theta0  = j * DTHETA
        
        # Compute next phi and theta values
        phi1    = (i + 1) * DPHI
        theta1  = ((j + 1) % SEGMENTS) * DTHETA

        # Compute the quad vertices
        vertices.append( [ sin(phi0) * cos(theta0), cos(phi0), sin(phi0) * sin(theta0) ] )  # TL
        vertices.append( [ sin(phi0) * cos(theta1), cos(phi0), sin(phi0) * sin(theta1) ] )  # TR
        vertices.append( [ sin(phi1) * cos(theta0), cos(phi1), sin(phi1) * sin(theta0) ] )  # BL
        vertices.append( [ sin(phi1) * cos(theta1), cos(phi1), sin(phi1) * sin(theta1) ] )  # BR

        # Compute indices
        indices.append(idx + 2)
        indices.append(idx + 3)
        indices.append(idx + 1)
        indices.append(idx + 1)
        indices.append(idx + 0)
        indices.append(idx + 2)

        # Increment index
        idx += 6

print(f"f32 vertices[{len(vertices)}] = (\n")
for i, v in enumerate(vertices):
    print(f"    {v[0]:.6f}f, {v[1]:.6f}f, {v[2]:.6f}f, {'\n' if (i%4 == 3) else ''}")
print(")\n")


print(f"u32 indices[{len(indices)}] = (\n")
for i in range(len(indices) // 6):
    fmt = "    "
    for j in range(6):  fmt += f"{ f"{indices[i + j]}," :<5}"
    print(fmt)
print(")\n")