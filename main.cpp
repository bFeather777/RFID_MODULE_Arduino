#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include "main.h" 
#include <Wire.h>
#include "PN532_I2C/PN532_I2C.h"
#include "PN532/PN532.h"
#include <Arduino.h>
#include <string.h>
#include <score_library.h>

//要接led的腳位
//const int ledPin = 13;

// 初始化 I2C 介面的 PN532
PN532_I2C pn532i2c(Wire);
PN532 nfc(pn532i2c);

// extern "C" {
//     void pinMode(uint8_t, uint8_t);
//     void digitalWrite(uint8_t, uint8_t);
// }

// --- UART 相關  ---
void UART_init(unsigned int baud) {
    unsigned int ubrr = F_CPU/16/baud - 1;
    UBRR0H = (unsigned char)(ubrr >> 8);
    UBRR0L = (unsigned char)ubrr;
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);
    UCSR0C = (3 << UCSZ00);
}

void UART_SendString(const char* s) {
    while (*s) {
        while (!(UCSR0A & (1 << UDRE0)));
        UDR0 = *s++;
    }
}

char UART_GetChar(void) {
    // 監聽 UCSR0A 暫存器的 RXC0 位元，直到有資料進來
    while (!(UCSR0A & (1 << RXC0))); 
    return UDR0;
}

enum STATE_ORDER{

    STATE_IDLE,
    STATE_WAIT,
    STATE_STOP,

    STATE_MAX,




};

// 送出單一char
void UART_SendChar(char c) {
    // 等待發送緩衝區準備好 (UDRE0 位元變為 1)
    while (!(UCSR0A & (1 << UDRE0)));
    // 將字元放入資料暫存器，硬體會自動送出
    UDR0 = c;
}

// 將一個 byte (8 bits) 以 16 進位字串形式送出 (例如: 0x3A -> "3A")
void UART_SendHex8(uint8_t val) {
    // 16 進位字元查表
    const char hex_chars[] = "0123456789ABCDEF";
    
    // 處理高 4 位 (High Nibble)
    // 將數值右移 4 位，並用 0x0F 確保只取最後 4 位
    UART_SendChar(hex_chars[(val >> 4) & 0x0F]);
    
    // 處理低 4 位 (Low Nibble)
    // 直接用 0x0F 遮罩取出最後 4 位
    UART_SendChar(hex_chars[val & 0x0F]);
}



void UART_GetString(char* buffer, int max_len) {
    int i = 0;
    while (i < max_len - 1) {
        char c = UART_GetChar();
        
        if (c == '\n' || c == '\r') { // 遇到換行或回車就停止
            break;
        }
        buffer[i] = c;
        i++;
    }
    buffer[i] = '\0'; // 在結尾加上字串結束符號
}



// --- 點歌邏輯：根據卡片 UID 發送指令 ---
void Send_To_Pico(uint8_t* uid, uint8_t uidLength) {
   
        //UART_SendString("UID Length:%c",uidLength);
        int librarySize = sizeof(cardLibrary) / sizeof(CardMap);
        
        bool bFound = false;

        for (int i =0;i<librarySize;i++)
        {
            // 2. 使用 memcmp 比對記憶體內容
            // 如果傳回 0，代表這 4 個 bytes 完全一模一樣
            if (memcmp(uid, cardLibrary[i].uid, 4) == 0)
            {
                // 3. 根據對應的 SongID 發送指令
                switch (cardLibrary[i].track) 
                {
                    case PLAY_YOUR_NAME_ENGRAVED_HEREIN:
                        UART_SendString("PLAY_NAME_ENGRAVED\n");
                        bFound = true;
                        break;

                    case PLAY_A_UNIQUE_FLOWER_IN_THE_WORLD:
                        UART_SendString("PLAY_FLOWER\n"); //把訊號縮短
                        bFound = true;
                        break;

                    case PLAY_LETS_NOT_LEAVE_OUR_YOUTH_BLANK:
                        UART_SendString("PLAY_YOUTH_BLANK\n");
                        bFound = true;
                        break;

                    case PLAY_DISNEY:
                        UART_SendString("PLAY_DISNEY\n");
                        bFound = true;
                        break;

                    case TEST_HAND:
                        UART_SendString("TEST_HAND\n");
                        bFound = true;
                        

                        
                        break; // 

                    default:
                        bFound = true;

                        break;
                }

            }
        }
        if (!bFound) { //若是找不到歌曲
            UART_SendString("THIS_SONG_DOESNT_EXIST\n");
        }



    }

    // if (uid[0] == 0x93 && uid[1] == 0xB6 && uid[2] == 0x3B && uid[3] == 0x96)  //對應卡號的每個位數，確保不會有另一張卡片
    // { 
    //     //世界上唯一的花
    //     UART_SendString("PLAY_A_UNIQUE_FLOWER_IN_THE_WORLD\n"); //送出字串給所有的Pico
    // } else if(uid[0] == 0x21 && uid[1] == 0xF3 && uid[2] == 0x03 && uid[3] == 0x07)
    // {
    //     //年輕不要留白
    //     UART_SendString("PLAY_LETS_NOT_LEAVE_OUR_YOUTH_BLANK\n"); //送出字串給所有的Pico
    // }
    // else if(uid[0] == 0x41 && uid[1] == 0xA6 && uid[2] == 0x68 && uid[3] == 0x55)
    // {
    //     //刻在我心底的名字
    //     UART_SendString("PLAY_YOUR_NAME_ENGRAVED_HEREIN\n"); //送出字串給所有的Pico
    // }
    // else{
    //     //其他狀況
    //     UART_SendString("THIS_SONG_DOESNT_EXIST\n"); 
    // }


