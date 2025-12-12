#include "LCDdisplay.h"

LCD::LCD() : text(""), line(0), lcd(0x27, 16,2) {}

void LCD::begin() {
    lcd.init();
    lcd.backlight();
}

void LCD::printLine(uint8_t line, String text) {
    this->line = line;
    this->text = text;
    lcd.setCursor(0, line);
    lcd.print(text);
}