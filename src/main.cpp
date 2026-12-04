
#include <glad/gl.h>

#include <SFML/Window.hpp>
#include <SFML/Window/Context.hpp>

#include "TransformState.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>

namespace
{

    constexpr unsigned int CANVAS_WIDTH = 760;
    constexpr unsigned int PANEL_WIDTH = 280;
    constexpr unsigned int HEIGHT = 700;
    constexpr unsigned int WIDTH = CANVAS_WIDTH + PANEL_WIDTH;

    struct Vertex
    {
        float x, y;
        float r, g, b;
    };

    struct Button
    {
        float x, y, width, height;
        std::string label;
    };

    std::vector<Vertex> vertices;

    void addVertex(float x, float y, float r, float g, float b)
    {
        vertices.push_back({x, y, r, g, b});
    }

    void rectangle(float x, float y, float w, float h,
                   float r, float g, float b)
    {
        addVertex(x, y, r, g, b);
        addVertex(x + w, y, r, g, b);
        addVertex(x + w, y + h, r, g, b);

        addVertex(x, y, r, g, b);
        addVertex(x + w, y + h, r, g, b);
        addVertex(x, y + h, r, g, b);
    }

    void line(float x1, float y1, float x2, float y2,
              float thickness, float r, float g, float b)
    {
        const float dx = x2 - x1;
        const float dy = y2 - y1;
        const float length = std::sqrt(dx * dx + dy * dy);

        if (length == 0.0f)
            return;

        const float ox = -dy / length * thickness / 2.0f;
        const float oy = dx / length * thickness / 2.0f;

        addVertex(x1 + ox, y1 + oy, r, g, b);
        addVertex(x2 + ox, y2 + oy, r, g, b);
        addVertex(x2 - ox, y2 - oy, r, g, b);

        addVertex(x1 + ox, y1 + oy, r, g, b);
        addVertex(x2 - ox, y2 - oy, r, g, b);
        addVertex(x1 - ox, y1 - oy, r, g, b);
    }

