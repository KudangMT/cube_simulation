#pragma once

#include "../consts.hpp"
#include <SFML/Graphics.hpp>
#include <array>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>
#include <algorithm>

class Cube
{
    sf::ConvexShape A,B,C,D,E,F;

public:
    Cube(double X,double Y,double Z)
    {
        {A.setPointCount(4);
         B.setPointCount(4);
         C.setPointCount(4);
         D.setPointCount(4);
         E.setPointCount(4);
         F.setPointCount(4);}
    }
};

void init_cube(sf::ConvexShape& rec, sf::ConvexShape& rec1, sf::RectangleShape& a, sf::RectangleShape& b, sf::RectangleShape& c, sf::RectangleShape& d)
{
    rec.setPointCount(4); rec1.setPointCount(4); 
    rec.setFillColor(sf::Color(150,150,150,255));
    rec.setPoint(0,sf::Vector2f(x-A/2,y-A/2));
    rec.setPoint(1,sf::Vector2f(x-A/2,y+A/2));
    rec.setPoint(2,sf::Vector2f(x+A/2,y+A/2));
    rec.setPoint(3,sf::Vector2f(x+A/2,y-A/2));

    // sides
    a.setFillColor(sf::Color(100,100,100,255));
    b.setFillColor(sf::Color(100,100,100,255));
    c.setFillColor(sf::Color(100,100,100,255));
    d.setFillColor(sf::Color(100,100,100,255));
}

void render_cube(double phi, sf::RenderWindow& window, sf::ConvexShape& rec, sf::ConvexShape& rec1, sf::RectangleShape& a, sf::RectangleShape& b, sf::RectangleShape& c, sf::RectangleShape& d)
{

        // theta += (int(phi * 100) % 5 - 2)/1000.f; // change pitch angle over time
        // if(theta < 0.1) theta = 0.1; // limit pitch angle to avoid extreme distortion
        // if(theta > 0.9) theta = 0.9;
        // theta += 0.01f - 0.02f * dir;
        // if(theta > 1.2f || theta < 0.8f) dir = dir^1; //
        double theta = 0.4f;

    // compute four corner positions
        float px1 = float(x + r * std::cos(phi));
        float py1 = float(y + theta * r * std::sin(phi));
        float px2 = float(x + r * std::sin(phi));
        float py2 = float(y - theta * r * std::cos(phi));
        float px3 = float(x - r * std::cos(phi));
        float py3 = float(y - theta * r * std::sin(phi));
        float px4 = float(x - r * std::sin(phi));
        float py4 = float(y + theta * r * std::cos(phi));

        // lower edge
        rec1.setPoint(0, sf::Vector2f(px1, py1 + A));
        rec1.setPoint(1, sf::Vector2f(px2, py2 + A));
        rec1.setPoint(2, sf::Vector2f(px3, py3 + A));
        rec1.setPoint(3, sf::Vector2f(px4, py4 + A));

        // side edges
        a.setPosition(sf::Vector2f(px1, py1));
        b.setPosition(sf::Vector2f(px2, py2));
        c.setPosition(sf::Vector2f(px3, py3));
        d.setPosition(sf::Vector2f(px4, py4));

        // upper edge
        rec.setPoint(0, sf::Vector2f(px1, py1));
        rec.setPoint(1, sf::Vector2f(px2, py2));
        rec.setPoint(2, sf::Vector2f(px3, py3));
        rec.setPoint(3, sf::Vector2f(px4, py4));

        window.draw(rec1);
        window.draw(a);
        window.draw(b);
        window.draw(c);
        window.draw(d);
        window.draw(rec);
}