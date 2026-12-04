cmake_minimum_required(VERSION 3.25)
project(smrs_labs LANGUAGES C ASM)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Labs are added as they are published; missing folders are skipped.
#   Arm labs:    bare-metal firmware for QEMU      -> cmake --preset target
#   RISC-V labs: bare-metal firmware for QEMU      -> cmake --preset target-riscv
#   host labs:   unit tests and quality gates      -> cmake --preset host-debug
set(SMRS_ARM_LABS lab01-arm-cortex-m lab03-dev-environment lab06-misra-rtos)
set(SMRS_RISCV_LABS lab02-riscv lab07-safety-analysis)
set(SMRS_HOST_LABS lab03-dev-environment lab04-requirements-architecture lab05-tdd lab06-misra-rtos lab07-safety-analysis lab08-ai-infrastructure)

if(CMAKE_CROSSCOMPILING)
  if(CMAKE_SYSTEM_PROCESSOR MATCHES "^riscv")
    set(SMRS_TARGET_LABS ${SMRS_RISCV_LABS})
  else()
    set(SMRS_TARGET_LABS ${SMRS_ARM_LABS})
  endif()
  foreach(lab IN LISTS SMRS_TARGET_LABS)
    if(EXISTS ${CMAKE_SOURCE_DIR}/${lab}/CMakeLists.txt)
      add_subdirectory(${lab})
    endif()
  endforeach()
  return()
endif()

enable_testing()
if(EXISTS ${CMAKE_SOURCE_DIR}/cmake/Quality.cmake)
  include(cmake/Quality.cmake)
endif()

set(SMRS_MISRA_PATHS "")
foreach(lab IN LISTS SMRS_HOST_LABS)
  if(EXISTS ${CMAKE_SOURCE_DIR}/${lab}/CMakeLists.txt)
    add_subdirectory(${lab})
  endif()
endforeach()

if(COMMAND smrs_quality_targets)
  smrs_quality_targets()
endif()