    std::array<std::uint8_t, 7> glyph(char c)
    {
        switch (static_cast<char>(std::toupper(
            static_cast<unsigned char>(c))))
        {

        case 'A':
            return {14, 17, 17, 31, 17, 17, 17};
        case 'B':
            return {30, 17, 17, 30, 17, 17, 30};
        case 'C':
            return {14, 17, 16, 16, 16, 17, 14};
        case 'D':
            return {30, 17, 17, 17, 17, 17, 30};
        case 'E':
            return {31, 16, 16, 30, 16, 16, 31};
        case 'F':
            return {31, 16, 16, 30, 16, 16, 16};
        case 'G':
            return {14, 17, 16, 23, 17, 17, 15};
        case 'H':
            return {17, 17, 17, 31, 17, 17, 17};
        case 'I':
            return {14, 4, 4, 4, 4, 4, 14};
        case 'J':
            return {7, 2, 2, 2, 18, 18, 12};
        case 'K':
            return {17, 18, 20, 24, 20, 18, 17};
        case 'L':
            return {16, 16, 16, 16, 16, 16, 31};
        case 'M':
            return {17, 27, 21, 21, 17, 17, 17};
        case 'N':
            return {17, 25, 21, 19, 17, 17, 17};
        case 'O':
            return {14, 17, 17, 17, 17, 17, 14};
        case 'P':
            return {30, 17, 17, 30, 16, 16, 16};
        case 'Q':
            return {14, 17, 17, 17, 21, 18, 13};
        case 'R':
            return {30, 17, 17, 30, 20, 18, 17};
        case 'S':
            return {15, 16, 16, 14, 1, 1, 30};
        case 'T':
            return {31, 4, 4, 4, 4, 4, 4};
        case 'U':
            return {17, 17, 17, 17, 17, 17, 14};
        case 'V':
            return {17, 17, 17, 17, 17, 10, 4};
        case 'W':
            return {17, 17, 17, 21, 21, 21, 10};
        case 'X':
            return {17, 17, 10, 4, 10, 17, 17};
        case 'Y':
            return {17, 17, 10, 4, 4, 4, 4};
        case 'Z':
            return {31, 1, 2, 4, 8, 16, 31};

        case '0':
            return {14, 17, 19, 21, 25, 17, 14};
        case '1':
            return {4, 12, 4, 4, 4, 4, 14};
        case '2':
            return {14, 17, 1, 2, 4, 8, 31};
        case '3':
            return {30, 1, 1, 14, 1, 1, 30};
        case '4':
            return {2, 6, 10, 18, 31, 2, 2};
        case '5':
            return {31, 16, 16, 30, 1, 1, 30};
        case '6':
            return {14, 16, 16, 30, 17, 17, 14};
        case '7':
            return {31, 1, 2, 4, 8, 8, 8};
        case '8':
            return {14, 17, 17, 14, 17, 17, 14};
        case '9':
            return {14, 17, 17, 15, 1, 1, 14};

        case '-':
            return {0, 0, 0, 31, 0, 0, 0};
        case '+':
            return {0, 4, 4, 31, 4, 4, 0};
        case '.':
            return {0, 0, 0, 0, 0, 12, 12};
        case ',':
            return {0, 0, 0, 0, 4, 4, 8};
        case ':':
            return {0, 12, 12, 0, 12, 12, 0};
        case '/':
            return {1, 2, 2, 4, 8, 8, 16};
        case '(':
            return {2, 4, 8, 8, 8, 4, 2};
        case ')':
            return {8, 4, 2, 2, 2, 4, 8};
        case '=':
            return {0, 0, 31, 0, 31, 0, 0};
        case '_':
            return {0, 0, 0, 0, 0, 0, 31};
        case ' ':
            return {0, 0, 0, 0, 0, 0, 0};
        default:
            return {31, 17, 2, 4, 4, 0, 4};
        }
    }

    void drawText(const std::string &text, float x, float y,
                  unsigned int size, float r, float g, float b)
    {
        const float pixel = std::max(1.0f, size / 7.0f);

        float cursor = x;

        for (char c : text)
        {
            const auto bitmap = glyph(c);

            for (int row = 0; row < 7; ++row)
            {
                for (int col = 0; col < 5; ++col)
                {
                    if (bitmap[row] & (1 << (4 - col)))
                    {
                        rectangle(
                            cursor + col * pixel,
                            y + row * pixel,
                            pixel,
                            pixel,
                            r, g, b);
                    }
                }
            }

            cursor += 6.0f * pixel;
        }
    }

    std::string formatNumber(double value)
    {
        std::ostringstream stream;
        stream << std::fixed << std::setprecision(2) << value;
        return stream.str();
    }

    bool contains(const Button &button, sf::Vector2i position)
    {
        return position.x >= button.x &&
               position.x <= button.x + button.width &&
               position.y >= button.y &&
               position.y <= button.y + button.height;
    }

    void adjustParameter(TransformState &state,
                         bool increase, bool secondary)
    {
        const double direction = increase ? 1.0 : -1.0;

        switch (state.selectedType)
        {
        case TransformType::Translation:
            if (secondary)
                state.ty += direction;
            else
                state.tx += direction;
            break;

        case TransformType::Rotation:
            state.rotationDegrees += direction * 5.0;
            break;

        case TransformType::Scale:
            if (secondary)
                state.sy += direction * 0.1;
            else
                state.sx += direction * 0.1;
            break;

        case TransformType::Shear:
            if (secondary)
                state.shy += direction * 0.1;
            else
                state.shx += direction * 0.1;
            break;

        case TransformType::ReflectionX:
        case TransformType::ReflectionY:
            break;
        }
    }

