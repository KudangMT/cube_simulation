#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <filesystem>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>

inline const sf::Font& getSliderFont()
{
    static sf::Font font;
    (void)font.openFromFile("C:/Windows/Fonts/SegoeUI.ttf");
    return font;
}

inline std::string formatFloat(float value, int precision = 2)
{
    std::ostringstream out;
    out << std::fixed << std::setprecision(precision) << value;
    return out.str();
}

constexpr double PI = 3.14159265358979323846;

class Slider
{
private:
    std::string label;
    std::string minLabel;
    std::string maxLabel;
    float minValue;
    float maxValue;
    float value;
    sf::Vector2f position;
    sf::RectangleShape track;
    sf::RectangleShape fill;
    sf::CircleShape thumb;
    sf::Text titleText;
    sf::Text minValueText;
    sf::Text maxValueText;
    sf::Text currentValueText;

public:
    Slider(float x,
           float y,
           float width,
           float height,
           std::string labelText,
           std::string minText,
           std::string maxText,
           float minValue,
           float maxValue,
           float initialValue): label(std::move(labelText)),
         minLabel(std::move(minText)),
         maxLabel(std::move(maxText)),
         minValue(minValue),
         maxValue(maxValue),
         value(initialValue),
         track(sf::Vector2f(width, height)),
         fill(sf::Vector2f(0.f, height)),
         thumb(height * 0.7f),
         titleText(getSliderFont(), label, 16),
         minValueText(getSliderFont(), minLabel, 14),
         maxValueText(getSliderFont(), maxLabel, 14),
         currentValueText(getSliderFont(), formatFloat(initialValue), 14)
    {
        track.setFillColor(sf::Color(80, 80, 80, 220));
        track.setOutlineThickness(1.f);
        track.setOutlineColor(sf::Color(220, 220, 220, 160));

        fill.setFillColor(sf::Color(70, 170, 240, 220));

        thumb.setFillColor(sf::Color(220, 220, 220, 255));
        thumb.setOrigin(sf::Vector2f(thumb.getRadius(), thumb.getRadius()));
        thumb.setOutlineColor(sf::Color(180, 180, 180, 220));
        thumb.setOutlineThickness(1.f);

        titleText.setFillColor(sf::Color::White);
        minValueText.setFillColor(sf::Color::White);
        maxValueText.setFillColor(sf::Color::White);
        currentValueText.setFillColor(sf::Color::White);

        setPosition(sf::Vector2f(x, y));
    }

    void setPosition(sf::Vector2f pos)
    {
        position = pos;
        track.setPosition(pos);
        fill.setPosition(pos);
        updateVisual();

        titleText.setPosition(sf::Vector2f(pos.x, pos.y - 30.f));
        minValueText.setPosition(sf::Vector2f(pos.x, pos.y + track.getSize().y + 6.f));

        const auto maxBounds = maxValueText.getLocalBounds();
        maxValueText.setOrigin(sf::Vector2f(maxBounds.size.x, 0.f));
        maxValueText.setPosition(sf::Vector2f(pos.x + track.getSize().x, pos.y + track.getSize().y + 6.f));

        const auto currentBounds = currentValueText.getLocalBounds();
        currentValueText.setOrigin(sf::Vector2f(0.f, currentBounds.position.y + currentBounds.size.y / 2.f));
        currentValueText.setPosition(sf::Vector2f(pos.x + track.getSize().x + 12.f, pos.y + track.getSize().y * 0.5f));
    }

    void setValue(float newValue)
    {
        value = std::clamp(newValue, minValue, maxValue);
        updateVisual();
    }

    void setValueFromMouseX(float mouseX)
    {
        const float left = track.getPosition().x;
        const float right = left + track.getSize().x;
        const float clampedX = std::clamp(mouseX, left, right);
        const float ratio = (clampedX - left) / track.getSize().x;
        setValue(minValue + ratio * (maxValue - minValue));
    }

    bool contains(sf::Vector2f point) const
    {
        return track.getGlobalBounds().contains(point) || thumb.getGlobalBounds().contains(point);
    }

    float getValue() const
    {
        return value;
    }

    void setBounds(float minVal, float maxVal)
    {
        minValue = minVal;
        maxValue = maxVal;
        minLabel = formatFloat(minVal, 2);
        maxLabel = formatFloat(maxVal, 2);
        minValueText = sf::Text(getSliderFont(), minLabel, 14);
        maxValueText = sf::Text(getSliderFont(), maxLabel, 14);
        minValueText.setFillColor(sf::Color::White);
        maxValueText.setFillColor(sf::Color::White);
        setPosition(position);
        setValue(value); // Re-clamp the current value and update visuals
    }

    void draw(sf::RenderTarget& target) const
    {
        target.draw(track);
        target.draw(fill);
        target.draw(thumb);
        target.draw(titleText);
        target.draw(minValueText);
        target.draw(maxValueText);
        target.draw(currentValueText);
    }

private:
    void updateVisual()
    {
        const float width = track.getSize().x;
        const float ratio = (value - minValue) / (maxValue - minValue);
        fill.setSize(sf::Vector2f(width * std::clamp(ratio, 0.f, 1.f), track.getSize().y));

        const sf::Vector2f trackPos = track.getPosition();
        const float thumbX = trackPos.x + std::clamp(ratio, 0.f, 1.f) * width;
        thumb.setPosition(sf::Vector2f(thumbX, trackPos.y + track.getSize().y * 0.5f));

        currentValueText.setString(formatFloat(value, 2));
        const auto currentBounds = currentValueText.getLocalBounds();
        currentValueText.setOrigin(sf::Vector2f(0.f, currentBounds.position.y + currentBounds.size.y / 2.f));
        currentValueText.setPosition(sf::Vector2f(trackPos.x + width + 12.f, trackPos.y + track.getSize().y * 0.5f));
    }
};

inline void render_slides(sf::RenderWindow& window, const std::vector<Slider>& sliders)
{
    for (auto const& slider : sliders) {
        slider.draw(window);
    }
}

inline void init_slides(std::vector<Slider>& sliders)
{ 
    // x y width height label minLabel maxLabel minValue maxValue initialValue
    sliders.emplace_back(20.f, 40.f, 270.f, 14.f, "Speed", "0.00", "0.20", 0.0f, 0.2f, 0.f);
    sliders.emplace_back(20.f, 140.f, 270.f, 14.f, "Kp", "-1.0", "1.0", -1.f, 1.f, 0.f);
    sliders.emplace_back(20.f, 240.f, 270.f, 14.f, "Ki", "-1.0", "1.0", -1.f, 1.f, 0.f);
    sliders.emplace_back(20.f, 340.f, 270.f, 14.f, "Kd", "-1.0", "1.0", -1.f, 1.f, 0.f);
}