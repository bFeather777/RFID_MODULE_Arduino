#ifndef MAIN_H
#define MAIN_H

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h> // 提供 uint8_t 等型別定義

void UART_init(unsigned int baud);
void UART_SendString(const char* s);
void UART_SendHex8(uint8_t val);
void UART_SendChar(char c);
char UART_GetChar(void);
void Handle_RFID_Tag(uint8_t* uid, uint8_t uidLength);

#endif