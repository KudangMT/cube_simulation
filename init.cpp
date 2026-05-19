#include "headers/init.hpp"
#include <sstream>
#include <stdexcept>

StartDialog::StartDialog():
     font(getDefaultSystemFont()),
    titleText(font, "Calculate simulation parameters", 24),
    descriptionText(font, "Enter three float values for K, T, L.", 16),
    labelText(3, sf::Text(font, "", 18)),
    inputTexts(3, sf::Text(font, "", 18)),
    startButton(100.f, 320.f, 200.f, 40.f, "Calculate parameters"),
    errorText(font, "", 16),
    labels({"K - transmission coefficient", "T - time constant in seconds", "L - delay in seconds"})
{
    titleText.setFillColor(sf::Color::White);
    titleText.setPosition(sf::Vector2f(20.f, 20.f));

    descriptionText.setFillColor(sf::Color(220, 220, 220));
    descriptionText.setPosition(sf::Vector2f(20.f, 60.f));

    errorText.setFillColor(sf::Color::Red);
    errorText.setPosition(sf::Vector2f(20.f, 180.f));

    for (int i = 0; i < 3; ++i) {
        labelText[i].setFont(font);
        labelText[i].setString(labels[i] + ":");
        labelText[i].setCharacterSize(18);
        labelText[i].setFillColor(sf::Color::White);
        labelText[i].setPosition(sf::Vector2f(300.f, 100.f + i * 50.f));

        inputTexts[i].setString(inputValues[i]);
        inputTexts[i].setFillColor(sf::Color::White);

        inputBoxes[i].setSize(sf::Vector2f(260.f, 32.f));
        inputBoxes[i].setPosition(sf::Vector2f(20.f, 100.f + i * 50.f));
        inputBoxes[i].setFillColor(sf::Color(40, 40, 40, 220));
        inputBoxes[i].setOutlineColor(sf::Color(200, 200, 200));
        inputBoxes[i].setOutlineThickness(2.f);

        inputTexts[i].setPosition(inputBoxes[i].getPosition() + sf::Vector2f(8.f, 4.f));
    }
    inputValues[0] = "0.2";
    inputValues[1] = "0.5";
    inputValues[2] = "0.1";
}

bool StartDialog::run(InitParameters& out)
{
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(600, 400)), "Simulation startup", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                return false;
            }

            if (event->is<sf::Event::MouseButtonPressed>()) {
                if (const auto* mouseButton = event->getIf<sf::Event::MouseButtonPressed>()) {
                    if (mouseButton->button == sf::Mouse::Button::Left) {
                        sf::Vector2f mousePos(float(mouseButton->position.x), float(mouseButton->position.y));
                        if (startButton.contains(mousePos)) {
                            if (parseInputs(out)) {
                                window.close();
                                return true;
                            }
                        } else {
                            activeInput = -1;
                            for (int i = 0; i < 3; ++i) {
                                if (inputBoxes[i].getGlobalBounds().contains(mousePos)) {
                                    activeInput = i;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            else if (event->is<sf::Event::TextEntered>()) {
                if (activeInput >= 0) {
                    if (const auto* textEvent = event->getIf<sf::Event::TextEntered>()) {
                        const char32_t unicode = textEvent->unicode;
                        if (unicode == U'\b') {
                            if (!inputValues[activeInput].empty()) {
                                inputValues[activeInput].pop_back();
                            }
                        } else if (isAllowedInput(unicode)) {
                            inputValues[activeInput].push_back(static_cast<char>(unicode));
                        }
                        inputTexts[activeInput].setString(inputValues[activeInput]);
                    }
                }
            }
            else if (event->is<sf::Event::KeyPressed>()) {
                if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>()) {
                    if (keyEvent->code == sf::Keyboard::Key::Enter && activeInput >= 0) {
                        if (parseInputs(out)) {
                            window.close();
                            return true;
                        }
                    }
                }
            }
        }

        window.clear(sf::Color(30, 30, 30));
        draw(window);
        window.display();
    }

    return false;
}

void StartDialog::draw(sf::RenderWindow& window)
{
    window.draw(titleText);
    window.draw(descriptionText);
    for (int i = 0; i < 3; ++i) {
        window.draw(labelText[i]);
        window.draw(inputBoxes[i]);
        window.draw(inputTexts[i]);
    }
    startButton.draw(window);
    window.draw(errorText);
}

bool StartDialog::parseInputs(InitParameters& out)
{
        std::array<float, 3> values;
        for (int i = 0; i < 3; ++i) {
            const std::string& text = inputValues[i];
            if (text.empty()) {
                throw std::invalid_argument("Empty input");
            }
            size_t pos = 0;
            values[i] = std::stof(text, &pos);
            if (pos != text.size()) {
                throw std::invalid_argument("Invalid number");
            }
        }
        out.k = values[0];
        out.t = values[1];
        out.l = values[2];
        return true;
}

bool StartDialog::isAllowedInput(char32_t unicode) const
{
    return (unicode >= U'0' && unicode <= U'9') || unicode == U'.' || unicode == U'-' || unicode == U'+';
}
