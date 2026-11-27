// #pragma once
// #include "../include/board.h"
// #include "../include/gamerunner.h"

// #include <Arduino.h>



// constexpr int HALL_ROW_PIN[8] = {15,2,4,16,17,5,18,19};
// #define HALL_DATA 27
// #define HALL_SRCLK 25
// #define HALL_RCLK 26

// void shift_register(int dataVal, int dataPin, int strclk){
//     digitalWrite(dataPin, dataVal);
//     digitalWrite(strclk,1);
//     digitalWrite(strclk,0);
// }

// void GameRunner::read_row(int rowNum){
//     //reads the row and puts it into stored values of board read
//     uint8_t rowLayout = 0;
//     for (int i = 0; i < 8; i++){
//         shift_register(rowNum == i, HALL_DATA, HALL_SRCLK);
//     }
//     digitalWrite(HALL_RCLK,1);

//     for (int i = 0; i < 8; i++){
//         rowLayout |= digitalRead(HALL_ROW_PIN[i])<<i;
//     }
//     uint64_t rowClear = ~(0xFF<<(8*rowNum));
//     boardRead &= rowClear;
//     boardRead |= (uint64_t)rowLayout<<(8*rowNum); 
// }