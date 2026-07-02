/**--------------------------------------------------------------------------
 * @file     students_code.c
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

#include "bldc_controller_simulator/students_code.h"

void *run_trapezoidal_controller(void *arg)
{
    int status = SUCCESS;
    BldcControllerSimulatorWindow *win;
    controllerIo *controller_io;

    motorQuantities motor_quant;
    pwmMosfets bridge_signals;
    hallSensors hall_sensors;
    bool sto_active_low;
    bool enable;
    double sim_time = 0;
    double sim_duration;
    int scenario;

    win = arg;
    controller_io = &(win->controller_io);

    /* Get initial values */
    g_mutex_lock(controller_io->mutex);
    motor_quant.actual_rpm = controller_io->motor_quant.actual_rpm;
    motor_quant.target_rpm = controller_io->motor_quant.target_rpm;
    motor_quant.temp = controller_io->motor_quant.temp;
    sto_active_low = controller_io->sto_active_low;
    sim_duration = controller_io->sim_duration;
    enable = controller_io->is_enabled;
    scenario = controller_io->scenario;
    g_mutex_unlock(controller_io->mutex);

    printf("Sim duration: %f\n", sim_duration);

    /* Setup */
    pthread_cleanup_push(sim_cleanup, NULL);
    log_init();

    int motor_target_previous_rpm=0;
    double time_since_begin_change=0;

    int current_mode=2;
    int target_mode=2;
    int STO_mode=0;
    int DEGRADED_mode=1;
    int RUNNING_mode=2;
    
    int sto_timer=0; //timer pour detecter 2000ms dans le mode sto
    int degraded_timer=0; //timer pour detecter 2000ms dans le mode degraded
    int temp1_timer=0; //timer pour check temperature
    int temp2_timer=0; //timer pour check temperature
    int temp3_timer=0; //timer pour check temperature
    int torque_timer=0;
    int torque_10micro=0;
    int time_hall=0; //temps qu'un hall sensor est actif
    double calculated_rpm=0; //rpm calculé a partir des hall sensor
    double rpm_50ms=0;
    double target_50ms=0;
    double rpm_cumul=0;
    double torque_cumul=0;
    double temp_50ms=0;
    int counter_rpm_50=0;
    bool HALL1;
    int time_ms=0;
    int torque_average=0;

    //utilité ?
    int nbr_etape_simulation=0;
    int old_rpm=0;
    int new_rpm=0;

    /*PIDController rpm_pid;
    pid_init(&rpm_pid, 1.0, 0.1, 0.01);*/
    int loop_counter = 0;

    controller_io = &(win->controller_io);

    status = run_simulation_step(&bridge_signals, sto_active_low, scenario, 0, &motor_quant, &hall_sensors);
    if (status != SUCCESS)
    {
        sim_time = sim_duration;
    }

    while (sim_time < sim_duration)
    {
        
        status = run_pid(motor_quant.target_rpm, motor_quant.actual_rpm, &bridge_signals.pwm);
        if (status != SUCCESS)
        {
            break;
        }

        status = run_inverter_mucontroller(&hall_sensors, &bridge_signals, sto_active_low);
        if (status != SUCCESS)
        {
            break;
        }
    

        status = run_simulation_step(&bridge_signals, sto_active_low, scenario, sim_time, &motor_quant, &hall_sensors);
        if (status != SUCCESS)
        {
            break;
        }
        
        /* if (LOG_STUDENT_IO)
        {
           //issue 2 #19 -> log_student_io(&bridge_signals, sto_active_low, motor_quant.target_rpm, motor_quant.actual_rpm, motor_quant.torque, motor_quant.temp, &hall_sensors, enable, sim_time, "cause", mode_precedent(current_mode), nouveau_mode(target_mode));
        }*/

        sim_time += RK_NUMBER_STEPS * RK_STEP_SIZE;        
        time_since_begin_change += RK_NUMBER_STEPS * RK_STEP_SIZE;
        time_ms = (int)floor(sim_time*1000.0); //division entiere pour avoir un int en ms
        printf("time_ms: %d\n", time_ms);

       
        if (current_mode==STO_mode)
        {
            calculated_rpm=0;
            rpm_50ms=0;
            motor_quant.target_rpm=0;
        }
        //issue 1 #26 #20
        if (CheckSTO(current_mode, &sto_timer))
        {
            current_mode=SwitchOn(&sto_active_low, RUNNING_mode, &enable);
            log_student_io(&bridge_signals, sto_active_low, motor_quant.target_rpm, motor_quant.actual_rpm, motor_quant.torque, motor_quant.temp, &hall_sensors, enable, sim_time, "STO mode for more than 2s", mode_precedent(current_mode), nouveau_mode(target_mode));
        }
        //issue 17 #11
        if (CheckDEGRADED(current_mode, &degraded_timer))
        {
            current_mode=SwitchOn(&sto_active_low, STO_mode, &enable);
            log_student_io(&bridge_signals, sto_active_low, motor_quant.target_rpm, motor_quant.actual_rpm, motor_quant.torque, motor_quant.temp, &hall_sensors, enable, sim_time, "DEGRADED mode for more than 2s", mode_precedent(current_mode), nouveau_mode(target_mode));
        }



        if (motor_target_previous_rpm!=motor_quant.target_rpm)
        {
            time_since_begin_change=0;
        }
 
        if (time_since_begin_change>=0.2)
        {
            if(!(motor_quant.actual_rpm>=0.7*motor_quant.target_rpm && motor_quant.actual_rpm<=1.3*motor_quant.target_rpm)){
                printf("actual_rpm =/= target_rpm after 200ms");
                current_mode=SwitchOn(&sto_active_low , RUNNING_mode, &enable);
                log_student_io(&bridge_signals, sto_active_low, motor_quant.target_rpm, motor_quant.actual_rpm, motor_quant.torque, motor_quant.temp, &hall_sensors, enable, sim_time, "actual_rpm =/= target_rpm", mode_precedent(current_mode), nouveau_mode(target_mode));
            }
        }
        

        //on check chaque 2000ms => 2 000 000 tours de simulation
        if (nbr_etape_simulation%2000000==0)
        {
            old_rpm=new_rpm;
            new_rpm=motor_quant.actual_rpm;
        }
        
     
 
       
         //issue 13 #7
        HALL1 = hall_sensors.h1; //relève la valeur du hall1 toutes les micro secondes
       
      
        //issue 10 #3
        if(ensure_safety_in_running_mode(enable, current_mode)) //check uniquement en running mode et met en mode sto ou degraded pour ensuite agir sur le moteur
        {   
            printf("RUNNING \n");

            ++counter_rpm_50;
            rpm_cumul =+ motor_quant.actual_rpm;
            if (Check50ms(time_ms))
            {
                //issue 11 & 4 #4 #40
                rpm_50ms = rpm_cumul/counter_rpm_50;
                counter_rpm_50=0;
                rpm_cumul=0;
                
                //issue 9 #47
                temp_50ms = motor_quant.temp;

                //issue 12 #5 #49
                target_50ms = motor_quant.target_rpm;
            }
            printf("rpm_50ms: %f\n", rpm_50ms);

            ++torque_10micro;
            torque_cumul += motor_quant.torque;
            if (torque_10micro == 10)
            {
                torque_average= torque_cumul/torque_10micro;
                torque_10micro=0; // Reset counter
            }

            //issue 5 #16 #30
            calculated_rpm = CalculatedRPM(hall_sensors.h1 ,&time_hall, calculated_rpm);
            
            //issue 3 #18
            /*if (measure_motortorque(motor_quant.torque, torque_average, &torque_timer))
            {
                target_mode=STO_mode;
                log_student_io(&bridge_signals, sto_active_low, motor_quant.target_rpm, motor_quant.actual_rpm, motor_quant.torque, motor_quant.temp, &hall_sensors, enable, sim_time, "torque deviation", mode_precedent(current_mode), nouveau_mode(target_mode));
                current_mode=SwitchOn(&sto_active_low, STO_mode, &enable);
            }

            //issue 6 #15
            if (Checkrpmdecrease(nbr_etape_simulation, new_rpm, old_rpm))
            {   
                target_mode=STO_mode;
                log_student_io(&bridge_signals, sto_active_low, motor_quant.target_rpm, motor_quant.actual_rpm, motor_quant.torque, motor_quant.temp, &hall_sensors, enable, sim_time, "rpm decreases too slow", mode_precedent(current_mode), nouveau_mode(target_mode));
                current_mode=SwitchOn(&sto_active_low, target_mode, &enable);

            }*/

            //issue 16 #10
            if (CheckTemp100(&temp2_timer, motor_quant.temp))
            {
                target_mode=DEGRADED_mode;
                log_student_io(&bridge_signals, sto_active_low, motor_quant.target_rpm, motor_quant.actual_rpm, motor_quant.torque, motor_quant.temp, &hall_sensors, enable, sim_time, "temp higher than 100 deg", mode_precedent(current_mode), nouveau_mode(target_mode));
                current_mode=SwitchOn(&sto_active_low, target_mode, &enable);
            }  
            //issue 8 #13
            if (CheckTemp145(&temp1_timer, motor_quant.temp))
            {
                target_mode=STO_mode;
                log_student_io(&bridge_signals, sto_active_low, motor_quant.target_rpm, motor_quant.actual_rpm, motor_quant.torque, motor_quant.temp, &hall_sensors, enable, sim_time, "temp higher than 145 deg", mode_precedent(current_mode), nouveau_mode(target_mode));
                current_mode=SwitchOn(&sto_active_low, target_mode, &enable);
            }
            //issue 4 #17
            /*if(calculate_rpm_deviation(calculated_rpm, motor_quant.target_rpm))
            {
                target_mode=STO_mode;
                log_student_io(&bridge_signals, sto_active_low, motor_quant.target_rpm, motor_quant.actual_rpm, motor_quant.torque, motor_quant.temp, &hall_sensors, enable, sim_time, "rpm deviation > 20 percent", mode_precedent(current_mode), nouveau_mode(target_mode));
                current_mode=SwitchOn(&sto_active_low, target_mode, &enable);
            }*/
        }
            
    
        //fct quand on est en degraded mode, l'active et le gère
        if (current_mode==DEGRADED_mode)
        { 
            //issue 7 #14
            handle_degraded_mode(&motor_quant.target_rpm);
            //issue 18 #12
            if (CheckTemp90(&temp3_timer, motor_quant.temp))
            {
                target_mode=RUNNING_mode;
                log_student_io(&bridge_signals, sto_active_low, motor_quant.target_rpm, motor_quant.actual_rpm, motor_quant.torque, motor_quant.temp, &hall_sensors, enable, sim_time, "temp lower than 90 deg", mode_precedent(current_mode), nouveau_mode(target_mode));
                current_mode=SwitchOn(&sto_active_low, target_mode, &enable);
            }
        }

       //utilité ?
        motor_target_previous_rpm=motor_quant.target_rpm;

    /*Updates student*/

        current_mode = target_mode;
        controller_io->sto_active_low = sto_active_low;
        old_torque=motor_quant.torque;
        motor_target_previous_rpm=motor_quant.target_rpm;

    /* Update controller_io */
        

        g_mutex_lock(controller_io->mutex);
        controller_io->sim_time = sim_time;
        controller_io->motor_quant.actual_rpm = motor_quant.actual_rpm;
        motor_quant.temp = controller_io->motor_quant.temp;
        motor_quant.target_rpm = controller_io->motor_quant.target_rpm;
        enable = controller_io->is_enabled;
        g_mutex_unlock(controller_io->mutex);

        pthread_testcancel();
        g_idle_add(update_values_gui, win);
    }
    pthread_cleanup_pop(TRUE); /* Executes cleanup function */

    return NULL;
}

