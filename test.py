import math

units = ["B", "KiB", "MiB", "GiB", "TiB", "PiB", "EiB"]
size = int(input("Please enter the size in bytes: "))

i = min(math.floor(math.log(size, 1024)), 6)

print(f"{size}B = {size / (1024 ** i) :.2f}{units[i]}")