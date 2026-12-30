# Honda Insight ZE2 firmware: small parts for an AI to read

Upload README.md plus ONE part per message or chat. Every part has the full function bodies first, then the calibration values and named globals they use.

DAT_xxxxxxxx = unidentified data at that address (type unknown, declaration left out). FUN_ = unidentified function, not included.

Source: Honda stock images 37805-RBJ-3150 (PCM), 37806-RBJ-3150 (CVT), 1K001-RBJ-J040 (motor half of the MCM), 1K101-RBJ-J060 (battery half of the MCM, BECM), decompiled with Ghidra 12.2.
The car's exact installed versions are not confirmed yet. J040 matches its logged torque limits.
[verified] / [inferred] and names ending _inf come from the earlier analysis. Re-derive them from the code and values, don't assume them.

## Parts
- `PCM_1_can_receive.c` (14 KB): from 37805-RBJ-3150: can_rx_check rx_111_decode rx_13D_decode rx_141_decode rx_147_decode rx_169_decode rx_179_decode rx_231_decode rx_261_decode rx_307_decode rx_41B_decode rx_1A4_decode rx_1AA_decode
- `PCM_2_torque_and_power_limits.c` (41 KB): from 37805-RBJ-3150: ima_torque_limits power_to_torque battery_to_shaft_power torque_windows torque_windows_from_169_inf total_torque_demand
- `PCM_3_soc_and_battery_power.c` (29 KB): from 37805-RBJ-3150: soc_band_classifier battery_power_limits cruise_charge_target_inf charge_torque_inf
- `PCM_4_ev_cruise.c` (38 KB): from 37805-RBJ-3150: ev_fuel_cut_master_permit ev_fault_inhibit ev_budget_to_load_and_compare cylinder_idle_transition cylinder_idle_sequencer cylinder_idle_time_limit valve_pause_permit
- `PCM_5_mode_state_machine.c` (20 KB): from 37805-RBJ-3150: ima_manager ima_mode_inputs_inf ima_mode_state_machine
- `PCM_7_assist_and_regen.c` (58 KB): from 37805-RBJ-3150: ima_torque_drive assist_candidates regen_target_inf driver_torque_demand_inf friction_torques_inf
- `PCM_6_pedal_and_can_transmit.c` (57 KB): from 37805-RBJ-3150: pedal_process pedal_or_cruise_load pedal_load_scale pedal_to_load_maps driver_load_request ican_task
- `CVT_1_can_and_torque_input.c` (30 KB): from 37806-RBJ-3150: rx_115_decode rx_12F_decode rx_141_handler rx_141_decode rx_179_decode rx_17D_decode motor_torque_unit_convert motor_torque_select input_torque_estimate can_tx_builders_and_rx_179
- `CVT_2_torque_ceiling.c` (53 KB): from 37806-RBJ-3150: torque_arbitration_inf
- `CVT_3_pressure_gain_and_speed_monitor.c` (11 KB): from 37806-RBJ-3150: pressure_gain_select_inf range_state_9170_inf input_torque_gain_offset dtc_p1890_monitor
- `MCM_1_can_receive_and_transmit.c` (44 KB): from 1K001-RBJ-J040: can_rx_supervise can_tx_tunnel tunnel_tx_offset tunnel_tx_route becm_uart_task
- `MCM_2_torque_and_thermal_limits.c` (50 KB): from 1K001-RBJ-J040: motor_torque_limits_from_maps motor_thermal_limits get_hv_side_temperature get_hv_voltage get_motor_rpm hv_sense_frame_decode hv_sense_uart_rx
- `MCM_3_can_and_limits_task.c` (61 KB): from 1K001-RBJ-J040: can_and_limits_task
- `MCM_4_drive_mode_task.c` (73 KB): from 1K001-RBJ-J040: set_drive_request drive_mode_task
- `MCM_5_motor_control.c` (49 KB): from 1K001-RBJ-J040: motor_control_task
- `BECM_1_can_messages.c` (33 KB): from 1K101-RBJ-J060: can_rx_tx_10ms can_tx_10ms can_tx_all can_tx_0x169 build_0x169 can_tx_0x179 build_0x179 can_tx_0x231 build_0x231 can_tx_0x261 build_0x261 can_tx_0x307 build_0x307 can_tx_0x166 build_0x166 can_tx_0x143 can_tx_0x111 can_tx_0x141 can_tx_0x115_to_mcm can_tx_0x17d_to_mcm can_tx_0x318_to_mcm can_send can_send_route send_to_mcm_buffer sio2_send_frame_to_mcm honda_checksum split_u16 pack_bits8 can_rx_10ms can_receive_route can_rx_i_can_dispatch can_rx_f_can_dispatch can_rx_check_inf rx_0x111 rx_0x115 rx_0x141 rx_0x143 rx_0x158 rx_0x17d rx_0x19c rx_0x21e
- `BECM_2_final_limits_0x179_0x169_0x261.c` (29 KB): from 1K101-RBJ-J060: final_limits_10ms final_limits limits_to_can discharge_limit_final charge_limit_final high_soc_forced_discharge_check get_regen_block_flag torque_limits_to_can torque_limits regen_torque_at_mcm_limit temperature_fault_power_cap get_sensor_fault_power_cap undervoltage_flags block_overvoltage_active limit_reason_flags
- `BECM_3_power_maps_and_combine.c` (25 KB): from 1K101-RBJ-J060: power_limits_10ms discharge_limit_combine charge_limit_combine discharge_limit_maps charge_limit_maps discharge_limit_undervoltage charge_limit_overvoltage discharge_limit_hold_request_inf discharge_limit_low_block_voltage get_temperatures_slow
- `BECM_4_peak_timers_and_overheat.c` (35 KB): from 1K101-RBJ-J060: discharge_limit_peak_timer charge_limit_peak_timer discharge_limit_peak_timer_unheated charge_limit_peak_timer_unheated discharge_limit_overheat charge_limit_overheat battery_heat_state battery_heat_estimate
- `BECM_5_voltage_limits.c` (33 KB): from 1K101-RBJ-J060: pack_undervoltage_check pack_overvoltage_check block_undervoltage_check block_overvoltage_check block_imbalance_check discharge_limit_pack_undervoltage discharge_limit_block_undervoltage discharge_limit_block_imbalance charge_limit_pack_overvoltage charge_limit_block_overvoltage block_voltage_upper_limit block_voltage_lower_limit
- `BECM_6_measurements.c` (32 KB): from 1K101-RBJ-J060: pack_measurements_10ms block_voltages_receive sio0_read_frame block_voltages_decode block_voltages_plausibility block_voltages_spread_check get_block_voltages_raw filter_block_voltages pack_voltage_min_max battery_current_from_adc battery_current_range_compare battery_current_diagnosis filter_battery_current calc_battery_power calc_inverter_dc_power dcdc_power_estimate read_temperature_sensors assign_block_temperatures battery_temperature_min_max
- `BECM_7_soc_count_and_states.c` (41 KB): from 1K101-RBJ-J060: soc_1s soc_update soc_inputs_10ms soc_filter_current soc_count_and_clamp soc_coulomb_count soc_state_0_to_2 soc_state_3_and_4 soc_state_5_to_7 soc_state_8_and_9 soc_preset_by_command soc_rescale_for_display
- `BECM_8_soc_full_and_empty_detection.c` (53 KB): from 1K101-RBJ-J060: soc_correction_detect calc_soc_current_zone soc_correction_by_zone soc_detect_from_power_limits soc_detect_full_overvoltage soc_detect_full_strong_charge_inf soc_detect_empty_strong_discharge_inf soc_detect_full_light_charge_inf soc_detect_empty_light_discharge_inf soc_detect_full_rest_inf soc_detect_empty_rest_inf
- `BECM_9_state_machine_and_faults.c` (42 KB): from 1K101-RBJ-J060: tick_1ms_isr background_dispatch battery_control_10ms battery_state_10ms battery_state_inputs battery_state_machine current_vs_mcm_check voltage_vs_mcm_check current_stuck_check over_temperature_check temperature_sensor_check battery_deterioration_check battery_deterioration_limits_inf battery_deterioration_voltage_inf usable_capacity_check charge_state_check_inf dtc_fail dtc_pass dtc_active battery_fan_100ms battery_fan_level