//************************def NEW function********************


#define MAX_TARGET_RPM 4000
#define DEGRADED_MODE_DURATION 5000000 // 5 seconds in microseconds

char *mode_precedent(int current_mode)
{
    switch (current_mode)
    {
    case 0:
        return "STO_mode";
    case 1:
        return "DEGRADED_mode";
    case 2:
        return "RUNNING_mode";
        
    default:
        return "mauvais target mode";
    }
    return "erreur affiche target mode";
}

char *nouveau_mode(int target_mode)
{
    switch (target_mode)
    {
    case 0:
        return "STO_mode";
    case 1:
        return "DEGRADED_mode";
    case 2:
        return "RUNNING_mode";
        
    default:
        return "mauvais target mode";
    }
    return "erreur affiche target mode";
}

//  Function to ensure safety in RUNNING_Mode
bool ensure_safety_in_running_mode(bool is_running_mode, int current_mode)
{
    if (is_running_mode && current_mode==2)
    {
        return true;
    }
    return false;
}

// Function to calculate RPM deviation and activate STO mode
bool calculate_rpm_deviation(double calculated_rpm, double actual_rpm)
{
    double deviation = fabs(calculated_rpm - actual_rpm);
    printf("deviation: %f\n", deviation);
    if (deviation/actual_rpm > 0.2)
    {   
        printf("RPM deviation exceeds threshold. Activating STO_Mode.\n");
        return true;
    }
    return false;
}

