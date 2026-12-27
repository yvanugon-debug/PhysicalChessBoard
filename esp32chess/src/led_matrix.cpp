#pragma once
#include <Arduino.h>
#include "../include/board.h"
#include "../include/gamerunner.h"
#define LED_CLK 2
#define LED_SRCLK 4
#define LED_DATA 15
constexpr int HALL_ROW_PIN[8] = {13,14,27,26,25,33,32,35};
#define HALL_DATA 16
#define HALL_SRCLK 5
#define HALL_RCLK 17
#define BUTTON_DATA 18
#define BUTTON_RCLK 19
#define BUTTON_SRCLK 21
#define BUTTON_READ 22


void GameRunner::check_draw_agreement(){
    //third bit of each half byte
    uint8_t drawMask = 0x44;
    uint8_t buttonRead = read_buttons();

    if (drawMask & buttonRead){
        IOLight |= drawMask & buttonRead;
        board.gameDraw = (drawMask == (drawMask & IOLight));
    }
}

void GameRunner::check_resign(){
    uint8_t resignMask = 0x88;
    uint8_t  buttonRead = read_buttons();
    if (buttonRead & resignMask){
        IOLight |= resignMask & buttonRead;
        board.gameResign = buttonRead & resignMask;
    }
}

void initialise_pins(){
    pinMode(LED_CLK,OUTPUT);
    pinMode(LED_SRCLK,OUTPUT);
    pinMode(LED_DATA,OUTPUT);
    pinMode(HALL_DATA,OUTPUT);
    pinMode(HALL_SRCLK,OUTPUT);
    pinMode(HALL_RCLK,OUTPUT);
    pinMode(BUTTON_DATA,OUTPUT);
    pinMode(BUTTON_RCLK,OUTPUT);
    pinMode(BUTTON_SRCLK,OUTPUT);
    //pin 35 defaults to INPUT not INPUT_PULLUP (due to the esp32 not having an internal pullup on that pin)
    //it is pulled high externally
    for (int i = 0; i<8;i++){
        pinMode(HALL_ROW_PIN[i],INPUT_PULLUP);
    }
    pinMode(BUTTON_READ,INPUT_PULLDOWN);
}


void shift_register(int dataVal, int dataPin, int strclk){
    digitalWrite(dataPin, dataVal);
    digitalWrite(strclk,1);
    digitalWrite(strclk,0);
}

void GameRunner::read_board(){
    //reads the row and puts it into stored values of board read
    for (int rowNum = 0; rowNum < 8; rowNum++){
        uint8_t rowLayout = 0;
        for (int i = 0; i < 8; i++){
            shift_register(0,HALL_DATA,HALL_SRCLK);
        }
        digitalWrite(HALL_RCLK,1);
        digitalWrite(HALL_RCLK,0);
        delayMicroseconds(100);
        for (int i = 0; i < 8; i++){
            shift_register(rowNum == i, HALL_DATA, HALL_SRCLK);
        }
        digitalWrite(HALL_RCLK,1);
        digitalWrite(HALL_RCLK,0);
        delayMicroseconds(100);


        for (int i = 0; i < 8; i++){
            rowLayout |= digitalRead(HALL_ROW_PIN[i])<<(7-i);
        }
        uint64_t rowClear = ~(0xFFULL<<(8*rowNum));
        boardRead &= rowClear;
        boardRead |= (uint64_t)(~rowLayout)<<(8*rowNum); 
    }
    
    
}
void GameRunner::display_IO(){
    uint8_t sel = 1;
    for (int i  = 0; i < 8; i++){
        shift_register((sel & IOLight),BUTTON_DATA,BUTTON_SRCLK);
        sel = sel << 1;
    }
    for (int i = 0; i< 8; i++){
        shift_register(0,BUTTON_DATA,BUTTON_SRCLK);
    }
    digitalWrite(BUTTON_RCLK,1);
    digitalWrite(BUTTON_RCLK,0);
}


uint8_t GameRunner::read_buttons(){
  uint8_t buttonSel = 1;
  uint8_t buttonPress = 0;
  for (int i = 0; i < 8; i++){
    uint8_t sel = 1;
    for(int j = 0; j < 16; j++){
      shift_register(0,BUTTON_DATA,BUTTON_SRCLK);
    }
    digitalWrite(BUTTON_RCLK,1);
    digitalWrite(BUTTON_RCLK,0);
    
    //push the led info through
    for (int j = 0; j< 8; j++){
        shift_register((sel == IOLight),BUTTON_DATA,BUTTON_SRCLK);
        sel = sel << 1;  
    }
    sel = 1;
    for(int j = 0; j < 8; j++){
      shift_register((sel == buttonSel),BUTTON_DATA,BUTTON_SRCLK);
      sel = sel << 1;
    }
    digitalWrite(BUTTON_RCLK,1);
    digitalWrite(BUTTON_RCLK,0);
    if (!digitalRead(BUTTON_READ)){
      buttonPress |= buttonSel;
    }
    buttonSel = buttonSel << 1;
  }
  //ik it is sketchy but this allows promotion input to use the buttons pressed without messing with shift register
  buttonsPressed = buttonPress;
  return buttonPress;
}

void Board::display_board(){
    for (int i = 0; i< 8; i++){
        if (i == boardDisplayRow){
            shift_register(1,LED_DATA,LED_SRCLK);
        }
        else{
            shift_register(0,LED_DATA,LED_SRCLK);
        }
    }
    uint8_t bitMask = 1;
    for (int i = 0; i < 8; i++){
        shift_register((boardDisplayBits>>boardDisplayRow*8) & bitMask, LED_DATA,LED_SRCLK);
        bitMask = bitMask << 1;
    }
    digitalWrite(LED_CLK, 1);
    digitalWrite(LED_CLK, 0);
    boardDisplayRow++;
    if (boardDisplayRow == 8){
        boardDisplayRow = 0;
    }

}



void clear_board(int dataPin, int strclk, int rclk){
    for (int i = 0 ; i < 16; i++){
        shift_register(0, dataPin, strclk);
    }
    digitalWrite(rclk,1);
    digitalWrite(rclk,0);
}

void light_board(int pattern[8][8],int dataPin, int strclk, int rclk){
    for (int i = 0; i < 8; i++){
        int row[8] = {0};
        row[i] = 1;
        for (int j = 0; j< 8; j++){
            shift_register(row[j],dataPin,strclk);
        }
        for (int j = 0; j < 8; j++){
            shift_register(pattern[i][j], dataPin,strclk);
        }
        digitalWrite(rclk,1);
        digitalWrite(rclk,0);
    }

}