## Units

- Torque: 0.02 Nm per bit on CAN and in the PCM. 0.049 Nm (0.02 x 245/100) inside the CVT ECU. 0.01 Nm, or Nm x 256 where the name ends `_q8`, in the motor ECU.
- State of charge 0.01 %. Power W. Speed km/h. Temperature 0.1 C.
- HV voltage: 0.05 V. V x 256 where the name ends `_q8`.
- Battery ECU: voltage 0.01 V (per block of 12 cells, 7 blocks), current 0.01 A, positive = discharge. `chg_` limits are negative watts, `dis_` limits positive. Most values come with a status: 1 = valid, 0 = not received yet, 2 or 4 = not trusted now, 8 = failed.
- Positive motor torque and power is assist (discharge), negative is regen (charge).
- Gains are usually 0x8000 = 1.0 in the PCM and CVT, and 0x4000 = 1.0 in the motor ECU.

## Limits

- This is for reading. It won't build into working firmware.
- The images start at 0x8000 (PCM, CVT) and 0x10000 (motor and battery ECU). The boot code below that isn't in Honda's files.
- Types and signedness are Ghidra's guesses. Trust the table types in the calibration file more.
- A plain number such as `0x1a184` in an address sum is a calibration address: look it up in the calibration file.
- `extraout_r0` is the value the call just before it returned. `in_r0` and `unaff_r9` are registers Ghidra couldn't explain, mostly in interrupt and task-switch code.
- PCM function 0xa0b58 (operating system code) didn't decompile.
- Tables marked "no direct reference" were found by their shape and may be reached through a pointer or not be tables.
- `in_C` in the battery ECU is the carry bit of the status word, read when interrupts are switched off and on.

## Suggested prompt
The attached file has complete decompiled function bodies, calibration values and globals. Confirm that you can see the sections FUNCTIONS, CALIBRATION VALUES USED, GLOBALS USED and OTHER FUNCTIONS CALLED before you start. If any is missing, stop and say the file was cut off.
Trace how this ECU limits torque and power. For each claim, quote the code line and the calibration value. Mark it proven, likely or unknown. Don't rely on the names or comments alone. List which functions or parts you need next.