// Function to handle DEGRADED_Mode
bool CheckDEGRADED(int current_mode, int *degraded_timer)
{
    if (current_mode==0) //check degraded mode
    {
        ++*degraded_timer;
        if (*degraded_timer==2000000) // == 2 000 ms
        {
             
            *degraded_timer=0;
            return true; 
        }
    } else *degraded_timer = 0;
    return false;
}
void handle_degraded_mode(double *target_rpm)
{
    if (*target_rpm > MAX_TARGET_RPM)
    {
        *target_rpm = MAX_TARGET_RPM;
        printf("Target RPM limited to 4000 in DEGRADED_Mode.\n");
    }
    return;
}

/*void pid_init(PIDController *pid, double kp, double ki, double kd) {
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->previous_error = 0.0;
    pid->integral = 0.0;
}

double pid_compute(PIDController *pid, double setpoint, double actual_value, double dt) 
{
    double error = setpoint - actual_value;
    pid->integral += error * dt;
    double derivative = (error - pid->previous_error) / dt;
    double output = pid->kp * error + pid->ki * pid->integral + pid->kd * derivative;
    pid->previous_error = error;
    return output;
}*/

double CalculatedRPM(bool hall_sens,int *time_hall, double calculated_rpm)
{
    if (hall_sens)
    {
        ++*time_hall;
    } else if(*time_hall != 0)
    {
        calculated_rpm = 60/(4*(double)(*time_hall))*1000000;
        *time_hall = 0;
    }
    printf("calculated rpm: %f\n", calculated_rpm);
    return calculated_rpm;
}

