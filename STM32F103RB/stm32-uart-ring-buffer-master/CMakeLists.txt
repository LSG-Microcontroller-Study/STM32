cmake_minimum_required(VERSION 3.22)
project(UART_RING_BUFFER_STM32F103RB LANGUAGES C CXX ASM)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(UART_RING_BUFFER_DIR "C:/Repo/LSG-Microcontroller-Libraries/STM32/UART Ring Buffer"
    CACHE PATH "Percorso della libreria UART Ring Buffer")

set(hal_dir "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/STM32F1xx_HAL_Driver")
set(cmsis_dir "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/CMSIS")
set(linker_script "${CMAKE_CURRENT_SOURCE_DIR}/STM32F103RBTX_FLASH.ld")
set(arch_flags -mcpu=cortex-m3 -mthumb)

file(GLOB hal_sources CONFIGURE_DEPENDS "${hal_dir}/Src/stm32f1xx_hal*.c")

add_executable(${PROJECT_NAME}
    Core/Src/main.c
    Core/Src/App.cpp
    Core/Src/PersonCpp.cpp
    "${UART_RING_BUFFER_DIR}/Src/UartRingbuffer.c"
    Core/Src/stm32f1xx_hal_msp.c
    Core/Src/stm32f1xx_it.c
    Core/Src/syscalls.c
    Core/Src/sysmem.c
    Core/Src/system_stm32f1xx.c
    Core/Startup/startup_stm32f103rbtx.s
    ${hal_sources}
)

set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".elf" LINK_DEPENDS "${linker_script}")
target_include_directories(${PROJECT_NAME} PRIVATE
    "${UART_RING_BUFFER_DIR}/Inc"
    Core/Inc
    "${hal_dir}/Inc"
    "${hal_dir}/Inc/Legacy"
    "${cmsis_dir}/Device/ST/STM32F1xx/Include"
    "${cmsis_dir}/Include"
)
target_compile_definitions(${PROJECT_NAME} PRIVATE STM32F103xB USE_HAL_DRIVER)
target_compile_options(${PROJECT_NAME} PRIVATE ${arch_flags} -ffunction-sections -fdata-sections)
target_link_options(${PROJECT_NAME} PRIVATE ${arch_flags} "-T${linker_script}" --specs=nano.specs
    -Wl,--gc-sections,--print-memory-usage "-Wl,-Map=${PROJECT_NAME}.map" -Wl,-z,noexecstack)
