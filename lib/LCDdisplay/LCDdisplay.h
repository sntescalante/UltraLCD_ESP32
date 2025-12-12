#pragma once
#include <Arduino.h>
#include "LiquidCrystal_I2C.h"

class LCD{
    private:
        String text;
        uint8_t line;
        LiquidCrystal_I2C lcd;
    public:
        LCD();
        void begin();
        void printLine(uint8_t line, String text);
};