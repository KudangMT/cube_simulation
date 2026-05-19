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

double omega_history[300] = {};
int history_pointer = 0;

InitParameters initialParams;
StartDialog dialog;

// inline const sf::Font& getDefaultSystemFont()
// {
//     static sf::Font font;
//     auto path = std::filesystem::path("C:/Windows/Fonts/SegoeUI.ttf");
//     font.openFromFile(path);
//     return font;
// }

Button startButton(20.f, H - 20.f - 42.f, 220.f, 42.f, "Start simulation");
Button stopButton(260.f, H - 20.f - 42.f, 220.f, 42.f, "Stop simulation");
Button TogglePID(500.f, H - 24.f - 42.f, 120.f, 50.f, "Toggle PID");

sf::Text PIDStatus = []() {
    sf::Text text(getDefaultSystemFont(), "", 24);
    text.setStyle(sf::Text::Bold | sf::Text::Underlined);
    return text;
}();

bool simulationStarted = false;
bool PIDEnabled = false;
int activeSlider = -1;
double phi = 0.0;
double omega = 0.0;
double omegaprev = 0.0;

inline void updatePIDStatus()
{
    PIDStatus.setString(PIDEnabled ? "PID: Enabled" : "PID: Disabled");
    PIDStatus.setFillColor(PIDEnabled ? sf::Color::Green : sf::Color::Red);
    const sf::FloatRect bounds = PIDStatus.getLocalBounds();
    PIDStatus.setOrigin(bounds.position + bounds.size);
    PIDStatus.setPosition(sf::Vector2f(static_cast<float>(W) - 10.f, static_cast<float>(H) - 10.f));
}

inline void initPIDStatus()
{
    PIDEnabled = false;
    updatePIDStatus();
}
double P = 0.0, I = 0.0, D = 0.0;