bool Check50ms(int time_ms)
{
    if (time_ms%50==0)
    {
        return true;
    }else return false;
}

int SwitchOn(bool *sto_active_low, int target_mode, bool *enable)
{
    switch (target_mode)
    {
    case 0:
        *sto_active_low=false; //met le moteur en sto
        *enable=false;
        return 0;

    case 1:
        *sto_active_low=true; //met le moteur en degraded
        *enable=true;
        return 1;

    case 2:
        *sto_active_low=true; //running mode
        *enable=true;
        return 2;

    default:
        printf("wrong mode, STO_mode activated");
        return 0;
    }
    printf("SwitchOn error, STO_mode activated");
    return 0;
}

bool CheckSTO(int current_mode, int *sto_timer)
{ 
    if (current_mode==0) //check sto mode
    {
        ++*sto_timer;
        if (*sto_timer==2000000) // == 2 000 ms
        {
            *sto_timer=0;
            return true; 
        }
    } else *sto_timer = 0;
    return false;
}

bool CheckTemp145( int *temp1_timer, double temp)
{ 
    if (temp >=145)  //check 145 deg
    {
        ++*temp1_timer;
        if (*temp1_timer==100000) // == 100 ms
        {
            *temp1_timer=0;
            return true;
        }
    } else *temp1_timer = 0;
    return false;
}
bool CheckTemp100(int *temp2_timer, double temp)
{
    if (temp >=100) //check 100 deg
    {
        ++*temp2_timer;
        if (*temp2_timer==100000) // == 100 ms
        {
            *temp2_timer=0;
            return true;
        }
    } else *temp2_timer = 0;
    return false;
}
bool CheckTemp90(int *temp3_timer, double temp)
{
    if (temp<=90) //check 90 deg
    {
        ++*temp3_timer;
        if (*temp3_timer==200000) // == 200 ms
        {
            *temp3_timer=0;
            return true;
        }
    } else *temp3_timer = 0;
    return false;    
}

