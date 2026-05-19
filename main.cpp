#include <SFML/Graphics.hpp>
#include <Eigen/Dense>
#include <cmath>
#include <vector>
#include <iostream>

const int W=1000, H=1000;
const int A = 200;
int x =W/2, y =H/2;
double r=1.41421*A/2;


class Plane
{
    sf::ConvexShape CS;
    double alpha,beta,gamma;
public:
Plane(double X, double Y)
{
    CS.setPointCount(4);
    CS.setPoint(0,sf::Vector2f(x+X,y+Y));
    CS.setPoint(1,sf::Vector2f(x+X,y+Y));
    CS.setPoint(2,sf::Vector2f(x+X,y+Y));
    CS.setPoint(3,sf::Vector2f(x+X,y+Y));
}
};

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


int main()
{


    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(W, H)), "cube");
    window.setFramerateLimit(60);

    sf::ConvexShape rec,rec1; rec.setPointCount(4); rec1.setPointCount(4); //rec1.setFillColor(sf::Color(150,150,150,255));
    rec.setPoint(0,sf::Vector2f(x-A/2,y-A/2));
    rec.setPoint(1,sf::Vector2f(x-A/2,y+A/2));
    rec.setPoint(2,sf::Vector2f(x+A/2,y+A/2));
    rec.setPoint(3,sf::Vector2f(x+A/2,y-A/2));

    sf::RectangleShape a(sf::Vector2f(3,A+100)),b,c,d;
    b=a;c=a;d=a;


    double k = 1;
    while (window.isOpen())
    {
        k += 0.01;

        // compute four corner positions
        float px1 = float(x + r * std::cos(k));
        float py1 = float(y + r * std::sin(k));
        float px2 = float(x + r * std::sin(k));
        float py2 = float(y - r * std::cos(k));
        float px3 = float(x - r * std::cos(k));
        float py3 = float(y - r * std::sin(k));
        float px4 = float(x - r * std::sin(k));
        float py4 = float(y + r * std::cos(k));

        rec.setPoint(0, sf::Vector2f(px1, py1));
        rec.setPoint(1, sf::Vector2f(px2, py2));
        rec.setPoint(2, sf::Vector2f(px3, py3));
        rec.setPoint(3, sf::Vector2f(px4, py4));

        a.setPosition(sf::Vector2f(px1, py1));
        b.setPosition(sf::Vector2f(px2, py2));
        c.setPosition(sf::Vector2f(px3, py3));
        d.setPosition(sf::Vector2f(px4, py4));

        rec1.setPoint(0, sf::Vector2f(px1, py1 + A));
        rec1.setPoint(1, sf::Vector2f(px2, py2 + A));
        rec1.setPoint(2, sf::Vector2f(px3, py3 + A));
        rec1.setPoint(3, sf::Vector2f(px4, py4 + A));

        // SFML 3.x event API: pollEvent returns std::optional<sf::Event>
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear();
        window.draw(rec);
        window.draw(rec1);
        window.draw(a);
        window.draw(b);
        window.draw(c);
        window.draw(d);
        window.display();
    }

    return 0;
}





// int main() {
    // // Create SFML window
    // sf::RenderWindow window(sf::VideoMode(sf::Vector2u(400, 400)), "SFML + dfggdfEigen Demo");
    // window.setFramerateLimit(10);

    // // Use Eigen for calculations
    // Eigen::Vector2f center(200.f, 200.f);  // Window center

    // // Create shape (circle)
    // sf::CircleShape shape(50.f);
    // shape.setFillColor(sf::Color::Green);
    // shape.setPosition(sf::Vector2f(center.x() - 50, center.y() - 50));

    // // Create vertices for axes
    // sf::VertexArray axes(sf::PrimitiveType::Lines, 4);

    // // X-axis (use Eigen for position calculations)
    // Eigen::Vector2f x_start = center + Eigen::Vector2f(-150.f, 0.f);
    // Eigen::Vector2f x_end = center + Eigen::Vector2f(150.f, 0.f);
    // axes[0].position = sf::Vector2f(x_start.x(), x_start.y());
    // axes[0].color = sf::Color::Red;
    // axes[1].position = sf::Vector2f(x_end.x(), x_end.y());
    // axes[1].color = sf::Color::Red;

    // // Y-axis
    // Eigen::Vector2f y_start = center + Eigen::Vector2f(0.f, -150.f);
    // Eigen::Vector2f y_end = center + Eigen::Vector2f(0.f, 150.f);
    // axes[2].position = sf::Vector2f(y_start.x(), y_start.y());
    // axes[2].color = sf::Color::Blue;
    // axes[3].position = sf::Vector2f(y_end.x(), y_end.y());
    // axes[3].color = sf::Color::Blue;

    // // Rotation matrix from Eigen
    // float angle = 0.f;

    // while (window.isOpen()) {
    //     // Handle events using SFML 3.x API
    //     while (const std::optional event = window.pollEvent()) {
    //         if (event->is<sf::Event::Closed>()) {
    //             window.close();
    //         }
    //     }

    //     // Rotation using Eigen
    //     angle += 0.02f;
    //     Eigen::Matrix2f rotation;
    //     rotation << std::cos(angle), -std::sin(angle),
    //                 std::sin(angle), std::cos(angle);

    //     // Rotate point on ellipse
    //     Eigen::Vector2f point(100.f * std::cos(angle * 3),
    //                           50.f * std::sin(angle * 3));
    //     Eigen::Vector2f rotated_point = rotation * point;

    //     shape.setPosition(sf::Vector2f(
    //         center.x() + rotated_point.x() - 25,
    //         center.y() + rotated_point.y() - 25
    //     ));

    //     window.clear();
    //     window.draw(axes);
    //     window.draw(shape);
    //     window.display();
    // }

//     return 0;
// }
