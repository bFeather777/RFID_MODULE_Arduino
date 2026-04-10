#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#ifndef __AVR_ATmega328P__
    #define __AVR_ATmega328P__
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>

// 定義 SPI 腳位 (Port B)
#define SS_PIN    PORTB2  // Nano D10
#define RST_PIN   PORTB1  // Nano D9

void SPI_Init() {
    // 1. 設定 MOSI, SCK, SS(D10) 為輸出；MISO 為輸入
    DDRB |= (1 << DDB3) | (1 << DDB5) | (1 << DDB2); 
    DDRB &= ~(1 << DDB4); // MISO 設為輸入

    // 2. 啟動 SPI，設定為 Master 模式，時脈速率為 F_CPU/16 (1MHz)
    // SPE: SPI Enable, MSTR: Master Mode, SPR0: fosc/16
    SPCR = (1 << SPE) | (1 << MSTR) | (1 << SPR0);
}

uint8_t SPI_Transfer(uint8_t data) {
    // 1. 將資料放入 SPI 資料暫存器
    SPDR = data;
    // 2. 等待傳輸完成 (SPIF 旗標變為 1)
    while (!(SPSR & (1 << SPIF)));
    // 3. 回傳收到的資料
    return SPDR;
}

void RC522_WriteReg(uint8_t reg, uint8_t val) {
    PORTB &= ~(1 << PORTB2); // 拉低 SS (D10)，開始通訊
    SPI_Transfer((reg << 1) & 0x7E); // 傳送位址 (最高位 0 代表寫入)
    SPI_Transfer(val);               // 傳送數值
    PORTB |= (1 << PORTB2);  // 拉高 SS，結束通訊
}

uint8_t RC522_ReadReg(uint8_t reg) {
    uint8_t val;
    PORTB &= ~(1 << SS_PIN);            // Select Slave
    SPI_Transfer(((reg << 1) & 0x7E) | 0x80); // Address (MSB 1 for Read)
    val = SPI_Transfer(0x00);           // Send dummy to read
    PORTB |= (1 << SS_PIN);             // Deselect Slave
    return val;
}

void RC522_Init() {
   // 軟體重置 (CommandReg = 0x01, SoftReset = 0x0F)
    RC522_WriteReg(0x01, 0x0F);
    _delay_ms(50);
    
    // 設定計時器與模式 (針對標準 ISO14443A)
    RC522_WriteReg(0x2A, 0x8D); // TModeReg
    RC522_WriteReg(0x2B, 0x3E); // TPrescalerReg
    RC522_WriteReg(0x2D, 30);   // TReloadRegL
    RC522_WriteReg(0x2C, 0);    // TReloadRegH
    RC522_WriteReg(0x15, 0x40); // TxASKReg (100% ASK)
    RC522_WriteReg(0x11, 0x3D); // ModeReg

    // 開啟天線 (TxControlReg = 0x14)
    uint8_t curr = RC522_ReadReg(0x14);
    RC522_WriteReg(0x14, curr | 0x03);
}

void UART_init(unsigned int baud) {
    unsigned int ubrr = F_CPU/16/baud - 1;
    UBRR0H = (unsigned char)(ubrr>>8);
    UBRR0L = (unsigned char)ubrr;
    // 啟用發送 (TXEN) 與接收 (RXEN)
    UCSR0B = (1<<RXEN0)|(1<<TXEN0);
    // 設定格式: 8位資料, 1位停止位
    UCSR0C = (3<<UCSZ00);
}

void UART_SendChar(char c) {
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = c;
}

void UART_SendString(const char* s) {
    while (*s) UART_SendChar(*s++);
}

void UART_SendHex(uint8_t n) {
    char hex[] = "0123456789ABCDEF";
    UART_SendChar(hex[(n >> 4) & 0x0F]);
    UART_SendChar(hex[n & 0x0F]);
}

int main(void) {
    SPI_Init();
    UART_init(9600);


    while (1) {
        //printf("PLAY_JOY\n");
        UART_SendString("PLAY_JOY\n");
        _delay_ms(5000);
        UART_SendString("STOP_ALL\n");
        _delay_ms(5000);
        _delay_ms(2000);
    }
    // while (1) {
    //     // 1. 清空 FIFO 與中斷
    //     RC522_WriteReg(0x01, 0x00);      // Idle
    //     RC522_WriteReg(0x04, 0x7F);      // ComIrqReg (清除所有中斷標誌)
    //     RC522_WriteReg(0x0A, 0x80);      // FIFOLevelReg (清除 FIFO 指針)

    //     // 2. 準備尋卡 (REQA = 0x26)
    //     RC522_WriteReg(0x09, 0x26);
    //     RC522_WriteReg(0x01, 0x0C);      // Transceive 指令

    //     // 3. 啟動發送 (BitFramingReg)
    //     RC522_WriteReg(0x0D, 0x80);      // StartSend = 1

    //     _delay_ms(50); // 給予物理感應時間

    //     // 4. 檢查是否有「接收完成」的中斷 (RxIRq)
    //     uint8_t irq = RC522_ReadReg(0x04); 
    //     if (irq & 0x20) { // 如果 RxIRq 位元被拉高，代表真的收到卡片回訊了
    //         uint8_t n = RC522_ReadReg(0x0A); 
    //         if (n > 0) {
    //             UART_SendString("【感應成功】有效數據長度: ");
    //             UART_SendHex(n);
    //             UART_SendString(" | 內容: ");
    //             for (uint8_t i = 0; i < n; i++) {
    //                 UART_SendHex(RC522_ReadReg(0x09));
    //                 UART_SendChar(' ');
    //             }
    //             UART_SendString("\r\n");
                
    //             // 這裡才是觸發 8 片 Pico 的安全位置！
    //         }
    //     }

    //     _delay_ms(300); // 掃描頻率
    // }
    return 0;
}