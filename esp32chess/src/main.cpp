#include <Arduino.h>
#include <FunctionalInterrupt.h>
#include "board.h"
#include "../include/gamerunner.h"

Board board;
GameRunner runner(board);
hw_timer_t *timer =  timerBegin(0,60,true);

void IRAM_ATTR onTimer() {
  //Serial.println("interrupt game");
  board.display_board();
  runner.check_draw_agreement();
  runner.check_resign();
  runner.display_IO();
}

void initialise_pins();

void setup() {
  //uint32_t frequency = 10000;
  Serial.begin(115200);
  delay(500);   // lets the monitor connect before your first print
  Serial.println("boot");
  //hw_timer_t *timer =  timerBegin(0,60,true);
  initialise_pins();
  int ERROR_LED = 2;
  pinMode(ERROR_LED,OUTPUT);
  if (timer == NULL){
    digitalWrite(ERROR_LED,1);
    while(1){delay(10000);}
  }
  timerStart(timer);
  timerAttachInterrupt(timer, &onTimer,true);
  timerAlarmWrite(timer, 1000, true);
  timerAlarmEnable(timer);
  board.turn = board.turn ^ board.blackMask;
}

void loop() {
  // put your main code here, to run repeatedly:
  
  runner.game_runner();
  timerStop(timer);
  delay(1000);
  runner.display_result();
  //delay(2000);
  
  ESP.restart();
}

// put function definitions here:
// #include <Arduino.h>


// void shift_register(int dataVal, int dataPin, int strclk){
//     digitalWrite(dataPin, dataVal);
//     digitalWrite(strclk,1);
//     digitalWrite(strclk,0);
// }

// void practice_image(){
//     uint8_t boardLayout[8][8] = {
//         {1,1,1,1,1,1,1,1},
//         {0,0,0,0,1,0,0,0},
//         {0,0,0,0,1,0,0,0},
//         {0,0,0,0,1,0,0,0},
//         {0,0,0,0,1,0,0,0},
//         {0,0,0,0,1,0,0,0},
//         {0,0,0,0,1,0,0,0},
//         {0,0,0,0,1,0,0,0},
//     };
//     int data =13;
//     int rclk = 12;
//     int srclk = 14;
//     pinMode(data, OUTPUT);
//     pinMode(rclk, OUTPUT);
//     pinMode(srclk, OUTPUT);
//     int rowNum = 0;
//     while(1){
//         for (int i = 0; i< 8; i++){
//             if (i == rowNum){
//                 shift_register(1,data,srclk);
//             }else{
//                 shift_register(0,data,srclk);
//             }
//         }
//         for (int i = 0; i < 8; i++){
//             shift_register(boardLayout[rowNum][i],data,srclk);
//         }
//         digitalWrite(rclk, 1);
//         digitalWrite(rclk, 0);
//         rowNum++;
//         if (rowNum >= 8) rowNum = 0;

//     }
// }

// void setup(){
//   practice_image();

// }

// void loop(){

// }