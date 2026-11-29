#pragma once

// Original global declarations from testing.ino. Values and types retained.
// See docs/HARDWARE.md for the pin map and docs/SOURCE_NOTES.md for known issues.

int ledPin = 13;
int trigPinfor = 4;
int echoPinfor = 2;
int trigPinright = 8;
int echoPinright = 7;
int trigPinleft = 11;
int echoPinleft = 10;
int trigPinback = 13;
int echoPinback = 12;

int motor1pin1 = 3;
int motor1pin2 = 5;
int motor2pin1 = 6;
int motor2pin2 = 9;

int joyX = A0;
int joyY = A1;


char bt = ' '; // Initialize bt to some default value
int flag = 0;

int durationf, durationr, durationl, durationb;
