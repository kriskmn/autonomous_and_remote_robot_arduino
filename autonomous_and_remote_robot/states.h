/*
Robot state declarations.
Defines states and logic for robot movement.
*/

#pragma once


enum class RobotState {FORWARD, STOPPED, AVOIDING};

void runRobotLogic();
