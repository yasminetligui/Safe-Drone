/**--------------------------------------------------------------------------
 * @file     test_integration_simulationStructs.cpp
 * @author   Urban Willi
 * @date     Mai, 2024
 * @brief    Example Integration test for simulation part of application.
 * 
 * @note     Example Integration test checking if struct values have changed with iteration of run simulation test / 1 microcontroller step.
 *
 *
 * ---------------------------------------------------------------------------
 * Robust and Safe Systems Center Fribourg
 * HES-SO - Haute école d’ingénierie et d’architecture Fribourg HEIA Fribourg
 * Passage du Cardinal 13B / Halle Bleue
 * CH-1700 Fribourg
 * Switzerland
 * ---------------------------------------------------------------------------*/

#include <gtest/gtest.h>
#include "FixtureExample.hpp"

extern "C"
{
    #include "bldc_controller_simulator/error.h"
    #include "bldc_controller_simulator/simulation.h"
    #include "bldc_controller_simulator/pid.h"
    #include "bldc_controller_simulator/log.h"
    #include "bldc_controller_simulator/custom_typedefs.h"
}

// Example Integration test checking if struct values have changed with iteration of run simulation test / 1 microcontroller step.


/**
 * @brief Test without test fixture
 * 
 * This is a test case without a test fixture. First parameter is the test suite name, second parameter is the test name.
*/
TEST(IntegrationExample, TestStructChanges)
{
    controllerIo *controller_io;
    motorQuantities motor_quant;
    pwmMosfets bridge_signals;
    hallSensors hall_sensors;
    bool sto_active_low = true;
    bool enable;
    double sim_time = 0;
    double sim_duration;
    int scenario;
    int status;

    status = run_simulation_step(&bridge_signals, sto_active_low, scenario, 0, &motor_quant, &hall_sensors);
    if (status != SUCCESS)
    {
        sim_time = sim_duration;
    }

    EXPECT_EQ(hall_sensors.h1, false);
    // ...
}

/**
 * @brief Test with test fixture
 * 
 * @note Macro name is TEST_F with an F for fixture.
 * 
 * This is a test case with a test fixture. First parameter is the test *fixture name*, second parameter is the test name.
*/
TEST_F(FixtureExample, TestStructChanges) // Tests in different test suites (or using different fixtures) can have the same name.
{
    status = run_simulation_step(&bridge_signals, sto_active_low, scenario, 0, &motor_quant, &hall_sensors);
    if (status != SUCCESS)
    {
        sim_time = sim_duration;
    }

    EXPECT_EQ(hall_sensors.h1, false);
    // ...
}