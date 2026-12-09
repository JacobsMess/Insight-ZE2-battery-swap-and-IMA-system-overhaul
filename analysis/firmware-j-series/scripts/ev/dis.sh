#!/bin/sh
# dis.sh start len [gbr] [img]  -- wrapper around shdis.py (3090 PCM by default)
IMG=${4:-/tmp/fw/bin/37805-RBJ-3090-M1.bin}
python3 /tmp/in2/work_pcm/scripts/shdis.py $IMG 8000 $1 $2 $3
