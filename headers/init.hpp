#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <string>
#include <vector>
#include "../graphics/buttons.cpp"

struct InitParameters
{
    float k = 0.f;
    float t = 0.f;
    float l = 0.f;
};

class StartDialog
{
public:
    StartDialog();
    bool run(InitParameters& out);

private:
    void draw(sf::RenderWindow& window);
    bool parseInputs(InitParameters& out);
    bool isAllowedInput(char32_t unicode) const;

private:
    sf::Font font;
    sf::Text titleText;
    sf::Text descriptionText;
    std::vector<sf::Text> labelText;
    std::array<sf::RectangleShape, 3> inputBoxes;
    std::vector<sf::Text> inputTexts;
    std::array<std::string, 3> inputValues;
    std::array<std::string, 3> labels;
    Button startButton;
    sf::Text errorText;
    int activeInput = -1;
};
