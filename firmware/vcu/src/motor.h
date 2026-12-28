// Torque against current for the Honda IMA motor.
#pragma once
float motor_amps(float nm);             // signed peak phase amps for a torque, on Honda's own current path
float motor_nm(float id, float iq);     // torque from measured currents, peak phase amps
float motor_loss_w(float amps, float rpm);
