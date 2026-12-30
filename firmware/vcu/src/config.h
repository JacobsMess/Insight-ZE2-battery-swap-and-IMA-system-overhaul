// Limits and timings. Section numbers refer to docs/vcu-yaris-project.md. "Start" = starting value, not measured.
#pragma once

#define CONTROL_MS            10
#define DT                    (CONTROL_MS * 0.001f)

// ---- Timeouts, ms. The control loop adds up to 10 ms, so 40 here meets the 50 ms requirement (R4).
#define T_REQUEST_MS          40      // 0x115
#define T_ENGINE_MS           100     // 0x17D
#define T_CVT_MS              100     // 0x13D
#define T_SPEED_MS            200     // F-CAN speeds
#define T_INVERTER_MS         40      // 0x190, 0x19A and the echoed counter
#define T_CELLS_MS            500     // 13.7: no cell data, zero torque
#define T_BMS_SILENT_MS       1000    // 13.7: open the contactors
#define T_SLOW_MS             2500    // slow BMS values are read every 720 ms
#define T_IMA_TX_MS           200     // R11: the CVT may have switched to its fixed torque map
#define T_SNAPSHOT_MS         50      // control loop stalled: the transmit interrupt sends zeros

// ---- Ignition, start-up and shutdown
#define IGN_ON_MS             50
#define IGN_OFF_MS            1000    // a crank dip is not a key-off. Start
#define WAKE_TIMEOUT_MS       5000
#define CHECK_TIMEOUT_MS      15000   // includes waiting for a charged bus to bleed down
#define DCDC_RISE_MS          5000
#define DCDC_OK_V             13.0f   // Start
#define DISCHARGE_TIMEOUT_MS  30000
#define RPM_HOLD_MS           5000    // no speed message for this long counts as a stopped engine

// ---- Contactors (13.2)
#define DEAD_BUS_V            20.0f
#define EMF_V_PER_RPM         0.055f  // model: 41-49 V per 1000 rpm, plus margin. A turning motor charges the bus
#define DEAD_CHECK_MAX_RPM    2500.0f // above this the motor's own voltage could hide a weld
#define PACK_AGREE            0.02f   // 9005 against 9006
#define PRECHARGE_FRACTION    0.95f
#define PRECHARGE_TIMEOUT_MS  3000
#define PRECHARGE_HALF_MS     1200    // a bus that reaches 95 % in 3 s is past 50 % well before this
#define PACK_RECENT_MS        200     // the pack voltage must be this new to match it against the bus
#define BLEED_TIMEOUT_MS      15000   // a charged bus bleeds down through the inverter's own load. Start
#define MAIN_PICKUP_MS        100
#define CLOSE_VERIFY_MS       300
#define CLOSE_AGREE           0.02f
#define CLOSE_DROOP           0.01f   // a bus that sags with precharge off means main+ is open
#define OPEN_CURRENT_A        5.0f
#define OPEN_WAIT_MS          500
#define OPEN_FALL_MS          2000
#define COIL_SUPPLY_MIN_V     6.0f    // below this with a coil on, the hardware chain has opened
#define CELL_FAULT_MS         200     // two readings
#define COIL_SETTLE_MS        60
#define COIL_OFF_MAX_A        0.08f
#ifndef BOARD_DUAL
#define COIL_MAIN_P_A         0.30f, 0.90f    // 22.8 ohm [V], 10-15 V and temperature
#define COIL_PRECHARGE_A      0.10f, 0.40f    // about 56 ohm [V]
#else                                 // the high-side switches' sense varies a lot between parts: "coil present" only
#define COIL_MAIN_P_A         0.15f, 1.40f
#define COIL_PRECHARGE_A      0.05f, 0.80f
#endif

