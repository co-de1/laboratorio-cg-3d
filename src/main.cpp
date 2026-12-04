#include <SFML/Graphics.hpp>

#include "CoordinateSystem.hpp"
#include "TransformState.hpp"

#include <array>
#include <iomanip>
#include <optional>
#include <sstream>
#include <string>

namespace {

constexpr unsigned int CANVAS_WIDTH = 760;
constexpr unsigned int PANEL_WIDTH = 280;
constexpr unsigned int HEIGHT = 700;

struct Button {
    float x;
    float y;
    float width;
    float height;
    std::string label;
};

bool contains(const Button& button, sf::Vector2i position) {
    return position.x >= static_cast<int>(button.x) &&
           position.x <= static_cast<int>(button.x + button.width) &&
           position.y >= static_cast<int>(button.y) &&
           position.y <= static_cast<int>(button.y + button.height);
}

void drawButton(sf::RenderWindow& window,
                const Button& button,
                bool selected,
                std::optional<sf::Font>& font) {
    sf::RectangleShape shape({button.width, button.height});
    shape.setPosition({button.x, button.y});
    shape.setFillColor(selected
                           ? sf::Color(70, 130, 180)
                           : sf::Color(55, 55, 65));
    shape.setOutlineThickness(1.0f);
    shape.setOutlineColor(sf::Color(120, 120, 130));
    window.draw(shape);

    if (font) {
        sf::Text text(*font, button.label, 13);
        text.setPosition({button.x + 8.0f, button.y + 7.0f});
        text.setFillColor(sf::Color::White);
        window.draw(text);
    }
}

void drawText(sf::RenderWindow& window,
              std::optional<sf::Font>& font,
              const std::string& text,
              float x,
              float y,
              unsigned int size = 14,
              sf::Color color = sf::Color::White) {
    if (!font) {
        return;
    }

    sf::Text sfmlText(*font, text, size);
    sfmlText.setPosition({x, y});
    sfmlText.setFillColor(color);
    window.draw(sfmlText);
}

std::string formatNumber(double value) {
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(2) << value;
    return stream.str();
}

void adjustParameter(TransformState& state, bool increase, bool secondary) {
    const double direction = increase ? 1.0 : -1.0;

    switch (state.selectedType) {
    case TransformType::Translation:
        if (secondary) {
            state.ty += direction;
        } else {
            state.tx += direction;
        }
        break;
    case TransformType::Rotation:
        state.rotationDegrees += direction * 5.0;
        break;
    case TransformType::Scale:
        if (secondary) {
            state.sy += direction * 0.1;
        } else {
            state.sx += direction * 0.1;
        }
        break;
    case TransformType::ReflectionX:
    case TransformType::ReflectionY:
        break;
    case TransformType::Shear:
        if (secondary) {
            state.shy += direction * 0.1;
        } else {
            state.shx += direction * 0.1;
        }
        break;
    }
}

} // namespace

