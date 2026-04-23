#ifndef SCORE_LIBRARY_H
#define SCORE_LIBRARY_H

#include <Arduino.h>

// 定義易讀的曲目代號
enum SongID {
    IDLE = 0,
    PLAY_YOUR_NAME_ENGRAVED_HEREIN,
    PLAY_A_UNIQUE_FLOWER_IN_THE_WORLD,
    PLAY_LETS_NOT_LEAVE_OUR_YOUTH_BLANK,
    PLAY_DISNEY,
    TEST_HAND,

    Song_ID_MAX,
};

// 定義卡片資料結構
struct CardMap {
    uint8_t uid[4];  //uint8_t就是byte
    SongID track;
};

// 曲目卡片庫
const CardMap cardLibrary[] = {
    {{0x41, 0xA6, 0x68, 0x55}, PLAY_YOUR_NAME_ENGRAVED_HEREIN}, // 盧廣仲 刻在我心底的名字
    {{0x93, 0xB6, 0x3B, 0x96}, PLAY_A_UNIQUE_FLOWER_IN_THE_WORLD}, // SMAP 世界上唯一的花
    {{0x21, 0xF3, 0x03, 0x07}, PLAY_LETS_NOT_LEAVE_OUR_YOUTH_BLANK}, // 城市少女，年輕不要留白
    {{0x96, 0xEE, 0xE3, 0x3D}, PLAY_DISNEY}, // 城市少女，年輕不要留白
    {{0x31, 0xE6, 0xC3, 0x16}, TEST_HAND},
};

// 計算陣列長度，方便後續迴圈使用
const int cardCount = sizeof(cardLibrary) / sizeof(CardMap);

#endif