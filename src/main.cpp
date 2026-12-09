#include <glad/gl.h>

#include <SFML/Window.hpp>
#include <SFML/Window/Context.hpp>

#include "Renderer.hpp"

#include <exception>
#include <iostream>
#include <string>

namespace {

constexpr unsigned int WINDOW_WIDTH = 1000;
constexpr unsigned int WINDOW_HEIGHT = 760;

} // namespace

int main() {
    sf::ContextSettings settings;
    settings.majorVersion = 3;
    settings.minorVersion = 3;
    settings.attributeFlags = sf::ContextSettings::Core;
    settings.depthBits = 24;

    sf::Window window(
        sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}),
        "3D Transform Lab - OpenGL 3.3",
        sf::Style::Default,
        sf::State::Windowed,
        settings);
    window.setVerticalSyncEnabled(true);

    if (!window.setActive(true)) {
        std::cerr << "Nao foi possivel ativar o contexto OpenGL.\n";
        return 1;
    }

    if (!gladLoadGL([](const char* name) -> GLADapiproc {
            return reinterpret_cast<GLADapiproc>(
                sf::Context::getFunction(name));
        })) {
        std::cerr << "Falha ao inicializar GLAD.\n";
        return 1;
    }

    GLint majorVersion = 0;
    GLint minorVersion = 0;
    glGetIntegerv(GL_MAJOR_VERSION, &majorVersion);
    glGetIntegerv(GL_MINOR_VERSION, &minorVersion);
    if (majorVersion < 3 || (majorVersion == 3 && minorVersion < 3)) {
        std::cerr << "OpenGL 3.3 ou superior e necessario.\n";
        return 1;
    }

    try {
        Renderer renderer(
            WINDOW_WIDTH,
            WINDOW_HEIGHT,
            std::string(TRANSFORM_LAB_SHADER_DIR) + "/mesh.vert",
            std::string(TRANSFORM_LAB_SHADER_DIR) + "/mesh.frag");
        bool orbiting = false;
        sf::Vector2i lastMousePosition{};

        while (window.isOpen()) {
            while (const auto event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                } else if (const auto* resized =
                               event->getIf<sf::Event::Resized>()) {
                    renderer.resize(resized->size.x, resized->size.y);
                } else if (const auto* pressed =
                               event->getIf<sf::Event::MouseButtonPressed>()) {
                    if (pressed->button == sf::Mouse::Button::Left) {
                        orbiting = true;
                        lastMousePosition = pressed->position;
                    }
                } else if (const auto* released =
                               event->getIf<sf::Event::MouseButtonReleased>()) {
                    if (released->button == sf::Mouse::Button::Left) {
                        orbiting = false;
                    }
                } else if (const auto* moved =
                               event->getIf<sf::Event::MouseMoved>()) {
                    if (orbiting) {
                        renderer.orbitCamera(
                            static_cast<double>(moved->position.x -
                                                lastMousePosition.x),
                            static_cast<double>(moved->position.y -
                                                lastMousePosition.y));
                        lastMousePosition = moved->position;
                    }
                } else if (const auto* scrolled =
                               event->getIf<sf::Event::MouseWheelScrolled>()) {
                    renderer.zoomCamera(scrolled->delta);
                } else if (const auto* key =
                               event->getIf<sf::Event::KeyPressed>()) {
                    switch (key->code) {
                    case sf::Keyboard::Key::Escape:
                        window.close();
                        break;
                    case sf::Keyboard::Key::Num0:
                        renderer.reset();
                        break;
                    case sf::Keyboard::Key::Num1:
                        renderer.setEditMode(TransformEditMode::Translation);
                        break;
                    case sf::Keyboard::Key::Num2:
                        renderer.setEditMode(TransformEditMode::Rotation);
                        break;
                    case sf::Keyboard::Key::Num3:
                        renderer.setEditMode(TransformEditMode::Scale);
                        break;
                    case sf::Keyboard::Key::Tab:
                        renderer.nextPrimitive();
                        break;
                    case sf::Keyboard::Key::X:
                        renderer.setActiveAxis(TransformAxis::X);
                        break;
                    case sf::Keyboard::Key::Y:
                        renderer.setActiveAxis(TransformAxis::Y);
                        break;
                    case sf::Keyboard::Key::Z:
                        renderer.setActiveAxis(TransformAxis::Z);
                        break;
                    case sf::Keyboard::Key::Left:
                    case sf::Keyboard::Key::Down:
                        renderer.adjustTransform(-1);
                        break;
                    case sf::Keyboard::Key::Right:
                    case sf::Keyboard::Key::Up:
                        renderer.adjustTransform(1);
                        break;
                    case sf::Keyboard::Key::U:
                        renderer.undo();
                        break;
                    case sf::Keyboard::Key::P:
                        renderer.toggleProjection();
                        break;
                    case sf::Keyboard::Key::L:
                        renderer.toggleLighting();
                        break;
                    case sf::Keyboard::Key::Q:
                        renderer.adjustAmbient(-1);
                        break;
                    case sf::Keyboard::Key::E:
                        renderer.adjustAmbient(1);
                        break;
                    case sf::Keyboard::Key::R:
                        renderer.adjustDiffuse(-1);
                        break;
                    case sf::Keyboard::Key::F:
                        renderer.adjustDiffuse(1);
                        break;
                    case sf::Keyboard::Key::T:
                        renderer.adjustSpecular(-1);
                        break;
                    case sf::Keyboard::Key::G:
                        renderer.adjustSpecular(1);
                        break;
                    case sf::Keyboard::Key::B:
                        renderer.adjustShininess(-1);
                        break;
                    case sf::Keyboard::Key::N:
                        renderer.adjustShininess(1);
                        break;
                    case sf::Keyboard::Key::A:
                        renderer.adjustLightAzimuth(-1);
                        break;
                    case sf::Keyboard::Key::D:
                        renderer.adjustLightAzimuth(1);
                        break;
                    case sf::Keyboard::Key::W:
                        renderer.adjustLightElevation(-1);
                        break;
                    case sf::Keyboard::Key::S:
                        renderer.adjustLightElevation(1);
                        break;
                    default:
                        break;
                    }
                }
            }

            if (!window.isOpen()) {
                break;
            }

            renderer.render();
            window.display();
        }
    } catch (const std::exception& error) {
        std::cerr << "Falha ao iniciar ou renderizar a cena 3D: "
                  << error.what() << '\n';
        return 1;
    }

    return 0;
}