int main() {
    constexpr unsigned int WIDTH = CANVAS_WIDTH + PANEL_WIDTH;

    sf::RenderWindow window(
        sf::VideoMode({WIDTH, HEIGHT}),
        "2D Transform Lab");
    window.setFramerateLimit(60);

    std::optional<sf::Font> font;
    sf::Font loadedFont;
    const std::array<std::string, 3> fontPaths = {{
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/opentype/urw-base35/NimbusSans-Regular.otf",
        "/usr/share/fonts/truetype/freefont/FreeSans.ttf"
    }};

    for (const std::string& fontPath : fontPaths) {
        if (loadedFont.openFromFile(fontPath)) {
            font.emplace(std::move(loadedFont));
            break;
        }
    }

    CoordinateSystem coordinates(
        static_cast<float>(CANVAS_WIDTH),
        static_cast<float>(HEIGHT),
        30.0f);
    TransformState state;

    const std::array<Button, 8> modeButtons = {{
        {770.0f, 45.0f, 95.0f, 32.0f, "Translation"},
        {875.0f, 45.0f, 95.0f, 32.0f, "Rotation"},
        {770.0f, 85.0f, 95.0f, 32.0f, "Scale"},
        {875.0f, 85.0f, 95.0f, 32.0f, "Reflect X"},
        {770.0f, 125.0f, 95.0f, 32.0f, "Reflect Y"},
        {875.0f, 125.0f, 95.0f, 32.0f, "Shear"},
        {770.0f, 165.0f, 95.0f, 32.0f, "Undo"},
        {875.0f, 165.0f, 95.0f, 32.0f, "Reset"}
    }};

    const Button addButton{770.0f, 205.0f, 200.0f, 36.0f, "Aplicar transformacao"};
    const Button minusFirst{770.0f, 260.0f, 95.0f, 32.0f, "- X"};
    const Button plusFirst{875.0f, 260.0f, 95.0f, 32.0f, "+ X"};
    const Button minusSecond{770.0f, 300.0f, 95.0f, 32.0f, "- Y"};
    const Button plusSecond{875.0f, 300.0f, 95.0f, 32.0f, "+ Y"};

    while (window.isOpen()) {
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::Escape ||
                    keyPressed->code == sf::Keyboard::Key::Num0) {
                    state.reset();
                } else if (keyPressed->code == sf::Keyboard::Key::Num1) {
                    state.selectedType = TransformType::Translation;
                } else if (keyPressed->code == sf::Keyboard::Key::Num2) {
                    state.selectedType = TransformType::Rotation;
                } else if (keyPressed->code == sf::Keyboard::Key::Num3) {
                    state.selectedType = TransformType::Scale;
                } else if (keyPressed->code == sf::Keyboard::Key::Num4) {
                    state.selectedType = TransformType::ReflectionX;
                } else if (keyPressed->code == sf::Keyboard::Key::Num5) {
                    state.selectedType = TransformType::ReflectionY;
                } else if (keyPressed->code == sf::Keyboard::Key::Num6) {
                    state.selectedType = TransformType::Shear;
                } else if (keyPressed->code == sf::Keyboard::Key::Enter) {
                    state.addSelectedOperation();
                } else if (keyPressed->code == sf::Keyboard::Key::U) {
                    state.undo();
                } else if (keyPressed->code == sf::Keyboard::Key::Left) {
                    adjustParameter(state, false, false);
                } else if (keyPressed->code == sf::Keyboard::Key::Right) {
                    adjustParameter(state, true, false);
                } else if (keyPressed->code == sf::Keyboard::Key::Down) {
                    adjustParameter(state, false, true);
                } else if (keyPressed->code == sf::Keyboard::Key::Up) {
                    adjustParameter(state, true, true);
                }
            }

            if (const auto* mousePressed =
                    event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePressed->button == sf::Mouse::Button::Left) {
                    sf::Vector2i position = sf::Mouse::getPosition(window);

                    if (contains(modeButtons[0], position)) {
                        state.selectedType = TransformType::Translation;
                    } else if (contains(modeButtons[1], position)) {
                        state.selectedType = TransformType::Rotation;
                    } else if (contains(modeButtons[2], position)) {
                        state.selectedType = TransformType::Scale;
                    } else if (contains(modeButtons[3], position)) {
                        state.selectedType = TransformType::ReflectionX;
                    } else if (contains(modeButtons[4], position)) {
                        state.selectedType = TransformType::ReflectionY;
                    } else if (contains(modeButtons[5], position)) {
                        state.selectedType = TransformType::Shear;
                    } else if (contains(modeButtons[6], position)) {
                        state.undo();
                    } else if (contains(modeButtons[7], position)) {
                        state.reset();
                    } else if (contains(addButton, position)) {
                        state.addSelectedOperation();
                    } else if (contains(minusFirst, position)) {
                        adjustParameter(state, false, false);
                    } else if (contains(plusFirst, position)) {
                        adjustParameter(state, true, false);
                    } else if (contains(minusSecond, position)) {
                        adjustParameter(state, false, true);
                    } else if (contains(plusSecond, position)) {
                        adjustParameter(state, true, true);
                    }
                }
            }
        }

        window.clear(sf::Color(25, 25, 32));

        coordinates.drawGrid(window);

        sf::VertexArray originalLines(sf::PrimitiveType::Lines, 6);
        const auto& original = state.getOriginalVertices();
        for (std::size_t i = 0; i < 3; ++i) {
            const std::size_t next = (i + 1) % 3;
            originalLines[i * 2].position = coordinates.worldToScreen(
                static_cast<float>(original[i][0]),
                static_cast<float>(original[i][1]));
            originalLines[i * 2].color = sf::Color(180, 180, 190);
            originalLines[i * 2 + 1].position = coordinates.worldToScreen(
                static_cast<float>(original[next][0]),
                static_cast<float>(original[next][1]));
            originalLines[i * 2 + 1].color = sf::Color(180, 180, 190);
        }
        window.draw(originalLines);

        std::array<sf::Vertex, 3> transformedTriangle;
        const auto& transformed = state.getTransformedVertices();
        for (std::size_t i = 0; i < transformedTriangle.size(); ++i) {
            transformedTriangle[i].position = coordinates.worldToScreen(
                static_cast<float>(transformed[i][0]),
                static_cast<float>(transformed[i][1]));
            transformedTriangle[i].color = sf::Color(80, 200, 120);
        }
        window.draw(transformedTriangle.data(),
                    transformedTriangle.size(),
                    sf::PrimitiveType::Triangles);

        sf::RectangleShape panel({static_cast<float>(PANEL_WIDTH),
                                  static_cast<float>(HEIGHT)});
        panel.setPosition({static_cast<float>(CANVAS_WIDTH), 0.0f});
        panel.setFillColor(sf::Color(38, 38, 48));
        window.draw(panel);

        drawText(window, font, "2D TRANSFORM LAB", 780.0f, 12.0f, 18);

        for (std::size_t i = 0; i < modeButtons.size(); ++i) {
            bool selected = false;
            if (i == 0) selected = state.selectedType == TransformType::Translation;
            if (i == 1) selected = state.selectedType == TransformType::Rotation;
            if (i == 2) selected = state.selectedType == TransformType::Scale;
            if (i == 3) selected = state.selectedType == TransformType::ReflectionX;
            if (i == 4) selected = state.selectedType == TransformType::ReflectionY;
            if (i == 5) selected = state.selectedType == TransformType::Shear;
            drawButton(window, modeButtons[i], selected, font);
        }
        drawButton(window, addButton, false, font);
        drawButton(window, minusFirst, false, font);
        drawButton(window, plusFirst, false, font);
        drawButton(window, minusSecond, false, font);
        drawButton(window, plusSecond, false, font);

        std::string parameterText;

        switch (state.selectedType) {
        case TransformType::Translation:
            parameterText = "X=" + formatNumber(state.tx) +
                            "  Y=" + formatNumber(state.ty);
            break;
        case TransformType::Rotation:
            parameterText = "Angulo=" + formatNumber(state.rotationDegrees) + " graus";
            break;
        case TransformType::Scale:
            parameterText = "SX=" + formatNumber(state.sx) +
                            "  SY=" + formatNumber(state.sy);
            break;
        case TransformType::ReflectionX:
            parameterText = "Reflexao no eixo X";
            break;
        case TransformType::ReflectionY:
            parameterText = "Reflexao no eixo Y";
            break;
        case TransformType::Shear:
            parameterText = "SHX=" + formatNumber(state.shx) +
                            "  SHY=" + formatNumber(state.shy);
            break;
        }

        drawText(window, font, "Parametros da proxima operacao:",
                 770.0f, 334.0f, 12, sf::Color(190, 190, 200));
        drawText(window, font, parameterText, 770.0f, 350.0f, 14,
                 sf::Color(180, 220, 255));

        drawText(window, font, "Matriz resultante:", 770.0f, 370.0f, 14);
        const Matrix3& result = state.getResult();
        for (int row = 0; row < 3; ++row) {
            std::string rowText;
            for (int column = 0; column < 3; ++column) {
                rowText += (column ? "  " : "") +
                           formatNumber(result.at(row, column));
            }
            drawText(window, font, rowText, 770.0f,
                     392.0f + row * 22.0f, 13);
        }

        drawText(window, font, "Vertices originais:", 770.0f, 465.0f, 14);
        for (std::size_t i = 0; i < original.size(); ++i) {
            std::string text = "P" + std::to_string(i + 1) + ": (" +
                               formatNumber(original[i][0]) + ", " +
                               formatNumber(original[i][1]) + ")";
            drawText(window, font, text, 770.0f,
                     487.0f + static_cast<float>(i) * 20.0f, 13);
        }

        drawText(window, font, "Vertices transformados:", 770.0f, 552.0f, 14);
        for (std::size_t i = 0; i < transformed.size(); ++i) {
            std::string text = "P" + std::to_string(i + 1) + ": (" +
                               formatNumber(transformed[i][0]) + ", " +
                               formatNumber(transformed[i][1]) + ")";
            drawText(window, font, text, 770.0f,
                     574.0f + static_cast<float>(i) * 20.0f, 13,
                     sf::Color(160, 240, 180));
        }

        drawText(window, font,
                 "Teclas: 1-6 selecionar  Enter aplicar",
                 770.0f, 650.0f, 11, sf::Color(190, 190, 200));
        drawText(window, font,
                 "Setas ajustar  U undo  0/Esc reset",
                 770.0f, 670.0f, 11, sf::Color(190, 190, 200));

        window.display();
    }

    return 0;
}
