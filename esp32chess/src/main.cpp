#include <Arduino.h>
#include <FunctionalInterrupt.h>
#include "../include/board.h"
#include "../include/gamerunner.h"

Board board;
GameRunner runner(board);

void IRAM_ATTR onTimer() {
  board.display_board();
}

void setup() {
  //uint32_t frequency = 10000;
  hw_timer_t *timer =  timerBegin(0,80,true);
  int ERROR_LED = 15;
  if (timer == NULL){
    digitalWrite(ERROR_LED,1);
    while(1){delay(10000);}
  }
  timerStart(timer);
  timerAttachInterrupt(timer, &onTimer,true);
  timerAlarmWrite(timer, 1000, true);
  timerAlarmEnable(timer);
}

void loop() {
  // put your main code here, to run repeatedly:
  runner.game_runner();
}

// put function definitions here:
