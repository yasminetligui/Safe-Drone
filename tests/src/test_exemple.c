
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

TEST(test_calculated_rpm, bonne_valeur_moyenne)
{
    
}