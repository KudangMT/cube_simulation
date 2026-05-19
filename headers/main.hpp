#include <SFML/Graphics.hpp>
#include "../consts.hpp"
#include "../headers/init.hpp"
#include "../init.cpp"
#include "../graphics/slides.cpp"
#include "../graphics/buttons.cpp"
#include "../graphics/cube.cpp"
#include "../graphics/graph.cpp"
#include <Eigen/Dense>
#include <cmath>
#include <vector>
#include <iostream>
#include <algorithm>

InitParameters initialParams;
StartDialog dialog;


Button startButton(20.f, H - 20.f - 42.f, 220.f, 42.f, "Start simulation");
Button stopButton(260.f, H - 20.f - 42.f, 220.f, 42.f, "Stop simulation");
Button TogglePID(500.f, H - 24.f - 42.f, 120.f, 50.f, "Toggle PID");
bool simulationStarted = false;
bool PIDEnabled = false;
int activeSlider = -1;
double phi = 0.0;
double omega = 0.0;
double omegaprev = 0.0;
double P = 0.0, I = 0.0, D = 0.0;