#ifndef ARDUINO_H
#define ARDUINO_H

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <avr/interrupt.h>


#define HIGH 0x1
#define LOW  0x0
#define delay(ms) _delay_ms(ms)

#define SDA 4
#define SCL 5
#define digitalWrite(pin, val) // 純 AVR 這裡暫時留空，twi.c 只是拿來做初始化拉高
#define micros() 0             // twi.c 的 Timeout 檢查會用到，暫時給 0 避開編譯錯誤

// --- 2. C/C++ 共通布林值定義 ---
#ifndef __cplusplus
  #include <stdbool.h>  // C 語言需要這個才有 bool
#endif

// --- 3. 只有 C++ 編譯時才載入的部分 ---
#ifdef __cplusplus
#include <stddef.h>
class Print {
public:
    virtual size_t write(uint8_t) = 0;
    virtual size_t write(const uint8_t *buffer, size_t size) {
        size_t n = 0;
        while (size--) {
            if (write(*buffer++)) n++;
            else break;
        }
        return n;
    }
};
#endif

#endif