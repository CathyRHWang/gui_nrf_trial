cmake_minimum_required(VERSION 3.20.0)
#set(DTC_OVERLAY_FILE "${CMAKE_CURRENT_SOURCE_DIR}/board/nrf54h20dk_nrf54h20_cpuapp.overlay")
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(myapplication)

# ---------------------------------------------------------------------------
# Paths
# ---------------------------------------------------------------------------
set(EVE_GUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/eve_gui)

# ---------------------------------------------------------------------------
# Collect sources (GUI / framework)
# ---------------------------------------------------------------------------
file(GLOB CLICKME_SOURCES            "${EVE_GUI_DIR}/ClickMe/*.c")
file(GLOB ESD_CORE_SOURCES           "${EVE_GUI_DIR}/Esd_Core/*.c")
file(GLOB FT_ESD_FRAMEWORK_SOURCES   "${EVE_GUI_DIR}/FT_Esd_Framework/*.c")
file(GLOB FT_ESD_WIDGETS_SOURCES     "${EVE_GUI_DIR}/FT_Esd_Widgets/*.c")
# ---------------------------------------------------------------------------
# HAL sources (Zephyr backend only)
# ---------------------------------------------------------------------------
file(GLOB FT_EVE_HAL_SOURCES "${EVE_GUI_DIR}/FT_Eve_Hal/*.c")

# Drop every non-Zephyr backend
list(FILTER FT_EVE_HAL_SOURCES EXCLUDE REGEX ".*WIN32.*|.*LINUX.*|.*MSVC.*|.*FT9XX.*|.*STM32.*|.*RP2040.*|.*FT4222.*|.*MPSSE.*")

# Use the Impl file, NOT EVE_Platform_Zephyr.c
list(FILTER FT_EVE_HAL_SOURCES EXCLUDE REGEX ".*/EVE_Platform_Zephyr\\.c$")
list(APPEND FT_EVE_HAL_SOURCES "${EVE_GUI_DIR}/FT_Eve_Hal/EVE_HalImpl_Zephyr.c")


# ---------------------------------------------------------------------------
# Remove desktop main() from generated app, we use Zephyr entry instead
# ---------------------------------------------------------------------------
list(FILTER CLICKME_SOURCES EXCLUDE REGEX ".*/App__Generated\\.c$")

# ---------------------------------------------------------------------------
# Application sources
# ---------------------------------------------------------------------------
target_sources(app PRIVATE
  src/main.c
  #src/App_Stubs.c
  ${CLICKME_SOURCES}
  ${ESD_CORE_SOURCES}
  ${FT_ESD_FRAMEWORK_SOURCES}
  ${FT_ESD_WIDGETS_SOURCES}
  ${FT_EVE_HAL_SOURCES}
)

# ---------------------------------------------------------------------------
# Include directories
# ---------------------------------------------------------------------------
target_include_directories(app PRIVATE
  ${EVE_GUI_DIR}/ClickMe
  ${EVE_GUI_DIR}/Esd_Core
  ${EVE_GUI_DIR}/FT_Esd_Framework
  ${EVE_GUI_DIR}/FT_Esd_Widgets
  ${EVE_GUI_DIR}/FT_Eve_Hal
  ${EVE_GUI_DIR}/Data
)

# ---------------------------------------------------------------------------
# Compile-time defines
#  - Zephyr already defines __ZEPHYR__, and we use EVE_Platform.h to select Zephyr.
#  - DO NOT pass BT817/CHIPID here to avoid redefinition warnings;
#    keep those in your EVE_Config.h / EVE_Platform_Zephyr.h instead.
# ---------------------------------------------------------------------------
target_compile_definitions(app PRIVATE
  PLATFORM_ZEPHYR=1       # helps EVE_Platform.h choose the Zephyr backend
  ESD_SIMULATION=0        # using real target, not PC simulator
  EVE_DISPLAY_WIDTH=1280  # ok to keep these display params on CLI
  EVE_DISPLAY_HEIGHT=800
)

# ---------------------------------------------------------------------------
# Warnings you want to relax for generated/vendor code
# ---------------------------------------------------------------------------
target_compile_options(app PRIVATE
  -Wno-unused-parameter
  -Wno-unused-variable
  -Wno-sign-compare
  -Wno-missing-braces
)

# ---------------------------------------------------------------------------
# Optional: print counts to help debug the file sets
# ---------------------------------------------------------------------------
list(LENGTH CLICKME_SOURCES            _n_click)
list(LENGTH ESD_CORE_SOURCES           _n_core)
list(LENGTH FT_ESD_FRAMEWORK_SOURCES   _n_fw)
list(LENGTH FT_ESD_WIDGETS_SOURCES     _n_wid)
list(LENGTH FT_EVE_HAL_SOURCES         _n_hal)

message(STATUS "ClickMe sources: ${_n_click}")
message(STATUS "ESD Core sources: ${_n_core}")
message(STATUS "Framework sources: ${_n_fw}")
message(STATUS "Widget sources: ${_n_wid}")
message(STATUS "HAL sources: ${_n_hal}")

message(STATUS "CMake configuration complete for BT817 EVE GUI on Zephyr")
