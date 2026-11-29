"""Prints the linear disassembly of an address range: dis.py <from hex> <to hex>"""
import os
import sys
lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
for line in open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "out", "full_disasm.txt"), encoding="utf-8", errors="replace"):
    try: a = int(line[:8], 16)
    except ValueError: continue
    if lo <= a < hi: print(line.rstrip().replace("dword ptr ", "").replace("  ", " "))