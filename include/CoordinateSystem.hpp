#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

class CoordinateSystem
{
private:
    float width;
    float height;
    float scale;

public:
    CoordinateSystem(float w, float h, float s)
        : width(w), height(h), scale(s) {}

    sf::Vector2f worldToScreen(float x, float y) const
    {
        return {
            width / 2.0f + x * scale,
            height / 2.0f - y * scale};
    }

    void drawGrid(sf::RenderWindow &window) const
    {
        std::vector<sf::Vertex> grid;

        const float maxX = width / (2.0f * scale);
        const float maxY = height / (2.0f * scale);

        // Linhas verticais
        for (int x = -static_cast<int>(maxX);
             x <= static_cast<int>(maxX); ++x)
        {

            sf::Vertex v1;
            v1.position = worldToScreen(x, -maxY);
            v1.color = sf::Color(55, 55, 65);
            grid.push_back(v1);

            sf::Vertex v2;
            v2.position = worldToScreen(x, maxY);
            v2.color = sf::Color(55, 55, 65);
            grid.push_back(v2);
        }

        // Linhas horizontais
        for (int y = -static_cast<int>(maxY);
             y <= static_cast<int>(maxY); ++y)
        {

            sf::Vertex v1;
            v1.position = worldToScreen(-maxX, y);
            v1.color = sf::Color(55, 55, 65);
            grid.push_back(v1);

            sf::Vertex v2;
            v2.position = worldToScreen(maxX, y);
            v2.color = sf::Color(55, 55, 65);
            grid.push_back(v2);
        }

        window.draw(
            grid.data(),
            grid.size(),
            sf::PrimitiveType::Lines);

        // Eixo X
        sf::Vertex axisX[2];

        axisX[0].position = worldToScreen(-maxX, 0);
        axisX[0].color = sf::Color::White;

        axisX[1].position = worldToScreen(maxX, 0);
        axisX[1].color = sf::Color::White;

        window.draw(axisX, 2, sf::PrimitiveType::Lines);

        // Eixo Y
        sf::Vertex axisY[2];

        axisY[0].position = worldToScreen(0, -maxY);
        axisY[0].color = sf::Color::White;

        axisY[1].position = worldToScreen(0, maxY);
        axisY[1].color = sf::Color::White;

        window.draw(axisY, 2, sf::PrimitiveType::Lines);
    }
};