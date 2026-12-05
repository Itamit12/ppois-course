cmake_minimum_required(VERSION 3.15)
project(lab2 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# === Покрытие ===
# GCC/Clang: инструментирование на этапе компиляции (флаг ENABLE_COVERAGE).
# MSVC: инструментирование не нужно — отчёт снимает OpenCppCoverage с PDB.
option(ENABLE_COVERAGE "Enable coverage flags (GCC/Clang)" OFF)
set(COVERAGE_THRESHOLD 0 CACHE STRING "Minimum line coverage (%), 0 = no check")

if (ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-O0 -g --coverage -fprofile-arcs -ftest-coverage)
    add_link_options(--coverage)
endif()

# === Domain model library ===
set(LAB2_COMMON_SOURCES
    src/Common/Date.cpp
    src/Common/Address.cpp
    src/Common/ContactInfo.cpp
    src/Common/Passport.cpp
    src/Common/Visa.cpp
    src/Common/Money.cpp
    src/Common/Person.cpp
)

set(LAB2_PEOPLE_SOURCES
    src/People/Employee.cpp
    src/People/Pilot.cpp
    src/People/FlightAttendant.cpp
    src/People/Mechanic.cpp
    src/People/Dispatcher.cpp
    src/People/Passenger.cpp
    src/People/Crew.cpp
    src/People/CrewAssignment.cpp
)

set(LAB2_FLEET_SOURCES
    src/Fleet/AircraftType.cpp
    src/Fleet/FuelTank.cpp
    src/Fleet/Engine.cpp
    src/Fleet/Aircraft.cpp
    src/Fleet/Airliner.cpp
    src/Fleet/CargoPlane.cpp
    src/Fleet/PrivateJet.cpp
    src/Fleet/Hangar.cpp
)

set(LAB2_OPERATIONS_SOURCES
    src/Operations/Airport.cpp
    src/Operations/FlightRoute.cpp
    src/Operations/Flight.cpp
    src/Operations/FlightSchedule.cpp
    src/Operations/FlightPlan.cpp
    src/Operations/Runway.cpp
    src/Operations/Gate.cpp
    src/Operations/Terminal.cpp
    src/Operations/WeatherReport.cpp
    src/Operations/NavigationSystem.cpp
)

set(LAB2_COMMERCE_SOURCES
    src/Commerce/Seat.cpp
    src/Commerce/Ticket.cpp
    src/Commerce/Booking.cpp
    src/Commerce/BoardingPass.cpp
    src/Commerce/Fare.cpp
    src/Commerce/Payment.cpp
    src/Commerce/Invoice.cpp
    src/Commerce/RefundPolicy.cpp
    src/Commerce/PricingEngine.cpp
    src/Commerce/LoyaltyProgram.cpp
    src/Commerce/LoyaltyAccount.cpp
)

set(LAB2_SERVICES_SOURCES
    src/Services/Baggage.cpp
    src/Services/Cargo.cpp
    src/Services/Meal.cpp
    src/Services/CateringOrder.cpp
    src/Services/CheckInDesk.cpp
    src/Services/CustomerFeedback.cpp
)

set(LAB2_MANAGEMENT_SOURCES
    src/Management/Department.cpp
    src/Management/Hub.cpp
    src/Management/MaintenanceRecord.cpp
    src/Management/MaintenanceSchedule.cpp
    src/Management/FlightLog.cpp
    src/Management/IncidentReport.cpp
    src/Management/EmergencyProcedure.cpp
    src/Management/RevenueReport.cpp
    src/Management/CrewRoster.cpp
    src/Management/AirlineCompany.cpp
)

add_library(lab2_lib
    ${LAB2_COMMON_SOURCES}
    ${LAB2_PEOPLE_SOURCES}
    ${LAB2_FLEET_SOURCES}
    ${LAB2_OPERATIONS_SOURCES}
    ${LAB2_COMMERCE_SOURCES}
    ${LAB2_SERVICES_SOURCES}
    ${LAB2_MANAGEMENT_SOURCES}
)
target_include_directories(lab2_lib PUBLIC include)

# === Demo CLI ===
add_executable(lab2_cli src/demo.cpp)
target_link_libraries(lab2_cli PRIVATE lab2_lib)

# === Tests ===
option(LAB2_BUILD_TESTS "Build lab2 unit tests" ON)

if (LAB2_BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_executable(lab2_tests
        tests/test_airline.cpp
        tests/test_common.cpp
        tests/test_people.cpp
        tests/test_fleet.cpp
        tests/test_operations.cpp
        tests/test_commerce.cpp
        tests/test_services.cpp
        tests/test_management.cpp
    )
    target_link_libraries(lab2_tests PRIVATE lab2_lib gtest gtest_main)

    include(GoogleTest)
    gtest_discover_tests(lab2_tests)
endif ()

# === Цель coverage: прогон тестов + таблица покрытия в консоли ===
if (MSVC)
    find_program(OPENCPPCOVERAGE_EXECUTABLE
        NAMES OpenCppCoverage
        HINTS "$ENV{ProgramFiles}/OpenCppCoverage" "C:/Program Files/OpenCppCoverage"
    )

    if (OPENCPPCOVERAGE_EXECUTABLE AND LAB2_BUILD_TESTS)
        set(COVERAGE_XML  "${CMAKE_BINARY_DIR}/coverage.xml")
        set(COVERAGE_HTML "${CMAKE_BINARY_DIR}/coverage_html")

        # OpenCppCoverage принимает только пути с обратными слэшами.
        file(TO_NATIVE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/src" COVERAGE_SOURCES_NATIVE)
        file(TO_NATIVE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/include" COVERAGE_INCLUDE_NATIVE)
        file(TO_NATIVE_PATH "${COVERAGE_XML}"  COVERAGE_XML_NATIVE)
        file(TO_NATIVE_PATH "${COVERAGE_HTML}" COVERAGE_HTML_NATIVE)

        add_custom_target(coverage
            COMMAND ${OPENCPPCOVERAGE_EXECUTABLE}
                --quiet
                --sources ${COVERAGE_SOURCES_NATIVE}
                --sources ${COVERAGE_INCLUDE_NATIVE}
                --export_type=cobertura:${COVERAGE_XML_NATIVE}
                --export_type=html:${COVERAGE_HTML_NATIVE}
                -- $<TARGET_FILE:lab2_tests>
            COMMAND ${CMAKE_COMMAND}
                -DCOBERTURA_XML=${COVERAGE_XML}
                -DCOVERAGE_HTML=${COVERAGE_HTML}
                -DCOVERAGE_THRESHOLD=${COVERAGE_THRESHOLD}
                -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/PrintCoverage.cmake
            DEPENDS lab2_tests
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
            COMMENT "Running lab2 tests under OpenCppCoverage"
            VERBATIM
        )
    else ()
        message(STATUS "OpenCppCoverage not found: 'coverage' target disabled")
    endif ()

elseif (ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    find_program(LCOV_EXECUTABLE lcov)
    find_program(GENHTML_EXECUTABLE genhtml)

    if (LCOV_EXECUTABLE)
        set(_coverage_html_cmd "")
        if (GENHTML_EXECUTABLE)
            set(_coverage_html_cmd
                COMMAND ${GENHTML_EXECUTABLE} coverage.info
                    --output-directory ${CMAKE_BINARY_DIR}/coverage_html
                    --title "lab2 coverage")
        endif ()

        add_custom_target(coverage
            COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
            COMMAND ${LCOV_EXECUTABLE} --capture
                --directory ${CMAKE_BINARY_DIR}
                --output-file coverage.info
                --ignore-errors mismatch,empty,gcov,source
            COMMAND ${LCOV_EXECUTABLE} --remove coverage.info
                '/usr/*' '*/tests/*' '*/_deps/*' '*/src/demo.cpp'
                --output-file coverage.info
                --ignore-errors unused,source
            COMMAND ${LCOV_EXECUTABLE} --list coverage.info
                --fail-under-lines ${COVERAGE_THRESHOLD}
            ${_coverage_html_cmd}
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
            COMMENT "Running lab2 tests and collecting coverage with lcov"
            VERBATIM
        )
    else ()
        message(STATUS "lcov not found: 'coverage' target disabled")
    endif ()
endif ()
