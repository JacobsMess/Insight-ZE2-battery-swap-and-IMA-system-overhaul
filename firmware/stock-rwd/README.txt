Honda Insight ZE2 stock firmware: PCM, CVT and MCM

1_Most_important            latest Japanese-market version of each line, plus DMCM J040 (matches the car's logs)
2_Other_Japanese_versions   older versions; use the one that matches the car's F181 / HDS Program ID
3_Other_markets             A/D/E/H/L/N/P/Q/T/4xxx versions, plus 3090 (used in some of the traces)

37805 = PCM, 37806 = CVT, 1K001 = MCM motor half (DMCM), 1K101 = MCM battery half (BECM).
Encrypted Honda RWD files. Decrypt with tools/pcm-flash/honda_rwd.py. The bootloader is not in an RWD.
All stock. Our patched builds are not included.
