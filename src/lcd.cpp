#include "lcd.h"
#include "timer.h"
#include <util/delay.h>

// Initializes all pins related to the LCD to be outputs
void initLCDPins(){
    // Initialize control pins RS and EN as output
    DDRB |= (1 << PB6) | (1 << PB5);
    // Initialize data pins as output
    DDRA |= (1 << PA0) | (1 << PA1) | (1 << PA2) | (1 << PA3);
}

void fourBitCommandWithDelay(unsigned char data, unsigned int delay){
  PORTA = 0x0F & data;
  // Set RS to low
  PORTB &= ~(1 << PB6);
  // Set EN to high
  PORTB |= (1 << PB5);
  // Delay to make sure signal reaches LCD
  delayUs(2);
  // Reset EN
  PORTB &= ~(1 << PB5);
  delayUs(delay);
}

void eightBitCommandWithDelay(unsigned char command, unsigned int delay){
    // Top 4 bits
    PORTA = 0x0F & (command >> 4);
    // Set RS to low
    PORTB &= ~(1 << PB6);
    // Set EN to high
    PORTB |= (1 << PB5);
    // Delay to make sure signal reaches LCD
    delayUs(2);
    // Reset EN
    PORTB &= ~(1 << PB5);
    // Bottom 4 bits
    PORTA = 0x0F & command;
    // Set EN to high
    PORTB |= (1 << PB5);
    // Delay to make sure signal reaches LCD
    delayUs(2);
    // Reset EN
    PORTB &= ~(1 << PB5);
    delayUs(delay);
}

void writeCharacter(unsigned char character){
    // Top 4 bits
    PORTA = 0x0F & (character >> 4);
    // Set RS to high
    PORTB |= (1 << PB6);
    // Set EN to high
    PORTB |= (1 << PB5);
    // Delay to make sure signal reaches LCD
    delayUs(2);
    // Reset EN
    PORTB &= ~(1 << PB5);
    // Bottom 4 bits
    PORTA = 0x0F & character;
    // Set EN to high
    PORTB |= (1 << PB5);
    // Delay to make sure signal reaches LCD
    delayUs(2);
    // Reset EN
    PORTB &= ~(1 << PB5);
    delayUs(46);
}

void writeString(const char *string){
    int i = 0;
    unsigned char cur;
    // Print character until null character
    while(1) {
        cur = string[i] ;
        if (cur == '\0') break;
        writeCharacter(cur);
        i++;
    }
}

void moveCursor(unsigned char x, unsigned char y){
    unsigned char address;
    // First row add offset to 0x80
    if (y == 0) {
        address = 0x80 + x;
    }
    // Second row add offset to 0xC0
    else {
        address = 0xC0 + x;
    }
    eightBitCommandWithDelay(address, 53);
}

void initLCDProcedure(){
  // Delay 15 milliseconds
    delayMs(15);
  // Write 0b0011 to DB[7:4] and delay 4100 microseconds
    fourBitCommandWithDelay(0b0011, 4100);
  // Write 0b0011 to DB[7:4] and delay 100 microseconds
    fourBitCommandWithDelay(0b0011, 100);
  // write 0b0011 to DB[7:4] and 100us delay
    fourBitCommandWithDelay(0b0011, 100);
  // write 0b0010 to DB[7:4] and 100us delay.
    fourBitCommandWithDelay(0b0010, 100);
  // Function set in the command table with 53us delay
    eightBitCommandWithDelay(0b00101000, 53);
  // Display off in the command table with 53us delay
    eightBitCommandWithDelay(0b00001000, 53);
  // Clear display in the command table. Remember the delay is longer!!!
    eightBitCommandWithDelay(0b00000001, 2000);
  // Entry Mode Set in the command table.
    eightBitCommandWithDelay(0b00000110, 53);
  // Display ON/OFF Control in the command table
    eightBitCommandWithDelay(0b00001100, 53);
}

void initLCD(){
  initLCDPins();
  initLCDProcedure();
}