// ---- Pack (13.3). All start values until the cell limits are confirmed
#define CELL_DIS_FULL_V       3.40f
#define CELL_DIS_ZERO_V       3.10f
#define CELL_CHG_FULL_V       3.95f
#define CELL_CHG_ZERO_V       4.05f
#define CELL_HARD_MAX_V       4.20f
#define CELL_HARD_MIN_V       3.00f
#define TEMP_FULL_C           40.0f
#define TEMP_ZERO_C           50.0f
#define TEMP_OPEN_C           60.0f
#define TEMP_MIN_CHARGE_C     5.0f
#define TEMP_HALF_DISCHARGE_C 0.0f
#define PACK_MAX_A            150.0f  // 175 A class fuse. Start
#define REGEN_MAX_W           10700.0f
#define PACK_CURRENT_SIGN     1.0f    // + = discharge. NOT CHECKED: test T4 decides
#define CHARGE_REFUSED_A      5.0f
#define CHARGE_REFUSED_MS     1000

// ---- Torque (13.3, 13.4)
#define EFFICIENCY            0.80f   // Start
#define TORQUE_RISE_NM_S      200.0f
#define LIMIT_RISE_NM_S       50.0f
#define LIMP_NM               20.0f
#define MISMATCH_NM           15.0f
#define MISMATCH_MS           1000
#define MISMATCH_MIN_RPM      700.0f
#define BURST_W               10000.0f // 10 s above this, then 60 s below it
#define BURST_S               10.0f
#define BURST_REST_S          60.0f
#define INV_HOT_FULL_C        70.0f   // Start
#define INV_HOT_ZERO_C        85.0f
#define MOTOR_SENSOR_FITTED   0       // set to 1 once the winding sensor exists and is calibrated
#define MOTOR_HOT_FULL_C      110.0f  // Start
#define MOTOR_HOT_ZERO_C      140.0f
#define WHEEL_LOCK_MIN_KPH    10.0f   // a wheel under half the fastest one, above this speed, stops regen
#define SPEED_FADE_RPM        300.0f  // torque fades to zero over this span below the max_rpm parameter
#define FLARE_RPM_S           3000.0f // log only until harder driving has been logged

// ---- Inverter
#define AMPS_MAX              283.0f  // 200 A RMS
#define INV_START_MAX_RPM     2000.0f // the inverter can't see speed while off, so the VCU blocks a start above this
#define INV_START_MS          500     // no run mode by then: drop enable and try again (the inverter needs a fresh edge)
#define INV_RETRY_MS          200
#define INV_START_TRIES       10
#define INV_SETTLE_MS         1500    // hold 0 A this long after run mode appears: the outputs start late
#define INV_HOLD_REPORT_MS    1000    // inverter silent: keep reporting the last torque this long, never less
#define HIGH_RPM              4000.0f // above this, keep the contactors closed and the inverter running
#define INV_OFF_RPM           2000.0f // on shutdown, wait for this before switching the outputs off

// ---- 12 V side
#define DCDC_EFFICIENCY       0.85f   // Start
#define DCDC_ASSUMED_W        1500.0f // used when its current sensor has failed

#define LIMIT_RAMP_W_MS       1.0f    // 0x179 rises like the stock MCM's; falls are immediate

// ---- Cooling. One relay powers the pump and the fan; each has its own speed signal. All start values
#define FAN_ON_C              45.0f   // coolant. The heatsink counts as 5 C cooler
#define FAN_OFF_C             40.0f
#define FAN_FULL_C            60.0f
#define FAN_MIN               0.3f

#define LIMP_CLEAR_MS         5000
#define SOC_COMMISSIONING     36.0f
#define SOC_SLEW_PCT_S        0.1f
#define IDLE_CHARGE_MAX_SOC   60.0f

// ---- Dual-mode board: Honda's MPI and DC-DC
#define T_MPI_MS              500     // Honda's own limit: no MPI frame, zero torque
#define T_MPI_BUS_MS          200     // bus voltage newer than this for the contactor checks. Start: the repeat rate is unknown
#define MPI_FAULT_FRAMES      31      // Honda's count for P1437
#define MPI_FAULT_CLEAR_MS    25000
#define MPI_OVERHEAT_C        150.0f  // reported as the temperature while the MPI says it's overheating
#define T_DCDC_LINK_MS        2000
#define DCDC_SEND_MS          50
#define T_24F_MS              200     // the PCM's DC-DC request. Start
#define DCDC_DEFAULT_V        13.9f   // Honda's value when 0x24F is lost
#define DCDC_MIN_V            12.0f   // the PCM's tables cover 12.0 to 14.6
#define DCDC_MAX_V            14.6f
#define MINI_BUS_AGREE        0.05f   // the OI mini must read back the bus voltage it was given
#define MINI_BUS_BAD_MS       1000
#define T_BLOCKS_MS           1000    // the monitor sends about 8 times a second

