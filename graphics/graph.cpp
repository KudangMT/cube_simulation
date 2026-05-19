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
