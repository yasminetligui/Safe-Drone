/**--------------------------------------------------------------------------
 * @file     log.c
 * @author   Urban Willi
 * @date     Feb, 2024
 * @brief    Organize logging to files (csv and maybe text)
 * ---------------------------------------------------------------------------
 * Robust and Safe Systems Center Fribourg
 * HES-SO - Haute école d’ingénierie et d’architecture Fribourg HEIA Fribourg
 * Passage du Cardinal 13B / Halle Bleue
 * CH-1700 Fribourg
 * Switzerland
 * ---------------------------------------------------------------------------*/

#include "bldc_controller_simulator/log.h"

static FILE *fp_sim_steps;
static FILE *fp_student_io;

void log_init()
{
    /* Print detected OS to console */
    #ifdef _WIN32
        CreateDirectory("..\\..\\logs", NULL);
    #elif __unix__
        system("mkdir -p ../../logs");
    #else
        printf("Failed to verify if logs folder exists, OS unknown.\n");
    #endif


    setlocale(LC_NUMERIC, "en_US");
    
    if (LOG_SIM_STEPS)
    {
        if (LOG_CREATE_FILE_WITH_TIMESTAMP)
        {
            /* TODO: Create timestamp in file name */
        }
        else
        {
            fp_sim_steps = fopen("../../logs/simulation_steps.csv", "w");
        }

        fputs("Theta_m;omega_m;i_a;i_b;i_c;v_a;v_b;v_c;step_size\n", fp_sim_steps);
    }
    if (LOG_STUDENT_IO)
    {
        if (LOG_CREATE_FILE_WITH_TIMESTAMP)
        {
            /* TODO: Create timestamp in file name */
        }
        else
        {
            fp_student_io = fopen("../../logs/student_input_output.csv", "w");
        }
        fputs("previous_mode     new_mode          cause                  sim_time           target_rpm         actual_rpm         torque             temperature      hall_s1      hall_s2     hall_s3     bridge_s1   bridge_s2   bridge_s3   bridge_s4   bridge_s5   bridge_s6   bridge_pwm   enable  sto_active_low\n\n", fp_student_io);
        
    }
}

void log_close()
{
    if (LOG_SIM_STEPS)
    {
        fclose(fp_sim_steps);
    }
    if (LOG_STUDENT_IO)
    {
        fclose(fp_student_io);
    }
}

void log_sim_steps(const double numeric_approx[][RK_ODE_SYSTEM_SIZE], const phaseVoltages *phase_voltages)
{
    static int row = 0;

    for (; row < RK_NUMBER_STEPS + 1; row++)
    {
        for (int col = 0; col < RK_ODE_SYSTEM_SIZE; col++)
        {
            fprintf(fp_sim_steps, LOG_P_FLOAT ";", numeric_approx[row][col]);
        }

        fprintf(fp_sim_steps, LOG_P_FLOAT ";" LOG_P_FLOAT ";" LOG_P_FLOAT ";" LOG_P_FLOAT "\n", phase_voltages->v_a, phase_voltages->v_b, phase_voltages->v_c, RK_STEP_SIZE);
    }

    row = 1;
}

void log_student_io(const pwmMosfets *bridge, const bool sto_active_low, double target_rpm, double actual_rpm, double torque, double temp, const hallSensors *halls, const bool enable, const double sim_time, char *cause, char *mode_precedent, char *nouveau_mode)
{
    fprintf(fp_student_io, "%-15s;  %-15s;  %-32s;  " LOG_P_FLOAT ";          " LOG_P_FLOAT ";          " LOG_P_FLOAT ";          " LOG_P_FLOAT ";          " LOG_P_FLOAT ";          %i;           %d;          %d;          %d;          %d;          %i;          %i;          %i;          %i;          %i;          %i;          %i\n", mode_precedent, nouveau_mode, cause, sim_time, target_rpm, actual_rpm, torque, temp, halls->h1, halls->h2, halls->h3, bridge->gate1, bridge->gate2, bridge->gate3, bridge->gate4, bridge->gate5, bridge->gate6, bridge->pwm, enable, sto_active_low);
}