# Lab 1 - bare-metal Cortex-M3 firmware for QEMU mps2-an385 (target build only).
add_executable(lab01.elf
  src/startup.c src/main.c src/tasks.c src/faults.c src/semihost.c)
target_compile_options(lab01.elf PRIVATE -Wall -Wextra -O1 -g3)
target_link_options(lab01.elf PRIVATE
  -T${CMAKE_CURRENT_SOURCE_DIR}/src/linker.ld
  -Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/lab01.map -Wl,--print-memory-usage)

set(QEMU_CMD qemu-system-arm -M mps2-an385 -nographic -monitor none
    -semihosting-config enable=on,target=native -kernel $<TARGET_FILE:lab01.elf>)

# run until the firmware exits via semihosting (Ctrl-A X aborts QEMU)
add_custom_target(lab01-run COMMAND ${QEMU_CMD} DEPENDS lab01.elf USES_TERMINAL VERBATIM)
# start halted and wait for GDB on port 1234:  gdb-multiarch -x lab01-arm-cortex-m/gdbinit
add_custom_target(lab01-debug COMMAND ${QEMU_CMD} -s -S DEPENDS lab01.elf USES_TERMINAL VERBATIM)
# disassembly and symbol listings for the report
add_custom_target(lab01-inspect
  COMMAND arm-none-eabi-objdump -d -j .isr_vector -j .text $<TARGET_FILE:lab01.elf> > lab01.lst
  COMMAND arm-none-eabi-nm -n $<TARGET_FILE:lab01.elf> > lab01.sym
  COMMAND arm-none-eabi-size -A $<TARGET_FILE:lab01.elf>
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR} DEPENDS lab01.elf VERBATIM)
