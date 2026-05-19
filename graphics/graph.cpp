inline void render_phi_graph(sf::RenderWindow& window, double phi)
{
    static std::vector<double> history;
    static const size_t maxHistory = 360;
    const double normalizedPhi = std::remainder(phi, 2.0 * PI);
    if (history.size() >= maxHistory) {
        history.erase(history.begin());
    }
    history.push_back(normalizedPhi);

    const float graphWidth = 340.f;
    const float graphHeight = 180.f;
    const float margin = 12.f;
    const float left = W - graphWidth - margin;
    const float top = H - graphHeight - 70.f;

    sf::RectangleShape background(sf::Vector2f(graphWidth, graphHeight));
    background.setPosition(sf::Vector2f(left, top));
    background.setFillColor(sf::Color(20, 20, 20, 220));
    background.setOutlineColor(sf::Color(180, 180, 180, 180));
    background.setOutlineThickness(1.f);
    window.draw(background);

    const float centerY = top + graphHeight * 0.5f;
    // sf::VertexArray axis(sf::PrimitiveType::Lines, 4);
    // axis[0].position = {left, top};
    // axis[0].color = sf::Color(180, 180, 180, 200);
    // axis[1].position = {left, top + graphHeight};
    // axis[1].color = sf::Color(180, 180, 180, 200);
    // axis[2].position = {left, centerY};
    // axis[2].color = sf::Color(180, 180, 180, 200);
    // axis[3].position = {left + graphWidth, centerY};
    // axis[3].color = sf::Color(180, 180, 180, 200);
    // window.draw(axis);

    // auto makeLabel = [&](const std::string& text, float x, float y) {
    //     sf::Text label(getSliderFont(), text, 12);
    //     label.setFillColor(sf::Color::White);
    //     const auto bounds = label.getLocalBounds();
    //     label.setOrigin(sf::Vector2f(bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f));
    //     label.setPosition(sf::Vector2f(x, y));
    //     window.draw(label);
    // };

    // makeLabel("+π", left + 20.f, top + 10.f);
    // makeLabel("0", left + 20.f, centerY);
    // makeLabel("-π", left + 20.f, top + graphHeight - 10.f);

    if (history.size() >= 2) {
        sf::VertexArray line(sf::PrimitiveType::LineStrip, history.size());
        const float yScale = graphHeight / (2.f * static_cast<float>(PI));
        const float xStep = graphWidth / static_cast<float>(std::max<size_t>(history.size() - 1, 1));

        for (size_t i = 0; i < history.size(); ++i) {
            const float x = left + xStep * static_cast<float>(i);
            const float y = centerY - static_cast<float>(history[i]) * yScale;
            line[i].position = {x, y};
            line[i].color = sf::Color(70, 200, 230, 220);
        }
        window.draw(line);
    }
}