// ---- Dual-mode board: Honda's NiMH pack. Values with an address are from the stock battery ECU, 1K101-RBJ-J060
#define NIMH_BLOCKS           7       // 0x14631
#define NIMH_CELLS            12.0f   // per block, 0x14647
#define T_BLOCKS_NIMH_MS      400     // three frames of the block monitor
#define NIMH_GAP_V            2.0f    // a tap-to-tap reading under this isn't a block. Start
#define NIMH_BLOCK_VALID_MIN_V 6.0f   // outside these a tap is off or the service switch is out. Start
#define NIMH_BLOCK_VALID_MAX_V 24.0f
#define NIMH_CELL_OPEN_MIN_V  (10.0f / 12)   // open the contactors: the lowest and highest block voltages in Honda's tables
#define NIMH_CELL_OPEN_MAX_V  (20.0f / 12)
#define NIMH_PACK_MIN_V       84.0f   // 0x12268
#define NIMH_PACK_MAX_V       134.4f  // 0x12270
#define NIMH_PACK_FADE_V      4.0f    // Start
#define NIMH_FADE_V           0.5f    // per block. Start
#define NIMH_IMBALANCE_MS     100     // 0x10440
#define NIMH_IMBALANCE_CLEAR_V 0.3f   // Start
#define NIMH_TEMP_VALID_MIN_C -35.0f
#define NIMH_TEMP_VALID_MAX_C 85.0f
#define NIMH_TEMP_START_C     55.0f   // Honda's charge limit reaches zero here
#define NIMH_TEMP_OPEN_C      65.0f   // Start. Power is already zero at 60; Honda sets its fault at 75
#define NIMH_FAN_OFFSET_C     15.0f   // the pack's fan runs from 30 C, full at 15 under the coolant figure. Start
#define NIMH_ZERO_MV          1667.0f // 2.5 V x 0.667
#define NIMH_ZERO_TOL_MV      100.0f  // Start
#define NIMH_ZERO_SAMPLES     50
#define NIMH_IDLE_MS          1000
#define NIMH_NORMAL_MV_PER_A  6.667f  // 10 mV/A at the sensor: gain at 0x14934 with a 12-bit, 5 V converter (inferred)
#define NIMH_FINE_MV_PER_A    33.33f  // 50 mV/A, 0x14930
#define NIMH_FINE_MAX_A       35.0f   // 0x1496C
#define NIMH_MAX_A            230.0f
#define NIMH_RANGE_MISMATCH_A 10.0f   // 0x1505C
#define NIMH_CAPACITY_AS      11700.0f // 0x104B4: 100 % = 3.25 Ah
#define NIMH_CHARGE_EFFICIENCY 0.98f  // 0x128D0
#define NIMH_WINDOW_MIN       28.0f   // 0x12954: the count stops here until the pack has been seen empty
#define NIMH_WINDOW_MAX       72.0f   // 0x12952: or full
#define NIMH_FULL_MARK        75.0f   // 0x12CDE
#define NIMH_EMPTY_MARK       25.0f   // 0x12CE0
#define NIMH_MARK_MS          25000   // 0x12C9A
#define NIMH_DEAD_CHECK_RPM   1300.0f // at more, the motor's own voltage gets too close to the pack's to show a weld
#define NIMH_OVERCHARGE_W     2000.0f // charging this far past the limit for a second latches zero torque. Start
#define NIMH_OVERCHARGE_AS    2340.0f // then this much more opens the contactors: 80 to 100 % on Honda's scale. Start
#define NIMH_OPEN_RPM         3000.0f // with them open the motor makes up to 49 V per 1,000 rpm, and Honda's DC-DC is reported to stop at 155 V
