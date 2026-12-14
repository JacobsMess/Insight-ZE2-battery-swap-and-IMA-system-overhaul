"""Calibration editor charts: the current table drawn against stock (matplotlib, no Qt here so it tests headless).

Views:
    Curves      1D: stock dashed, edited solid. 2D: one line per row (left-column value), same styling.
    Heatmaps    stock and edited side by side on one colour scale.
    Difference  edited minus stock per cell, diverging colours, zero = white, changed cells labelled.
    3D          edited surface with the stock table as a wireframe over it.
"""
from __future__ import annotations

from dataclasses import dataclass

import numpy as np
from matplotlib.colors import TwoSlopeNorm
from matplotlib.figure import Figure

VIEWS = ("Curves", "Heatmaps", "Difference", "3D")
STOCK, EDITED = "#757575", "#ef6c00"


@dataclass
class Data:
    name: str
    kind: str                   # "1d", "2d" or "words"
    x: list[float]              # edited axes (labels for "words")
    y: list[float]
    z: list[list[float]]
    stock_x: list[float]
    stock_y: list[float]
    stock_z: list[list[float]]
    x_unit: str = ""
    y_unit: str = ""
    z_unit: str = ""

    @property
    def axes_changed(self) -> bool:
        return self.kind != "words" and (self.x != self.stock_x or self.y != self.stock_y)

    def delta(self) -> np.ndarray:
        return np.asarray(self.z, float) - np.asarray(self.stock_z, float)


def views(kind: str) -> tuple[str, ...]:
    """The views that make sense for a table kind (3D needs a 2D table)."""
    return VIEWS if kind == "2d" else VIEWS[:3]


def draw(fig: Figure, d: Data, view: str) -> None:
    fig.clear()
    if view not in views(d.kind):
        view = "Curves"
    {"Curves": _curves, "Heatmaps": _heatmaps, "Difference": _difference, "3D": _surface}[view](fig, d)
    n = int(np.count_nonzero(d.delta())) + (d.x != d.stock_x) + (d.y != d.stock_y)
    note = "no changes from stock" if not n else ("axes changed: cells compared by position" if d.axes_changed
                                                  else "")
    fig.suptitle(f"{d.name}: {view.lower()}" + (f" ({note})" if note else ""), fontsize=9)


def _ticks(ax, d: Data):
    ax.set_xticks(range(len(d.x)), [_f(v) for v in d.x], rotation=90 if len(d.x) > 12 else 0, fontsize=7)
    if d.kind == "2d":
        ax.set_yticks(range(len(d.y)), [_f(v) for v in d.y], fontsize=7)
        ax.set_ylabel(d.y_unit, fontsize=8)
    else:
        ax.set_yticks([])
    ax.set_xlabel(d.x_unit, fontsize=8)


def _curves(fig: Figure, d: Data):
    ax = fig.add_subplot()
    if d.kind == "words":
        i = np.arange(len(d.x))
        ax.bar(i - 0.2, d.stock_z[0], 0.4, color=STOCK, label="stock")
        ax.bar(i + 0.2, d.z[0], 0.4, color=EDITED, label="edited")
        ax.set_xticks(i, d.x, rotation=60, ha="right", fontsize=7)
    else:
        rows = len(d.z)
        for r in range(rows):
            c = f"C{r % 10}" if rows > 1 else EDITED
            lab = f"{_f(d.y[r])} {d.y_unit}" if d.kind == "2d" else "edited"
            ax.plot(d.stock_x, d.stock_z[r], "--", color=c if rows > 1 else STOCK, lw=1, alpha=0.7)
            ax.plot(d.x, d.z[r], "-o", color=c, ms=3, lw=1.5, label=lab)
        ax.plot([], [], "--", color=STOCK, label="stock (dashed)")
        ax.set_xlabel(d.x_unit, fontsize=8)
    ax.set_ylabel(d.z_unit, fontsize=8)
    ax.grid(alpha=0.3)
    ax.legend(fontsize=7, loc="best", ncol=2 if len(d.z) > 4 else 1)


def _heatmaps(fig: Figure, d: Data):
    z, sz = np.asarray(d.z, float), np.asarray(d.stock_z, float)
    lo, hi = min(z.min(), sz.min()), max(z.max(), sz.max())
    axes = fig.subplots(1, 2, sharey=True)
    for ax, data, title in ((axes[0], sz, "stock"), (axes[1], z, "edited")):
        im = ax.imshow(data, aspect="auto", origin="upper", cmap="viridis", vmin=lo, vmax=hi)
        ax.set_title(title, fontsize=8)
        _ticks(ax, d)
    fig.colorbar(im, ax=list(axes), label=d.z_unit, shrink=0.9)


def _difference(fig: Figure, d: Data):
    dz = d.delta()
    ax = fig.add_subplot()
    m = float(np.abs(dz).max()) or 1.0
    im = ax.imshow(dz, aspect="auto", origin="upper", cmap="RdBu_r", norm=TwoSlopeNorm(0, -m, m))
    if dz.shape[1] <= 12 and dz.shape[0] <= 20:          # label changed cells while they still fit
        sz = np.asarray(d.stock_z, float)
        for (r, c), v in np.ndenumerate(dz):
            if v:
                pct = f"\n{v / sz[r, c] * 100:+.0f}%" if sz[r, c] else ""
                ax.text(c, r, f"{v:+g}{pct}", ha="center", va="center", fontsize=6,
                        color="white" if abs(v) > 0.6 * m else "black")
    _ticks(ax, d)
    fig.colorbar(im, ax=ax, label=f"edited - stock ({d.z_unit})")


def _surface(fig: Figure, d: Data):
    ax = fig.add_subplot(projection="3d")
    X, Y = np.meshgrid(d.x, d.y)
    SX, SY = np.meshgrid(d.stock_x, d.stock_y)
    ax.plot_surface(X, Y, np.asarray(d.z, float), cmap="viridis", alpha=0.8, linewidth=0)
    ax.plot_wireframe(SX, SY, np.asarray(d.stock_z, float), color="black", linewidth=0.6, label="stock")
    ax.set_xlabel(d.x_unit, fontsize=7)
    ax.set_ylabel(d.y_unit, fontsize=7)
    ax.set_zlabel(d.z_unit, fontsize=7)
    ax.tick_params(labelsize=6)
    ax.legend(fontsize=7, loc="upper left")


def _f(v) -> str:
    return f"{v:g}" if isinstance(v, (int, float)) else str(v)
