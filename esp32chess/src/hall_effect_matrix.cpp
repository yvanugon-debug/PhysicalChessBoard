#pragma once
#include "../include/board.h"
#include "../include/gamerunner.h"

#include <Arduino.h>



constexpr int HALL_COL_PIN[8] = {1,2,3,4,5,6,7,8};



void GameRunner::read_row(int rowNum){
    //reads the row and puts it into stored values of board read
    uint8_t rowLayout = 0;
    
    for (int i = 0; i < 8; i++){
        rowLayout |= digitalRead(HALL_COL_PIN[i])<<i;
    }
    uint64_t rowClear = ~(0xFF<<(8*rowNum));
    boardRead &= rowClear;
    boardRead |= (uint64_t)rowLayout<<(8*rowNum); 
}