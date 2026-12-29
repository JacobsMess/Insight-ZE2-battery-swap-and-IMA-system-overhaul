"""Calibration charts: every view draws for each table kind, and the difference is edited minus stock."""
import io

import numpy as np
import pytest
from matplotlib.figure import Figure

from insight_live import plot


def data(kind="2d", **kw):
    base = dict(name="EV budget", kind=kind, x=[10, 20, 30], y=[40, 80], z=[[1, 2, 3], [4, 5, 6]],
                stock_x=[10, 20, 30], stock_y=[40, 80], stock_z=[[1, 2, 3], [4, 5, 6]],
                x_unit="km/h", y_unit="%", z_unit="W")
    if kind == "1d":
        base.update(y=[], stock_y=[], z=[[1, 2, 3]], stock_z=[[1, 2, 3]])
    if kind == "words":
        base.update(x=["a", "b"], stock_x=["a", "b"], y=[], stock_y=[], z=[[5, 6]], stock_z=[[5, 6]])
    base.update(kw)
    return plot.Data(**base)


@pytest.mark.parametrize("kind", ["1d", "2d", "words"])
def test_every_view_draws(kind):
    fig = Figure()
    for view in plot.views(kind):
        plot.draw(fig, data(kind), view)
        assert fig.axes and "no changes from stock" in fig._suptitle.get_text()
        fig.savefig(io.BytesIO(), format="png")      # really renders


def test_3d_only_for_2d_tables():
    assert "3D" in plot.views("2d") and "3D" not in plot.views("1d") and "3D" not in plot.views("words")
    fig = Figure()
    plot.draw(fig, data("1d"), "3D")              # falls back rather than failing
    assert "curves" in fig._suptitle.get_text()


def test_difference_values_and_labels():
    d = data(z=[[1, 2, 3], [4, 5, 9]])
    assert np.array_equal(d.delta(), [[0, 0, 0], [0, 0, 3]])
    fig = Figure()
    plot.draw(fig, d, "Difference")
    texts = [t.get_text() for t in fig.axes[0].texts]
    assert texts == ["+3\n+50%"]                 # only the changed cell is labelled
    assert "no changes" not in fig._suptitle.get_text()


def test_axis_edit_is_flagged():
    d = data(x=[10, 25, 30])
    assert d.axes_changed
    fig = Figure()
    plot.draw(fig, d, "Heatmaps")
    assert "axes changed" in fig._suptitle.get_text()
