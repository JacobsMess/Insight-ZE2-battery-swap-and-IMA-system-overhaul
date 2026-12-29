# Route recommendation: IMA control and Captur pack integration

> **Superseded 28 December 2026** by [vcu-yaris-project.md](vcu-yaris-project.md). Kept for its findings and reasoning.

9 December 2026. This compares the integration routes against what the firmware and log work has now established, and picks one. Costs are rough estimates for parts and tools only; labour is shown as effort.

## What constrains the choice

| Fact | Source | Consequence |
|---|---|---|
| The MPI's proven DC ceiling is about 170 V. The 600 V-class IGBTs are probably not the limit, but the DC-link film capacitor and DC-DC ratings are unknown. | DMCM voltage axis stops at 170 V, BECM NiMH limit is about 168 V, HCH2 runs the same inverter generation at 158 V nominal | **34S2P (about 102–143 V) is the pack.** 68S (about 260 V) needs a different inverter and DC-DC. |
| Stock assist reaches the full 10 kW in the 111.7 V and 134.4 V rows from 1,500 to 3,000 rpm. | DMCM J540 table ([independent trace](../analysis/pcm-firmware/independent-fuelling-trace.md)) | A 34S pack that sags less than the NiMH already unlocks the whole stock envelope. |
| The PCM decides fuel cut and EV cruise. EV cruise needs enough SOC (≥50 % entry, <45 % exit, cal 0x1BD5E) and ends on rising demand, not on an rpm or MCM signal. | [PCM analysis](../analysis/pcm-firmware/pcm-fuelling-and-mitm.md) | **No MCM replacement can force more EV cruise.** The lever is the SOC reported on `0x231`, which travels on the external I-CAN harness and can be intercepted there. |
| The BECM–DMCM link stays inside the MCM. The BECM reads the pack through the isolated 48-pin `0102N2T` helper. | J's board inspection and photos | A harness MITM can't touch `0x179`. The pack data enters the BECM through the helper's isolated link, or through the analogue taps upstream of it. |

## Update: J's choice

J prefers option B (Open-sight), because it removes battery spoofing, owns the Captur BMS and fans/pumps, and leaves room for more power. That's a sound end state. The cost and effort comparison below still stands. Run the cheap SOC MITM test first either way: B's EV-cruise gain comes from the same SOC lever. The integration plan is in [`open-sight-integration.md`](open-sight-integration.md).

**Later on 9 Dec:** the J-series firmware shows the BECM is the MCM's I-CAN gateway and the DMCM gets its inputs over a UART from it. So replacing only the BECM (keeping Honda motor control) is a credible stage 1 towards Open-sight. See [`../analysis/firmware-j-series`](../analysis/firmware-j-series/).

## The options

| Route | What it is | Parts (est.) | Effort | Risk | Gives |
|---|---|---|---|---|---|
| **A. Analogue tap spoof** ([`boards/mcm-spoof`](../boards/mcm-spoof)) | Stock MCM kept. The board feeds 9 divided cell taps, 3 NTCs and a Hall offset, and splits the IMA CAN | £100–200 (JLC board, 4 CAN, HV island) | Medium. Design exists (v0.11). Bring-up and tuning | Medium. HV divider ladder on the board; SOC is nudged, not set | Full stock behaviour on 34S2P, plus the `0x231` MITM on the same board |
| **Helper-link spoof** | Stock MCM kept. Cut the `0102N2T` → M32R link on the LV side of the isolator and inject frames built from the Captur BMS data | £30–60 (MCU, CAN, logic analyser) | Unknown until the link is captured: a plain UART is a few weekends, a checksummed or challenge protocol is much more | Low HV risk (all LV side). The MCM board is modified | Exact cell, temperature and SOC data with no HV analogue parts |
| **BECM recal + `0x231` MITM** | Reflash the M32R with Captur limits and capacity, MITM SOC to the PCM | £50–150 (J2534 or bench flasher, spare MCM) | High. M32R reverse engineering, Honda flash security, checksums | Brick risk; mitigated by the donor MCM | Native capacity and limits. Still needs a pack-data spoof (A or helper) because the taps don't match 34S |
| **B. Open-sight** ([`boards/mcm-replacement`](../boards/mcm-replacement)) | New board replaces the MCM and drives the MPI gates with OpenInverter logic, emulating the MCM on CAN | £150–300 plus resolver and gate-interface work | Very high. FOC tuning on an unknown motor, MPI interface, full MCM emulation | High. Shoot-through, PCM faults, no Honda safety logic | More than 10 kW (bounded by motor, MPI thermal and the 170 V ceiling). **No more EV cruise than the MITM gives** |
| **C. ZombieVerter** | ZombieVerter + Toyota inverter replaces MCM and MPI, 68S | £400–700 plus a DC-DC and packaging | Very high. The Toyota logic doesn't drive the Honda motor as-is, and PCM integration means full MCM emulation | High | Up to about 40 kW on paper, at the cost of everything Honda coordinates |

## Recommendation

**Keep the stock MCM, MPI and PCM, run 34S2P, and spoof the BECM's pack inputs. Use the `0x231` SOC MITM as the EV-cruise lever.**

This is the cheapest route, and the only one where Honda's own controllers keep doing motor control, fuel coordination, regen and fault handling. The 170 V ceiling removes most of B's and C's advantage, and the PCM analysis shows a new motor controller doesn't buy more EV cruise anyway.

Order of work:

1. **Capture the helper link first.** One logic-analyser session on the M32R side of the `0102N2T` isolator, using the donor MCM on 12 V with a bench HV supply (current-limited) feeding the taps. Record baud, framing and how frames change as one tap voltage moves.
2. **If it's a plain serial stream**, build the helper-link spoof. It replaces A's HV divider, NTC DACs and isolated analogue island with a small MCU on the LV side, and can set temperatures and cell values exactly.
3. **If it's checksummed, encrypted or bidirectional beyond simple polling**, build option A as designed. It's ready and already rated for stage 1 (150 V).
4. **Either way, add the `0x231` SOC MITM** (option A's split CAN, or the existing logger hardware) and run the 40 / 60 / 75 % SOC test from [`TODO.md`](../TODO.md).
5. **Hold B in reserve** for later if more than 10 kW becomes the goal. Drop C unless the plan moves to 68S and a full powertrain swap.

Open question for both spoofs: the Captur modules in 34S2P hold about 10.4 Ah (1.2 kWh / 230 V across two parallel strings) against the NiMH's 5.75 Ah. The BECM's coulomb count will run nearly twice as fast as the real pack. Check whether the Hall current signal goes through the helper or straight to the M32R. If it goes through the helper, the link spoof can halve it. If it goes straight to the M32R, A's Hall offset or a BECM recal has to correct it.
