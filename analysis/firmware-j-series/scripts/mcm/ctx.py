#!/usr/bin/env python3
"""ctx.py DISFILE ADDR [before] [after] : print disassembly context around ADDR (hex)"""
import sys
L=open(sys.argv[1]).read().splitlines()
a=sys.argv[2].lower().replace('0x','').zfill(6)
b=int(sys.argv[3]) if len(sys.argv)>3 else 20
c=int(sys.argv[4]) if len(sys.argv)>4 else 20
for i,l in enumerate(L):
    if l.startswith(a+':'):
        print('\n'.join(L[max(0,i-b):i+c])); break
