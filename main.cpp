#include "headers/main.hpp"

int main()
{
    // dialog with start parameters
    if (!dialog.run(initialParams)) {
        return 0;
    }
    
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(W, H)), "Cube simulation", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    sf::ConvexShape rec, rec1;
    sf::RectangleShape a(sf::Vector2f(3,A)),b,c,d; b=a;c=a;d=a;
    init_cube(rec, rec1, a, b, c, d);

    std::vector<Slider> sliders;
    init_slides(sliders);
    double kp = 1.2f * initialParams.t / (initialParams.k * initialParams.l);
    double ki = 2.0f * initialParams.l;
    double kd = 0.5f * initialParams.l;
    sliders[1].setValue(kp);
    sliders[1].setBounds(0.f, 2.f * kp);
    sliders[2].setValue(ki);
    sliders[2].setBounds(0.f, 2.f * ki);
    sliders[3].setValue(kd);
    sliders[3].setBounds(0.f, 2.f * kd);


    while (window.isOpen())
    {
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (event->is<sf::Event::MouseButtonPressed>()) {
                if (const auto* mouseButton = event->getIf<sf::Event::MouseButtonPressed>()) {
                    if (mouseButton->button == sf::Mouse::Button::Left) {
                        sf::Vector2f mousePos(float(mouseButton->position.x), float(mouseButton->position.y));
                        if (startButton.contains(mousePos)) {
                            simulationStarted = true;
                            omega = sliders[0].getValue();
                            activeSlider = -1;
                        } else if (stopButton.contains(mousePos)) {
                            simulationStarted = false;
                            activeSlider = -1;
                        } else if (TogglePID.contains(mousePos)) {
                            PIDEnabled = !PIDEnabled;
                            activeSlider = -1;
                        } else {
                            for (int i = 0; i < static_cast<int>(sliders.size()); ++i) {
                                if (sliders[i].contains(mousePos)) {
                                    activeSlider = i;
                                    sliders[i].setValueFromMouseX(mousePos.x);
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            else if (event->is<sf::Event::MouseButtonReleased>()) {
                if (const auto* mouseButton = event->getIf<sf::Event::MouseButtonReleased>()) {
                    if (mouseButton->button == sf::Mouse::Button::Left)
                        activeSlider = -1;
                }
            }
            else if (event->is<sf::Event::MouseMoved>() && activeSlider >= 0) {
                if (const auto* mouseMove = event->getIf<sf::Event::MouseMoved>()) {
                    sliders[activeSlider].setValueFromMouseX(float(mouseMove->position.x));
                }
            }
            
        }

        if (simulationStarted) {
            phi += omega;
            if(phi > PI) {
                phi -= 2 * PI;
            }
            if(phi < -PI) {
                phi += 2 * PI;
            }
            if(PIDEnabled) {
                P = -sliders[1].getValue() * omega;
                I -= sliders[2].getValue() * omega;
                D = -sliders[3].getValue() * (omega - omegaprev);
                omega += (P + I + D)/60.0f;
                omegaprev = omega;
            }
        }
        window.clear();
        render_cube(phi, window, rec, rec1, a, b, c, d);
        render_slides(window, sliders);
        render_phi_graph(window, phi);
        startButton.draw(window);
        stopButton.draw(window);
        TogglePID.draw(window);
        window.display();
    }

    return 0;
}