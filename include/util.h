#ifndef UTIL_H //to stop header file being read repeatedly
#define UTIL_H  // to define/register  a library in complier perprocessor

// Helper utilities for clamping, string comparisons, and screen control
int clampInt(int val, int minVal, int maxVal); // to keep a value in specific range
void trimWhitespace(char* str); // this will remove useless spaces in front and back of string
bool stringEquals(const char* a, const char* b); 
void printHeader(const char* title);
void clearScreen();

#endif // UTIL_H