    GLuint compileShader(GLenum type, const char *source)
    {
        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        GLint success = GL_FALSE;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

        if (!success)
        {
            GLint length = 0;
            glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);

            std::string log(length, '\0');
            glGetShaderInfoLog(shader, length, nullptr, log.data());

            std::cerr << "Erro no shader:\n"
                      << log << '\n';
            glDeleteShader(shader);
            return 0;
        }

        return shader;
    }

    GLuint createProgram()
    {
        const char *vertexSource = R"(
        #version 330 core

        layout(location = 0) in vec2 aPosition;
        layout(location = 1) in vec3 aColor;

        uniform vec2 uViewport;

        out vec3 vertexColor;

        void main() {
            float x = (aPosition.x / uViewport.x) * 2.0 - 1.0;
            float y = 1.0 - (aPosition.y / uViewport.y) * 2.0;

            gl_Position = vec4(x, y, 0.0, 1.0);
            vertexColor = aColor;
        }
    )";

        const char *fragmentSource = R"(
        #version 330 core

        in vec3 vertexColor;
        out vec4 FragColor;

        void main() {
            FragColor = vec4(vertexColor, 1.0);
        }
    )";

        GLuint vertex = compileShader(GL_VERTEX_SHADER, vertexSource);
        GLuint fragment = compileShader(GL_FRAGMENT_SHADER, fragmentSource);

        if (!vertex || !fragment)
            return 0;

        GLuint program = glCreateProgram();
        glAttachShader(program, vertex);
        glAttachShader(program, fragment);
        glLinkProgram(program);

        GLint success = GL_FALSE;
        glGetProgramiv(program, GL_LINK_STATUS, &success);

        if (!success)
        {
            GLint length = 0;
            glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);

            std::string log(length, '\0');
            glGetProgramInfoLog(program, length, nullptr, log.data());

            std::cerr << "Erro ao vincular programa:\n"
                      << log << '\n';
            glDeleteProgram(program);
            program = 0;
        }

        glDeleteShader(vertex);
        glDeleteShader(fragment);

        return program;
    }

    void drawButton(const Button &button, bool selected)
    {
        const float r = selected ? 0.27f : 0.22f;
        const float g = selected ? 0.51f : 0.22f;
        const float b = selected ? 0.71f : 0.27f;

        rectangle(button.x, button.y, button.width, button.height,
                  r, g, b);

        line(button.x, button.y, button.x + button.width, button.y,
             1.0f, 0.47f, 0.47f, 0.51f);
        line(button.x, button.y + button.height,
             button.x + button.width, button.y + button.height,
             1.0f, 0.47f, 0.47f, 0.51f);

        drawText(button.label, button.x + 8, button.y + 8,
                 13, 1.0f, 1.0f, 1.0f);
    }

    void drawWorldToScreenLine(float x1, float y1,
                               float x2, float y2,
                               float thickness,
                               float r, float g, float b)
    {
        const float sx1 = CANVAS_WIDTH / 2.0f + x1 * 30.0f;
        const float sy1 = HEIGHT / 2.0f - y1 * 30.0f;
        const float sx2 = CANVAS_WIDTH / 2.0f + x2 * 30.0f;
        const float sy2 = HEIGHT / 2.0f - y2 * 30.0f;

        line(sx1, sy1, sx2, sy2, thickness, r, g, b);
    }

    void drawTriangleOutline(
        const std::array<std::array<double, 3>, 3> &points,
        float r, float g, float b)
    {

        for (std::size_t i = 0; i < 3; ++i)
        {
            const std::size_t next = (i + 1) % 3;

            drawWorldToScreenLine(
                static_cast<float>(points[i][0]),
                static_cast<float>(points[i][1]),
                static_cast<float>(points[next][0]),
                static_cast<float>(points[next][1]),
                2.0f, r, g, b);
        }
    }

    void drawTriangle(
        const std::array<std::array<double, 3>, 3> &points,
        float r, float g, float b)
    {

        for (const auto &point : points)
        {
            addVertex(
                CANVAS_WIDTH / 2.0f + static_cast<float>(point[0]) * 30.0f,
                HEIGHT / 2.0f - static_cast<float>(point[1]) * 30.0f,
                r, g, b);
        }
    }

    void drawGrid()
    {
        constexpr float maxX = 12.0f;
        constexpr float maxY = 11.0f;

        for (int x = -static_cast<int>(maxX);
             x <= static_cast<int>(maxX); ++x)
        {
            drawWorldToScreenLine(
                static_cast<float>(x), -maxY,
                static_cast<float>(x), maxY,
                1.0f, 0.216f, 0.216f, 0.255f);
        }

        for (int y = -static_cast<int>(maxY);
             y <= static_cast<int>(maxY); ++y)
        {
            drawWorldToScreenLine(
                -maxX, static_cast<float>(y),
                maxX, static_cast<float>(y),
                1.0f, 0.216f, 0.216f, 0.255f);
        }

        drawWorldToScreenLine(-maxX, 0, maxX, 0,
                              2.0f, 1, 1, 1);
        drawWorldToScreenLine(0, -maxY, 0, maxY,
                              2.0f, 1, 1, 1);
    }

    void renderInterface(TransformState &state,
                         const std::array<Button, 8> &modeButtons,
                         const Button &addButton,
                         const Button &minusFirst,
                         const Button &plusFirst,
                         const Button &minusSecond,
                         const Button &plusSecond)
    {
        vertices.clear();

        // Fundo e grade.
        rectangle(0, 0, WIDTH, HEIGHT, 0.098f, 0.098f, 0.125f);
        drawGrid();

        const auto &original = state.getOriginalVertices();
        const auto &transformed = state.getTransformedVertices();

        // Triângulo original e transformado.
        drawTriangleOutline(original, 0.70f, 0.70f, 0.75f);
        drawTriangle(transformed, 0.31f, 0.78f, 0.47f);
        drawTriangleOutline(transformed, 0.31f, 0.90f, 0.55f);

        // Painel lateral.
        rectangle(CANVAS_WIDTH, 0, PANEL_WIDTH, HEIGHT,
                  0.149f, 0.149f, 0.188f);

        drawText("2D TRANSFORM LAB", 780, 12, 18,
                 1, 1, 1);

        for (std::size_t i = 0; i < modeButtons.size(); ++i)
        {
            bool selected = false;

            if (i == 0)
                selected = state.selectedType == TransformType::Translation;
            if (i == 1)
                selected = state.selectedType == TransformType::Rotation;
            if (i == 2)
                selected = state.selectedType == TransformType::Scale;
            if (i == 3)
                selected = state.selectedType == TransformType::ReflectionX;
            if (i == 4)
                selected = state.selectedType == TransformType::ReflectionY;
            if (i == 5)
                selected = state.selectedType == TransformType::Shear;

            drawButton(modeButtons[i], selected);
        }

        drawButton(addButton, false);
        drawButton(minusFirst, false);
        drawButton(plusFirst, false);
        drawButton(minusSecond, false);
        drawButton(plusSecond, false);

        std::string parameterText;

        switch (state.selectedType)
        {
        case TransformType::Translation:
            parameterText = "X=" + formatNumber(state.tx) +
                            "  Y=" + formatNumber(state.ty);
            break;

        case TransformType::Rotation:
            parameterText = "ANGLE=" + formatNumber(state.rotationDegrees) + " DEG";
            break;

        case TransformType::Scale:
            parameterText = "SX=" + formatNumber(state.sx) +
                            "  SY=" + formatNumber(state.sy);
            break;

        case TransformType::ReflectionX:
            parameterText = "REFLECTION X";
            break;

        case TransformType::ReflectionY:
            parameterText = "REFLECTION Y";
            break;

        case TransformType::Shear:
            parameterText = "SHX=" + formatNumber(state.shx) +
                            "  SHY=" + formatNumber(state.shy);
            break;
        }

        drawText("NEXT OPERATION:", 770, 334, 12,
                 0.75f, 0.75f, 0.78f);
        drawText(parameterText, 770, 350, 14,
                 0.70f, 0.86f, 1.0f);

        drawText("RESULT MATRIX:", 770, 370, 14, 1, 1, 1);

        const Matrix3 &result = state.getResult();

        for (int row = 0; row < 3; ++row)
        {
            std::string rowText;

            for (int column = 0; column < 3; ++column)
            {
                if (column)
                    rowText += "  ";
                rowText += formatNumber(result.at(row, column));
            }

            drawText(rowText, 770, 392 + row * 22,
                     13, 1, 1, 1);
        }

        drawText("ORIGINAL VERTICES:", 770, 465, 14, 1, 1, 1);

        for (std::size_t i = 0; i < original.size(); ++i)
        {
            std::string text = "P" + std::to_string(i + 1) + ": (" +
                               formatNumber(original[i][0]) + ", " +
                               formatNumber(original[i][1]) + ")";

            drawText(text, 770, 487 + static_cast<float>(i) * 20,
                     13, 1, 1, 1);
        }

        drawText("TRANSFORMED VERTICES:", 770, 552,
                 14, 1, 1, 1);

        for (std::size_t i = 0; i < transformed.size(); ++i)
        {
            std::string text = "P" + std::to_string(i + 1) + ": (" +
                               formatNumber(transformed[i][0]) + ", " +
                               formatNumber(transformed[i][1]) + ")";

            drawText(text, 770, 574 + static_cast<float>(i) * 20,
                     13, 0.63f, 0.94f, 0.70f);
        }

        drawText("1-6 SELECT  ENTER APPLY", 770, 650,
                 11, 0.75f, 0.75f, 0.78f);
        drawText("ARROWS ADJUST  U UNDO", 770, 670,
                 11, 0.75f, 0.75f, 0.78f);
    }

} // namespace

