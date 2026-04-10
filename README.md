# 2026-04-07-Tue
1.安裝arduino開發與編譯環境
2.實驗以c++編譯與燒錄範例程式，讓led燈閃爍
3.嘗試控制RC522，傳回版本資訊，但是因訊號高準位不匹配，導致無法正確運作

# 2026-04-10-Fri
1.先暫緩有關RC522的控制
2.嘗試使用UART連線到Pico成功


# Hardware
| Nano Pin | Function  | 
------------------------
|      D9  |       RST | 
|      D10 | SDA(Sync) | 
|      D11 |      MOSI |
|      D12 |      MISO |     
|      D13 |      SCK  | 
|      GND |    Ground | 