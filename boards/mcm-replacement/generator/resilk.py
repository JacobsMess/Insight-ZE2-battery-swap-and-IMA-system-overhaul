"""Redraw the bottom-silk name block on a finished board, then re-run DRC and the JLC gerbers.

Silk only: copper, routing, BOM and CPL are untouched, so a name or credit change doesn't cost a re-route.

Usage: python3 resilk.py <board.kicad_pcb> <label e.g. STM32> <version e.g. v0.2> <zip-name> [--no-oi]
"""
import os, subprocess, sys
import pcbnew
import jlc_gerbers, silk


def main(pcb, label, version, zipname, oi=True):
    board = pcbnew.LoadBoard(pcb)
    at = silk.clear_spot(board, *silk.size(oi))  # before strip: see silk.add
    silk.strip(board)
    print('name block at', silk.add(board, label, version, oi=oi, at=at))
    board.Save(pcb)
    # pcbnew 7's SWIG type table is unreliable after removals, so check and export in a fresh process
    subprocess.run([sys.executable, __file__, '--outputs', pcb, zipname], check=True)


def outputs(pcb, zipname):
    board = pcbnew.LoadBoard(pcb)
    board.BuildConnectivity()
    ds = board.GetDesignSettings()  # same DRC limits as export_quote
    ds.m_NetSettings.m_DefaultNetClass.SetClearance(pcbnew.FromMM(0.15))
    ds.m_MinClearance = pcbnew.FromMM(0.15)
    ds.m_TrackMinWidth = pcbnew.FromMM(0.15)
    outdir = os.path.dirname(os.path.abspath(pcb))
    pcbnew.WriteDRCReport(board, os.path.join(outdir, 'drc_report.txt'), pcbnew.EDA_UNITS_MILLIMETRES, True)
    print('gerbers', jlc_gerbers.export(pcb, os.path.join(outdir, 'fab'), zipname))


if __name__ == '__main__':
    if sys.argv[1] == '--outputs':
        outputs(*sys.argv[2:4])
        sys.exit()
    args = [a for a in sys.argv[1:] if a != '--no-oi']
    main(*args[:4], oi='--no-oi' not in sys.argv)
