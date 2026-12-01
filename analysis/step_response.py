"""Plot the logged closed-loop step responses and compute step-response metrics.

Usage:
    python analysis/step_response.py

Reads the CSV logs in data/ and writes figures to assets/.
"""
from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np
import pandas as pd

ROOT = Path(__file__).resolve().parents[1]
DATA = ROOT / "data"
ASSETS = ROOT / "assets"
ASSETS.mkdir(exist_ok=True)


def step_metrics(t, y, t_step, y0, y1, band=0.05):
    """Rise time (10-90 %), overshoot, settling time (±band) and steady-state error."""
    after = t >= t_step
    t, y = t[after], y[after]
    span = y1 - y0
    frac = (y - y0) / span

    def first_cross(level):
        idx = np.argmax(frac >= level)
        if idx == 0:
            return t[0]
        # linear interpolation between samples
        f0, f1, t0, t1 = frac[idx - 1], frac[idx], t[idx - 1], t[idx]
        return t0 + (level - f0) * (t1 - t0) / (f1 - f0)

    rise = first_cross(0.9) - first_cross(0.1)
    overshoot = max(0.0, (np.max(frac) - 1.0) * 100)
    outside = np.abs(y - y1) > band * abs(span)
    settle = (t[np.where(outside)[0][-1] + 1] - t_step) if outside.any() else 0.0
    tail = t >= t[-1] - 2.0
    sse = np.mean(np.abs(y1 - y[tail]))
    return dict(rise_time_s=rise, overshoot_pct=overshoot, settling_time_s=settle, steady_state_error_rpm=sse)


def main():
    # --- Experiment 1: setpoint step 500 -> 1000 RPM ---------------------------------
    df = pd.read_csv(DATA / "closed_loop_step_500_to_1000.csv")
    t, y, r, u = (df[c].to_numpy() for c in ["time_s", "speed_rpm", "setpoint_rpm", "controller_output"])
    t_step = t[np.argmax(np.diff(r) != 0) + 1]
    m = step_metrics(t, y, t_step, 500, 1000)
    print("Step 500 -> 1000 RPM")
    for k, v in m.items():
        print(f"  {k:24s} {v:8.3f}")

    fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(9, 6), sharex=True, gridspec_kw={"height_ratios": [3, 1.4]})
    ax1.step(t, r, where="post", color="k", ls="--", lw=1.2, label="Setpoint")
    ax1.plot(t, y, color="tab:blue", lw=1.6, label="Measured speed")
    ax1.axhspan(950, 1050, color="tab:green", alpha=0.08, label="±5 % band")
    ax1.set_ylabel("Speed [RPM]")
    ax1.set_title(
        f"Closed-loop PID step response — overshoot {m['overshoot_pct']:.0f} %, "
        f"rise {m['rise_time_s'] * 1000:.0f} ms, settling {m['settling_time_s']:.2f} s"
    )
    ax1.legend(loc="lower right")
    ax1.grid(alpha=0.3)
    ax2.plot(t, u, color="tab:orange", lw=1.4)
    ax2.set_ylabel("Controller\noutput")
    ax2.set_xlabel("Time [s]")
    ax2.grid(alpha=0.3)
    fig.tight_layout()
    fig.savefig(ASSETS / "step_500_to_1000.png", dpi=120)

    # --- Experiment 2: speed change 2000 -> 1000 RPM (raw log) ------------------------
    df2 = pd.read_csv(DATA / "pid_step_2000_to_1000.csv")
    df2 = df2[~df2["time_s"].duplicated(keep="first")]  # drop trailing rows where the logger froze the clock
    # The setpoint column of this log is not aligned with the run, so the step instant is taken
    # from the controller output (first large drop).
    t2, y2, u2 = (df2[c].to_numpy() for c in ["time_s", "speed_rpm", "controller_output"])
    t_step2 = t2[np.argmax(np.diff(u2) < -10) + 1]
    m2 = step_metrics(t2, y2, t_step2, 2000, 1000)
    print("Speed change 2000 -> 1000 RPM")
    for k, v in m2.items():
        print(f"  {k:24s} {v:8.3f}")
    fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(9, 5), sharex=True, gridspec_kw={"height_ratios": [3, 1.4]})
    ax1.plot(df2["time_s"], df2["speed_rpm"], color="tab:blue", lw=1.6, label="Measured speed")
    ax1.set_ylabel("Speed [RPM]")
    ax1.set_title(f"Speed change 2000 → 1000 RPM — undershoot {m2['overshoot_pct']:.0f} %, settling {m2['settling_time_s']:.2f} s")
    ax1.grid(alpha=0.3)
    ax1.legend(loc="upper right")
    ax2.plot(df2["time_s"], df2["controller_output"], color="tab:orange", lw=1.4)
    ax2.set_ylabel("Controller\noutput")
    ax2.set_xlabel("Time [s]")
    ax2.grid(alpha=0.3)
    fig.tight_layout()
    fig.savefig(ASSETS / "step_2000_to_1000.png", dpi=120)


if __name__ == "__main__":
    main()
