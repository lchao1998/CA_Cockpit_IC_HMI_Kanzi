cmake_minimum_required(VERSION 3.5.1)
project(ClusterHMI)

if(MSVC)
    option(BUILD_SHARED_LIBS "Selects whether to build and link to shared or static libraries" ON)
endif()

if(NOT KANZI_ENGINE_BUILD)
    find_package(Kanzi REQUIRED CONFIG CMAKE_FIND_ROOT_PATH_BOTH
        HINTS "$ENV{KANZI_HOME}/Engine/lib/cmake")
endif()

include(kanzi-common)

add_executable(ClusterHMI src/clusterhmi.cpp)

if(ANDROID)
    target_link_libraries(ClusterHMI -Wl,--whole-archive Kanzi::kzappfw -Wl,--no-whole-archive)
else()
    target_link_libraries(ClusterHMI Kanzi::kzappfw)
endif()

target_link_libraries(ClusterHMI Kanzi::kzui Kanzi::kzcoreui)

# KANZI_LINK_FREETYPE and KANZI_LINK_ITYPE options determine which font backends are explicitly linked to your application. 
# By default including Kanzi config sets the following:
#  - KANZI_LINK_FREETYPE=ON in static build.
#  - Both OFF in dynamic build.
#
# In case you are working with dynamic libraries, Kanzi engine can load available font engine backend at runtime.
# Use FontEngine application configuration to choose which font engine backend Kanzi loads: 
# FontEngine=freetype|itype|none
target_link_font_engine_backends(ClusterHMI)

# CodeBehind libs
set(AdasCodeBehind_lib_dir "${CMAKE_CURRENT_SOURCE_DIR}/../Adas/CodeBehind")
if(EXISTS "${AdasCodeBehind_lib_dir}")
    add_subdirectory("${AdasCodeBehind_lib_dir}" "${AdasCodeBehind_lib_dir}/lib")
    include_directories(${AdasCodeBehind_lib_dir}/include)
    target_link_libraries(ClusterHMI Adas_CodeBehind)
endif()
set(TripComputerCodeBehind_lib_dir "${CMAKE_CURRENT_SOURCE_DIR}/../TripComputer/CodeBehind")
if(EXISTS "${TripComputerCodeBehind_lib_dir}")
    add_subdirectory("${TripComputerCodeBehind_lib_dir}" "${TripComputerCodeBehind_lib_dir}/lib")
    include_directories(${TripComputerCodeBehind_lib_dir}/include)
    target_link_libraries(ClusterHMI TripComputer_CodeBehind)
endif()
set(WarningCodeBehind_lib_dir "${CMAKE_CURRENT_SOURCE_DIR}/../Warning/CodeBehind")
if(EXISTS "${WarningCodeBehind_lib_dir}")
    add_subdirectory("${WarningCodeBehind_lib_dir}" "${WarningCodeBehind_lib_dir}/lib")
    include_directories(${WarningCodeBehind_lib_dir}/include)
    target_link_libraries(ClusterHMI Warning_CodeBehind)
endif()
set(GaugeCodeBehind_lib_dir "${CMAKE_CURRENT_SOURCE_DIR}/../Gauge/CodeBehind")
if(EXISTS "${GaugeCodeBehind_lib_dir}")
    add_subdirectory("${GaugeCodeBehind_lib_dir}" "${GaugeCodeBehind_lib_dir}/lib")
    include_directories(${GaugeCodeBehind_lib_dir}/include)
    target_link_libraries(ClusterHMI Gauge_CodeBehind)
endif()
set(TelltaleCodeBehind_lib_dir "${CMAKE_CURRENT_SOURCE_DIR}/../Telltale/CodeBehind")
if(EXISTS "${TelltaleCodeBehind_lib_dir}")
    add_subdirectory("${TelltaleCodeBehind_lib_dir}" "${TelltaleCodeBehind_lib_dir}/lib")
    include_directories(${TelltaleCodeBehind_lib_dir}/include)
    target_link_libraries(ClusterHMI Telltale_CodeBehind)
endif()
set(GaugeCodeBehind_lib_dir "${CMAKE_CURRENT_SOURCE_DIR}/../Gauge/CodeBehind")
if(EXISTS "${GaugeCodeBehind_lib_dir}")
    add_subdirectory("${GaugeCodeBehind_lib_dir}" "${GaugeCodeBehind_lib_dir}/lib")
    include_directories(${GaugeCodeBehind_lib_dir}/include)
    target_link_libraries(ClusterHMI Gauge_CodeBehind)
endif()
set(BaseInfoCodeBehind_lib_dir "${CMAKE_CURRENT_SOURCE_DIR}/../BaseInfo/CodeBehind")
if(EXISTS "${BaseInfoCodeBehind_lib_dir}")
    add_subdirectory("${BaseInfoCodeBehind_lib_dir}" "${BaseInfoCodeBehind_lib_dir}/lib")
    include_directories(${BaseInfoCodeBehind_lib_dir}/include)
    target_link_libraries(ClusterHMI BaseInfo_CodeBehind)
endif()
set(CodeBehind_lib_dir "${CMAKE_CURRENT_SOURCE_DIR}/../Tool_project/CodeBehind")
if(EXISTS "${CodeBehind_lib_dir}")
    add_subdirectory("${CodeBehind_lib_dir}" "${CMAKE_CURRENT_SOURCE_DIR}/lib")
    include_directories(${CodeBehind_lib_dir}/include)
    target_link_libraries(ClusterHMI ClusterHMI_CodeBehind)
endif()

set_target_properties(ClusterHMI PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}/bin")
set_target_properties(ClusterHMI PROPERTIES VS_DEBUGGER_ENVIRONMENT "${KANZI_VS_DEBUGGER_ENVIRONMENT}")

install_kanzi_libs_to_output_directory()
install_kzbs_to_output_directory(${CMAKE_SOURCE_DIR}/bin)
install_target_to_output_directory(ClusterHMI)
