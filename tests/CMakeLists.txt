find_package(GTest REQUIRED)

set(CMAKE_CXX_STANDARD 14) # C++14 is minimum
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "--coverage")
set(CMAKE_CXX_OUTPUT_EXTENSION_REPLACE ON)
set(CMAKE_C_FLAGS "--coverage")
set(CMAKE_C_OUTPUT_EXTENSION_REPLACE ON)

# we need to turn off optimization for non-skewed coverage reports
set(CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} -O0")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O0")

if (WIN32)
    # For Windows: Prevent overriding the parent project's compiler/linker settings
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
endif ()

add_executable(test_gtest   src/test_main.cpp
                            src/test_integration_simulationStructs.cpp
                            ${PROJECT_SOURCE_DIR}/src/rungeKutta.c
                            ${PROJECT_SOURCE_DIR}/src/simulation.c
                            ${PROJECT_SOURCE_DIR}/src/pid.c
                            ${PROJECT_SOURCE_DIR}/src/log.c
                            ${PROJECT_SOURCE_DIR}/src/fault_injector.c
                            ${PROJECT_SOURCE_DIR}/src/motor.c
                            ${PROJECT_SOURCE_DIR}/src/hall_sensors.c
                            ${PROJECT_SOURCE_DIR}/src/inverter.c
                            ${PROJECT_SOURCE_DIR}/src/utils.c
                            )

target_include_directories(test_gtest   PUBLIC  ${PROJECT_SOURCE_DIR}/tests/include
                                                ${PROJECT_SOURCE_DIR}/include)

#set_target_properties(test_gtest PROPERTIES LINKER_LANGUAGE CXX)

target_link_libraries(test_gtest    GTest::gtest_main
                                    PkgConfig::GTK4)

set_target_properties(test_gtest PROPERTIES COMPILE_FLAGS "--coverage")
set_target_properties(test_gtest PROPERTIES LINK_FLAGS "--coverage")

target_compile_options(test_gtest PRIVATE -fprofile-arcs -ftest-coverage) # gcov compile flags
target_link_libraries(test_gtest    -lgcov -coverage) # gcov link flags

include(GoogleTest)
# gtest_discover_tests(test_gtest)
# TODO: Update unit tests
# find_package(CUnit REQUIRED)

# set(copy_not_mocked_headers "${PROJECT_SOURCE_DIR}/build/tests/copy_not_mocked_headers")

# add_executable(test_c_unit      ../src/inverter.c
#                                 ../src/rungeKutta.c
#                                 ../src/utils.c
#                                 motor.c
#                                 test_c_unit.c)

# # Only copy to copy_not_mocked_headers the originals which are not replaced by a mock version
# add_custom_target(mocked_include_dir COMMAND ${CMAKE_COMMAND} -E make_directory "${copy_not_mocked_headers}/bldc_controller_simulator"
#                                      COMMAND ${CMAKE_COMMAND} -E copy "${PROJECT_SOURCE_DIR}/include/bldc_controller_simulator/error.h" "${copy_not_mocked_headers}/bldc_controller_simulator/error.h"
#                                      COMMAND ${CMAKE_COMMAND} -E copy "${PROJECT_SOURCE_DIR}/include/bldc_controller_simulator/inverter.h" "${copy_not_mocked_headers}/bldc_controller_simulator/inverter.h"
#                                      COMMAND ${CMAKE_COMMAND} -E copy "${PROJECT_SOURCE_DIR}/include/bldc_controller_simulator/rungeKutta.h" "${copy_not_mocked_headers}/bldc_controller_simulator/rungeKutta.h"
#                                      COMMAND ${CMAKE_COMMAND} -E copy "${PROJECT_SOURCE_DIR}/include/bldc_controller_simulator/hall_sensors.h" "${copy_not_mocked_headers}/bldc_controller_simulator/hall_sensors.h"
#                                      COMMAND ${CMAKE_COMMAND} -E copy "${PROJECT_SOURCE_DIR}/include/bldc_controller_simulator/utils.h" "${copy_not_mocked_headers}/bldc_controller_simulator/utils.h"
#                                      COMMAND ${CMAKE_COMMAND} -E copy "${PROJECT_SOURCE_DIR}/include/bldc_controller_simulator/log.h" "${copy_not_mocked_headers}/bldc_controller_simulator/log.h"
#                                      COMMAND ${CMAKE_COMMAND} -E copy "${PROJECT_SOURCE_DIR}/include/bldc_controller_simulator/pid.h" "${copy_not_mocked_headers}/bldc_controller_simulator/pid.h")

# target_include_directories(test_c_unit PUBLIC ${copy_not_mocked_headers}
#                                               mocked_include/
#                                               ${CUNIT_INCLUDE_DIRS})

# target_link_libraries(test_c_unit cunit
#                                   m)

# target_compile_options(test_c_unit PRIVATE -Wall -Wextra)

# add_dependencies(test_c_unit mocked_include_dir)

# target_link_options(test_c_unit PRIVATE -lcunit)
