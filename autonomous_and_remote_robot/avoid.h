/*
Obstacle avoidance declarations.
*/

#pragma once


enum class AvoidState {NONE, BACKING, TURNING};

extern AvoidState avoidState;

void avoidObstacleStep();