bool Checkrpmdecrease(int t_timer,double new_rpm, double old_rpm)
{
    //on check chaque 2000ms => 2 000 000 tours de simulation
    if(t_timer%2000000==0 && new_rpm<0.5*old_rpm){
        old_rpm = new_rpm;
        return true;
    }
    return false;
}


bool measure_motortorque(double new_torque, double torque_average, int *torque_timer)
{
    if (fabs((new_torque-torque_average)/torque_average) > 0.2) //20% au lieu de 5%
    {
       ++*torque_timer;
       if(*torque_timer==10) // 10 micro, trop peu ? --> 10ms ?
       {
            *torque_timer=0;
            printf("torque probleme 5percent  activating STO_Mode.\n");
            return true;
       }
    }else *torque_timer=0;
    return false;
}

//***********************************************def function origin***********

int update_values_gui(void *arg)
{
    double sim_time;
    double actual_rpm;
    BldcControllerSimulatorWindow *win;

    win = arg;

    g_mutex_lock(win->controller_io.mutex);
    sim_time = win->controller_io.sim_time;
    actual_rpm = win->controller_io.motor_quant.actual_rpm;
    g_mutex_unlock(win->controller_io.mutex);

    gtk_level_bar_set_value(GTK_LEVEL_BAR(win->sim_time_level_bar), sim_time);
    gtk_level_bar_set_value(GTK_LEVEL_BAR(win->actual_level_bar), actual_rpm);
    set_actual_rpm_label(win, actual_rpm);

    return false; /* For use with glib_idle_add (remove after execution) */
}

int set_initial_values_controller_io(BldcControllerSimulatorWindow *win)
{
    int status = SUCCESS;
    double sim_duration = g_ascii_strtod(gtk_editable_get_text(GTK_EDITABLE(win->sim_duration_entry)), NULL);

    if (sim_duration == 0.0)
    {
        sim_duration = g_ascii_strtod(gtk_entry_get_placeholder_text(GTK_ENTRY(win->sim_duration_entry)), NULL);
    }

    gtk_level_bar_set_max_value(GTK_LEVEL_BAR(win->sim_time_level_bar), sim_duration);

    g_mutex_lock(win->controller_io.mutex);
    win->controller_io.motor_quant.actual_rpm = 0.0;
    win->controller_io.motor_quant.torque = 0.0;
    win->controller_io.motor_quant.temp = 25.0;
    win->controller_io.sto_active_low = TRUE;
    win->controller_io.sim_duration = sim_duration;
    win->controller_io.sim_time = 0.0;
    win->controller_io.sto_active_low = TRUE;
    g_mutex_unlock(win->controller_io.mutex);

    return status;
}

void set_actual_rpm_label(BldcControllerSimulatorWindow *win, double raw_val)
{
  double rounded_value;
  gchar *val_str;

  rounded_value = round(raw_val / 10.0) * 10.0;

  val_str = g_strdup_printf("%.0f", rounded_value);

  gtk_label_set_text(GTK_LABEL(win->actual_value_label), val_str);
}

void sim_cleanup()
{
    log_close();
    /* Calling g_mutex_unlock on unlocked g_mutex is undefined behaviour! */
}


        
