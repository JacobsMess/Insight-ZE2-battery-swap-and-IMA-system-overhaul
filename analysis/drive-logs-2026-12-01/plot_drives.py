"""Overview plots of the synced signals, x axis = video time (s)."""
import sys
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import pandas as pd

def shade_engine_off(ax, t, rpm):
    off = (rpm == 0).to_numpy()
    edges = [i for i in range(1, len(off)) if off[i] != off[i - 1]]
    starts = ([0] if off[0] else []) + [e for e in edges if off[e]]
    ends = [e for e in edges if not off[e]] + ([len(off) - 1] if off[-1] else [])
    for s, e in zip(starts, ends):
        ax.axvspan(t.iloc[s], t.iloc[e], color="0.85", lw=0)

def plot(df, title, panels, out):
    fig, axs = plt.subplots(len(panels), 1, sharex=True, figsize=(14, 2.2 * len(panels)))
    for ax, (cols, label) in zip(axs, panels):
        shade_engine_off(ax, df.video_t, df[panels[0][0][0]])
        for c in cols:
            ax.plot(df.video_t, df[c], lw=0.7, label=c.split(".")[-1])
        ax.set_ylabel(label); ax.grid(alpha=0.3); ax.legend(loc="upper right", fontsize=7)
    axs[0].set_title(title + "  (grey = engine stopped)")
    axs[-1].set_xlabel("video time (s)")
    fig.tight_layout(); fig.savefig(out, dpi=110)

if __name__ == "__main__":
    d1 = pd.read_csv(sys.argv[1]); d2 = pd.read_csv(sys.argv[2])
    plot(d1, "can1 = IMA-CAN vs 20261201_162118.mp4", [
        (["PCM_Engine.EngineSpeed", "IMA_MotorStatus.MotorSpeed"], "rpm"),
        (["PCM_IMA_TorqueRequest.TorqueRequest", "IMA_TorqueStatus.TorqueActual",
          "IMA_TorqueStatus.TorqueMaxAvailable", "IMA_TorqueStatus.TorqueMinAvailable"], "Nm"),
        (["IMA_MotorStatus.HV_DC_Voltage"], "V"),
        (["IMA_BatteryPower.BatteryPower"], "W"),
        (["IMA_SOC.SOC"], "SOC %"),
        (["PCM_Engine.FuelCut", "PCM_Status173.AllCylinderIdle"], "flags")], "can1_overview.png")
    plot(d2, "can2 = F-CAN (+HDS UDS) vs 20261201_163523.mp4", [
        (["Powertrain_17C.EngineSpeed"], "rpm"),
        (["VehicleSpeed_158.VehicleSpeed"], "km/h"),
        (["torque_target_Nm", "torque_actual_Nm"], "Nm"),
        (["batt_current_A"], "A"),
        (["batt_voltage_V", "inverter_voltage_V"], "V"),
        (["soc_pct"], "SOC %"),
        (["fuel_cut"], "fuel cut")], "can2_overview.png")
