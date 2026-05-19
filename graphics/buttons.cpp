#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <filesystem>
#include <string>

inline const sf::Font& getDefaultSystemFont()
{
    static sf::Font font;
    static bool loaded = false;

    if (!loaded) {
        static const std::array<std::filesystem::path, 3> candidates = {
            std::filesystem::path("C:/Windows/Fonts/SegoeUI.ttf"),
            std::filesystem::path("C:/Windows/Fonts/arial.ttf"),
            std::filesystem::path("C:/Windows/Fonts/Tahoma.ttf")
        };

        for (auto const& path : candidates) {
            if (std::filesystem::exists(path) && font.openFromFile(path)) {
                loaded = true;
                break;
            }
        }

        if (!loaded) {
            throw std::runtime_error("Unable to load a default system font for buttons.");
        }
    }

    return font;
}

class Button
{
public:
    Button(float x, float y, float width, float height, std::string text)
        : label(std::move(text))
        , body(sf::Vector2f(width, height))
        , textLabel(getDefaultSystemFont(), label, 20)
    {
        body.setPosition({x, y});
        body.setFillColor(sf::Color(60, 120, 200, 220));
        body.setOutlineColor(sf::Color(220, 220, 220, 200));
        body.setOutlineThickness(2.f);

        textLabel.setFillColor(sf::Color::White);
        centerText();
    }

    void setPosition(sf::Vector2f pos)
    {
        body.setPosition(pos);
        centerText();
    }

    void setSize(sf::Vector2f size)
    {
        body.setSize(size);
        centerText();
    }

    bool contains(sf::Vector2f point) const
    {
        return body.getGlobalBounds().contains(point);
    }

    void draw(sf::RenderTarget& target) const
    {
        target.draw(body);
        target.draw(textLabel);
    }

    void setText(std::string newText)
    {
        label = std::move(newText);
        textLabel.setString(label);
        centerText();
    }

private:
    void centerText()
    {
        const sf::FloatRect textBounds = textLabel.getLocalBounds();
        const sf::FloatRect bodyBounds = body.getGlobalBounds();

        textLabel.setOrigin(sf::Vector2f(
            textBounds.position.x + textBounds.size.x / 2.f,
            textBounds.position.y + textBounds.size.y / 2.f
        ));
        textLabel.setPosition(sf::Vector2f(
            bodyBounds.position.x + bodyBounds.size.x / 2.f,
            bodyBounds.position.y + bodyBounds.size.y / 2.f
        ));
    }

private:
    std::string label;
    sf::RectangleShape body;
    sf::Text textLabel;
};