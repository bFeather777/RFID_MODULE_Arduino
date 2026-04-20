cmake_minimum_required(VERSION 3.10)

# --- 1. 核心鎖定：在 project() 之前強制指定環境 ---
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR avr)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 強制路徑 (針對 Mac Homebrew)
set(CMAKE_C_COMPILER "/opt/homebrew/bin/avr-gcc")
set(CMAKE_CXX_COMPILER "/opt/homebrew/bin/avr-g++")


# 跳過所有 Mac 系統測試
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# --- 2. 宣告專案 ---
project(NanoMaster_RFID C CXX)

# --- 3. 晶片硬體參數 ---
set(MCU atmega328p)
set(F_CPU 16000000UL)
set(BAUD 115200) 
set(PORT /dev/cu.wchusbserial214420)

# --- 4. 編譯選項 (傳遞給 avr-gcc) ---
add_compile_options("-mmcu=${MCU}" "-DF_CPU=${F_CPU}" "-Os" "-Wall")
add_link_options("-mmcu=${MCU}")

# --- 5. 建立目標 ---
add_executable(NanoMaster 
    main.cpp
    PN532/PN532.cpp
    PN532_I2C/PN532_I2C.cpp
    
    PN532_settings/Wire.cpp
    PN532_settings/utility/twi.c
)

target_include_directories(NanoMaster PRIVATE 
    . 
    PN532 
    PN532_I2C
    NDEF
    PN532_settings           # 讓編譯器找到 Wire.h
    PN532_settings/utility   # 讓編譯器找到 twi.h
)

# --- 6. 終極自動化：一鍵燒錄 (make upload) ---
add_custom_target(upload
    COMMAND avr-objcopy -O ihex NanoMaster NanoMaster.hex
    COMMAND avrdude -c arduino -p ${MCU} -P ${PORT} -b ${BAUD} -U flash:w:NanoMaster.hex
    DEPENDS NanoMaster
    COMMENT "正在燒錄至 Nano 指揮塔... 請確認 LED 閃爍狀態"
)

# 針對 AVR 的編譯參數 (這部分通常在專案模板裡已經有了，確保有指定 MCU)
add_definitions("-mmcu=atmega328p")
add_definitions("-DF_CPU=16000000UL")