int main()
{
    sf::ContextSettings settings;
    settings.majorVersion = 3;
    settings.minorVersion = 3;
    settings.attributeFlags = sf::ContextSettings::Core;

    sf::Window window(
        sf::VideoMode({WIDTH, HEIGHT}),
        "2D Transform Lab - OpenGL",
        sf::Style::Default,
        sf::State::Windowed,
        settings);

    window.setVerticalSyncEnabled(true);

    if (!window.setActive(true))
    {
        std::cerr << "Nao foi possivel ativar o contexto OpenGL.\n";
        return -1;
    }

    if (!gladLoadGL(
            [](const char *name) -> GLADapiproc
            {
                return reinterpret_cast<GLADapiproc>(
                    sf::Context::getFunction(name));
            }))
    {
        std::cerr << "Falha ao inicializar GLAD.\n";
        return -1;
    }

    GLuint program = createProgram();

    if (!program)
        return -1;

    GLuint VAO = 0;
    GLuint VBO = 0;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(
        0, 2, GL_FLOAT, GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void *>(0));
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex),
        reinterpret_cast<void *>(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    const GLint viewportLocation =
        glGetUniformLocation(program, "uViewport");

    TransformState state;

    const std::array<Button, 8> modeButtons = {{{770, 45, 95, 32, "TRANSLATE"},
                                                {875, 45, 95, 32, "ROTATE"},
                                                {770, 85, 95, 32, "SCALE"},
                                                {875, 85, 95, 32, "REFLECT X"},
                                                {770, 125, 95, 32, "REFLECT Y"},
                                                {875, 125, 95, 32, "SHEAR"},
                                                {770, 165, 95, 32, "UNDO"},
                                                {875, 165, 95, 32, "RESET"}}};

    const Button addButton{770, 205, 200, 36, "APPLY TRANSFORM"};
    const Button minusFirst{770, 260, 95, 32, "- X"};
    const Button plusFirst{875, 260, 95, 32, "+ X"};
    const Button minusSecond{770, 300, 95, 32, "- Y"};
    const Button plusSecond{875, 300, 95, 32, "+ Y"};

    glViewport(0, 0, WIDTH, HEIGHT);

    while (window.isOpen())
    {
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto *resized = event->getIf<sf::Event::Resized>())
            {
                glViewport(
                    0, 0,
                    static_cast<GLsizei>(resized->size.x),
                    static_cast<GLsizei>(resized->size.y));
            }

            if (const auto *key = event->getIf<sf::Event::KeyPressed>())
            {
                switch (key->code)
                {
                case sf::Keyboard::Key::Escape:
                case sf::Keyboard::Key::Num0:
                    state.reset();
                    break;

                case sf::Keyboard::Key::Num1:
                    state.selectedType = TransformType::Translation;
                    break;

                case sf::Keyboard::Key::Num2:
                    state.selectedType = TransformType::Rotation;
                    break;

                case sf::Keyboard::Key::Num3:
                    state.selectedType = TransformType::Scale;
                    break;

                case sf::Keyboard::Key::Num4:
                    state.selectedType = TransformType::ReflectionX;
                    break;

                case sf::Keyboard::Key::Num5:
                    state.selectedType = TransformType::ReflectionY;
                    break;

                case sf::Keyboard::Key::Num6:
                    state.selectedType = TransformType::Shear;
                    break;

                case sf::Keyboard::Key::Enter:
                    state.addSelectedOperation();
                    break;

                case sf::Keyboard::Key::U:
                    state.undo();
                    break;

                case sf::Keyboard::Key::Left:
                    adjustParameter(state, false, false);
                    break;

                case sf::Keyboard::Key::Right:
                    adjustParameter(state, true, false);
                    break;

                case sf::Keyboard::Key::Down:
                    adjustParameter(state, false, true);
                    break;

                case sf::Keyboard::Key::Up:
                    adjustParameter(state, true, true);
                    break;

                default:
                    break;
                }
            }

            if (const auto *mouse =
                    event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button == sf::Mouse::Button::Left)
                {
                    const sf::Vector2i position = mouse->position;

                    if (contains(modeButtons[0], position))
                        state.selectedType = TransformType::Translation;
                    else if (contains(modeButtons[1], position))
                        state.selectedType = TransformType::Rotation;
                    else if (contains(modeButtons[2], position))
                        state.selectedType = TransformType::Scale;
                    else if (contains(modeButtons[3], position))
                        state.selectedType = TransformType::ReflectionX;
                    else if (contains(modeButtons[4], position))
                        state.selectedType = TransformType::ReflectionY;
                    else if (contains(modeButtons[5], position))
                        state.selectedType = TransformType::Shear;
                    else if (contains(modeButtons[6], position))
                        state.undo();
                    else if (contains(modeButtons[7], position))
                        state.reset();
                    else if (contains(addButton, position))
                        state.addSelectedOperation();
                    else if (contains(minusFirst, position))
                        adjustParameter(state, false, false);
                    else if (contains(plusFirst, position))
                        adjustParameter(state, true, false);
                    else if (contains(minusSecond, position))
                        adjustParameter(state, false, true);
                    else if (contains(plusSecond, position))
                        adjustParameter(state, true, true);
                }
            }
        }

        renderInterface(
            state,
            modeButtons,
            addButton,
            minusFirst,
            plusFirst,
            minusSecond,
            plusSecond);

        glClearColor(0.098f, 0.098f, 0.125f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);

        glUniform2f(
            viewportLocation,
            static_cast<float>(window.getSize().x),
            static_cast<float>(window.getSize().y));

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);

        glBufferData(
            GL_ARRAY_BUFFER,
            static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)),
            vertices.data(),
            GL_DYNAMIC_DRAW);

        glDrawArrays(
            GL_TRIANGLES,
            0,
            static_cast<GLsizei>(vertices.size()));

        window.display();
    }

    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
    glDeleteProgram(program);

    return 0;
}
