# The pico-quake2 firmware image: libq2.a (cmake/q2_engine.cmake) plus the RP2350
# platform layer in this directory. cmake/psram_linker.cmake generates the linker
# script that places the engine's data in PSRAM.

include(${CMAKE_SOURCE_DIR}/cmake/psram_linker.cmake)

add_executable(quake2
    q2_audio.c
    q2_boot.c
    q2_console.c
    q2_display.c
    q2_fatal.c
    q2_fatfs_io.c
    q2_flash.c
    q2_input.c
    q2_nespad.cpp
    q2_psram.c
    q2_settings.c
    q2_sys.c
    q2_usb.cpp
    q2_usb_frame.c
    q2_wiipad.cpp
    pico_bootcfg.c
    # the engine heap (not force-included with the heap redirect, see q2_force.h)
    ${CMAKE_SOURCE_DIR}/src/quake2/other/q_mem.c
    ${CMAKE_SOURCE_DIR}/3rdparty/tlsf/tlsf.c
)

target_include_directories(quake2 PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_SOURCE_DIR}/src/quake2
    ${CMAKE_SOURCE_DIR}/src/quake2/other
    ${CMAKE_SOURCE_DIR}/3rdparty/tlsf
    ${CMAKE_SOURCE_DIR}/3rdparty/pico_shared_drivers/fonts
)

# PICO_STACK_SIZE: core0's stack (cmake/psram_linker.cmake puts it in its own 16 KB
# region; the engine's measured high-water mark is about 7 KB). Core1 is launched
# with its own stack array, so the SDK reserves none for it.
# Q2_CPU_KHZ: 384000 (default) or 504000, see q2_boot.c; Q2_VREG: core voltage for it.
set(Q2_CPU_KHZ "384000" CACHE STRING "System clock in kHz (a multiple of 48000, or 126000, 252000 or 504000)")
if (Q2_CPU_KHZ GREATER 384000)
    set(_q2_vreg_default VREG_VOLTAGE_1_70)		# as the emulators (pico_shared) at 504 MHz
else()
    set(_q2_vreg_default VREG_VOLTAGE_1_35)
endif()
set(Q2_VREG "${_q2_vreg_default}" CACHE STRING "Core voltage (VREG_VOLTAGE_*)")
message(STATUS "pico-quake2 clock: ${Q2_CPU_KHZ} kHz at ${Q2_VREG}")

target_compile_definitions(quake2 PRIVATE
    Q2_DEVICE=1
    Q2_CPU_KHZ=${Q2_CPU_KHZ}
    Q2_VREG=${Q2_VREG}
    PICO_STACK_SIZE=16384
    PICO_CORE1_STACK_SIZE=0
    Q2_FCACHE_BASE=${Q2_FCACHE_BASE}
    Q2_FCACHE_SIZE=${Q2_FCACHE_SIZE}
)

# the engine headers carry tentative definitions that must merge with libq2's
target_compile_options(quake2 PRIVATE -fcommon)

# The display: HDMI through pico_hdmi, or the ILI9341 SPI LCD of the Fruit Jam
# Touch Deck (Q2_LCD, which its board header defines as well): q2_lcd.c, with the
# sound always on I2S. The library keeps pico_hdmi's place in the link.
if (Q2_LCD)
    target_sources(quake2 PRIVATE q2_lcd.c)
    target_compile_definitions(quake2 PRIVATE Q2_LCD=1)
    set(Q2_DISPLAY_LIB ili9341)
else()
    set(Q2_DISPLAY_LIB pico_hdmi)
endif()

target_link_libraries(quake2 PRIVATE
    q2
    pico_stdlib
    pico_multicore
    hardware_clocks
    hardware_pll
    hardware_vreg
    hardware_dma
    hardware_pio
    hardware_spi
    hardware_flash
    hardware_sync
    ${Q2_DISPLAY_LIB}
    pico_audio_i2s_shared
    tlv320dac3100
    pico_fatfs
    pico_psram
    # USB host input: TinyUSB reads tusb_config.h from this directory
    pico_shared_usb_hid
    tinyusb_host
    tinyusb_pico_pio_usb
    # NES/SNES controller ports (q2_nespad.cpp; unused without NES_PIN_CLK)
    pico_shared_nespad
    # Wii extension controllers on the codec's I2C bus (q2_wiipad.cpp; compiled
    # away with WII_PIN_SDA -1), and the bus clear it needs
    pico_shared_wiipad
    i2c_bus_recovery
    # the PWM audio jack (q2_audio.c; compiled away without PWM_AUDIO_PIN_L)
    pico_shared_pwm_audio
)

if (Q2_USB_CDC_STDIO)
    # The Fruit Jam Touch Deck, whose GPIO 44 (the UART's TX) is a button: stdio
    # over USB CDC on the native USB port, free there because the host is on PIO
    # USB. The device side of TinyUSB is started in q2_boot.c and pumped by
    # stdio_usb's low-priority interrupt; the SDK supplies the descriptors. See
    # tusb_config.h.
    pico_enable_stdio_uart(quake2 0)
    pico_enable_stdio_usb(quake2 1)
    target_compile_definitions(quake2 PRIVATE
        Q2_USB_CDC_STDIO=1
        PICO_STDIO_USB_ENABLE_IRQ_BACKGROUND_TASK=1
        PICO_STDIO_USB_ENABLE_TINYUSB_INIT=0
        PICO_STDIO_USB_USE_DEFAULT_DESCRIPTORS=1
        PICO_STDIO_USB_ENABLE_RESET_VIA_VENDOR_INTERFACE=0
        PICO_STDIO_USB_ENABLE_RESET_VIA_BAUD_RATE=0
        PICO_STDIO_USB_STDOUT_TIMEOUT_US=10000
    )
    target_link_libraries(quake2 PRIVATE tinyusb_device pico_unique_id)
elseif (Q2_NO_STDIO_UART)
    # Murmulator M2 and Olimex RP2040-PICO-PC: GPIO 0/1 are taken, so printf goes only
    # to the console on the screen (q2_console.c).
    pico_enable_stdio_uart(quake2 0)
    pico_enable_stdio_usb(quake2 0)
else()
    pico_enable_stdio_uart(quake2 1)
    pico_enable_stdio_usb(quake2 0)
endif()

q2_use_psram_linker_script(quake2)

# Pico SDK 2.3 adds two small SRAM users that this port does not need; both
# options are unknown to, and ignored by, older SDKs.
#   PICO_THREAD_LOCAL_CORE1_REINITIALIZE=0: no __thread / thread_local variables
#     exist here, so core 1 needs no TLS block of its own (saves 8 bytes on Arm).
#   PICO_SYNC_EXCLUSIVE_ACCESS_EVENT_WORKAROUND=0: RP2350 mutex waits keep
#     spinning as with SDK 2.2 instead of sleeping in __wfe; this only affects
#     power use, and the workaround's RAM code costs 28 (Arm) / 72 (RISC-V) bytes.
target_compile_definitions(quake2 PRIVATE
    PICO_THREAD_LOCAL_CORE1_REINITIALIZE=0
    PICO_SYNC_EXCLUSIVE_ACCESS_EVENT_WORKAROUND=0
)

pico_set_program_name(quake2 "pico-quake2")
pico_set_program_version(quake2 "${Q2_RELEASE_VERSION}")

pico_add_extra_outputs(quake2)