int main(void) {

    int current_state = STATE_IDLE;
    char rx_buffer[32] = {0}; //接收到的緩衝區

    //Serial.begin(9600);
    UART_init(9600); //原始方法，設定傳輸的 BaudRate
    
    _delay_ms(2000);

    // bool bool_sense_card;

       bool bool_receive_end = false;
    // bool_sense_card = true;

    sei(); // 1. 先把總開關打開

        //UART_SendString("Power On...\n"); 

    // UART_init(9600);


    // 2. 初始化 I2C
    Wire.begin(); 
    //UART_SendString("I2C OK.\n");   

    // // 3. 初始化 LED (Pin 13)

    //pinMode(ledPin,0x1);

    DDRB |= (1 << DDB5); 
    PORTB |= (1 << PORTB5); // 先點亮，代表跑過初始化了
    //ART_SendString("初始化LED OK.\n");   

    // // 4. 初始化 PN532
    //UART_SendString("準備進入 nfc.begin()...\n");
    nfc.begin();
    //UART_SendString("nfc.begin() 完成，準備讀取版本資訊...\n");
    uint32_t versiondata = nfc.getFirmwareVersion();
    if (!versiondata) {
        UART_SendString("錯誤：找不到 PN532 韌體資訊！\n");
        while (1){
        PORTB |= (1 << PB5);  // 
        _delay_ms(100);
        PORTB &= ~(1 << PB5);
        _delay_ms(100);
         }; 
    }
        //UART_SendString("PN532 找到了!\n");

    _delay_ms(500);


    nfc.SAMConfig(); // 設定為讀取模式
    //UART_SendString("System Ready. Waiting for Card...\n");

    uint8_t success;
    uint8_t uid[] = { 0, 0, 0, 0, 0, 0, 0 }; 
    uint8_t uidLength;

    // 設定 A0 (PC0) 為輸出
    DDRC |= (1 << DDC0);

    //UART_SendString("初始化完畢...\n");

    while (1) {
    // PORTB ^= (1 << PORTB5); // 閃爍 LED
    // _delay_ms(2000);
        //UART_SendString("正在讀卡...\n");
        // digitalWrite(ledPin, HIGH); 
        // delay(500); // LED亮
        // digitalWrite(ledPin, LOW);
        // delay(500); // LED暗

        switch(current_state)
        {

            case STATE_IDLE:
                // 嘗試感應卡片 (非阻塞讀取)
                //UART_SendString("嘗試感應卡片\n");
                memset(uid, 0, sizeof(uid));
                
                success = nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength);

                // 點亮 LED
                PORTC |= (1 << PORTC0);
                _delay_ms(900);
               // 熄滅 LED
                PORTC &= ~(1 << PORTC0);
                //_delay_ms(300);

                if (success) {
                    // 找到卡片了！執行點歌邏輯
                    
                    // ////下面的這一行會顯示卡片資訊，註解掉是為了不要把它送給pico
                    // UART_SendString("Card Detected! UID: ");

                    // ////下面這個會顯示出卡片的8碼UID，註解掉是為了避免傳過去，以後要除錯再打開
                    // for (uint8_t i = 0; i < uidLength; i++) {
                    //     UART_SendHex8(uid[i]); // 呼叫自定義的 16 進位列印函式
                    //     UART_SendString(" ");  // 每個 byte 之間加個空格方便閱讀
                    // }
                    // UART_SendString("\n");

                    //_delay_ms(500);

 
                    Send_To_Pico(uid, uidLength); //將資訊送到 Pico

                    //點亮LED
                    PORTC |= (1 << PORTC0);
                    _delay_ms(3000);
                    // 熄滅 LED
                    PORTC &= ~(1 << PORTC0);
                    //DEBUG_PRINT("送出指令碼");
                    // digitalWrite(ledPin, HIGH); 
                    // delay(5000); // LED亮五秒
                    // digitalWrite(ledPin, LOW);

                    // 延遲一段時間，避免同一張卡重複觸發
                    
                    current_state = STATE_WAIT;
                    //bool_sense_card = false;
                }

                break;

            case STATE_WAIT:

                

                while(!bool_receive_end)
                {
                    UART_GetString(rx_buffer, sizeof(rx_buffer));

                     if (strcmp(rx_buffer, "PLAY_DONE") == 0) {
                    // 收到播放結束訊號
                    //點亮LED
                    PORTC |= (1 << PORTC0);
                    _delay_ms(2000);
                    bool_receive_end = true;
                    current_state = STATE_STOP;
                    }

                }


                break;
            
            case STATE_STOP:

                // 熄滅 LED
                PORTC &= ~(1 << PORTC0);
                //_delay_ms(500);

                bool_receive_end = false; //還原回false;

                current_state = STATE_IDLE;

                break;

            
        } 
    }

    //UART_SendString("暫時這樣子吧，讓它不要重複讀卡兩次＠＠");

    return 0;
};