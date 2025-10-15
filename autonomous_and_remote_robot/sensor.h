/*
Ultrasonic sensor declarations.
*/

#pragma once


float measureDistanceCm();
bool isValidDistance(float cm);
float median3(float a, float b, float c);
template<typename T> void swap(T &x, T &y);
