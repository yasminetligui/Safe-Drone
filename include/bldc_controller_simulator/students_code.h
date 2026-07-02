/**--------------------------------------------------------------------------
 * @file     students_code.h
 * @author   Urban Willi
 * @date     March, 2024
 * @brief    The trapezoidal controller loop and call of simulation. Students will edit this file.
 * 
 * 
 * ---------------------------------------------------------------------------
 * Robust and Safe Systems Center Fribourg
 * HES-SO - Haute école d’ingénierie et d’architecture Fribourg HEIA Fribourg
 * Passage du Cardinal 13B / Halle Bleue
 * CH-1700 Fribourg
 * Switzerland
 * ---------------------------------------------------------------------------*/

#pragma once

#include <gtk/gtk.h>

#include "bldc_controller_simulator/error.h"
#include "bldc_controller_simulator/simulation.h"
#include "bldc_controller_simulator/pid.h"
#include "bldc_controller_simulator/log.h"
#include "bldc_controller_simulator/custom_typedefs.h"
#include "bldc_controller_simulator/bldc_controller_simulator_window.h"


void *run_trapezoidal_controller(void *arg);
int update_values_gui(void *arg);
int set_initial_values_controller_io(BldcControllerSimulatorWindow *win);
void set_actual_rpm_label(BldcControllerSimulatorWindow *win, double raw_val);
void sim_cleanup();

// ajout

//void pid_init(PIDController *pid, double kp, double ki, double kd);
//double pid_compute(PIDController *pid, double setpoint, double actual_value, double dt);
bool ensure_safety_in_running_mode(bool is_running_mode, int current_mode);
bool calculate_rpm_deviation(double calculated_rpm, double actual_rpm);
void handle_degraded_mode(double *target_rpm);
bool Check50ms(int time_ms);
double CalculatedRPM(bool hall_sens, int *time_hall, double calculated_rpm);
bool CheckSTO(int current_mode, int *sto_timer);
bool CheckDEGRADED(int current_mode, int *degraded_timer);
bool CheckTemp145(int *temp1_timer, double temp);
bool CheckTemp100(int *temp2_timer, double temp);
bool CheckTemp90(int *temp3_timer, double temp);
bool Checkrpmdecrease(int t_timer,double new_rpm, double old_rpm);
bool measure_motortorque(double new_torque, double torque_average, int *torque_timer);
int SwitchOn(bool *sto_active_low, int target_mode, bool *enable);
char *mode_precedent(int current_mode);
char *nouveau_mode(int target_mode);