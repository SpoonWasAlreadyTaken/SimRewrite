#include <iostream>
#include <SFML/Graphics.hpp>
#include <string>

#include "global.hpp"
#include "physics.hpp"


void Draw(sf::RenderWindow& window);
void DrawRange(size_t start, size_t span, size_t leftOver);
float inputCD = 0;
void ResetInputCD() { inputCD = 0.1f; } 
std::string GetGravityString() { return std::to_string(gravityON) + ": " + std::to_string(gravity.x * gravityMultiplier) + " | " + std::to_string(gravity.y * gravityMultiplier); }

int main()
{
    (void)sprite.loadFromFile("./Assets/CircleSprite.png");
    (void)font.openFromFile("./Assets/VIRUST.ttf");

    sf::Clock clock;

    InitPhysics();

    sf::RenderWindow window(sf::VideoMode({(uint32_t) windowX, (uint32_t)windowY}), "Particles", sf::State::Windowed);

    for (size_t i = 0; i < maxParticles; ++i) {
        int index = i * 6;
        quad[index].texCoords =  {0,0};
        quad[index + 1].texCoords = {0, 512};
        quad[index + 2].texCoords = {512, 0};
        quad[index + 3].texCoords = {0, 0};
        quad[index + 4].texCoords = {512, 512};
        quad[index + 5].texCoords = {512, 0};
    }

    sprite.setSmooth(true);

    sf::Text fpsText(font, "60");
    sf::Text msText(font, "0.01666666666s");
    sf::Text particleCountText(font, std::to_string(particleCount));
    sf::Text gravityText(font, GetGravityString());
    fpsText.setFillColor(sf::Color::Green);
    msText.setFillColor(sf::Color::White);
    particleCountText.setFillColor(sf::Color::Red);
    gravityText.setFillColor(sf::Color::Blue);
    fpsText.setPosition({5,5});
    msText.setPosition({5,35});
    particleCountText.setPosition({5,70});
    gravityText.setPosition({5, 105});


    int fps = 0;
    int avgFps = 0;
    float avgMs = 0;
    float ms = 0;
    int steps = 0;


    for (size_t i = 0; i < toSpawn; ++i) {
        AddParticle(particleCountText);
    }


    while (window.isOpen())
    {
        deltaTime = clock.restart().asSeconds();

        fps += 1.f / deltaTime;
        ms += deltaTime;
        inputCD -= deltaTime;

        if (steps == 30) {
            avgFps = fps / steps;
            avgMs = ms / (float)steps;
            fps = 0;
            ms = 0;
            steps = 0;

            fpsText.setString(std::to_string(avgFps));
            msText.setString(std::to_string(avgMs));
        }
        ++steps;

        
        while (const std::optional event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            if (inputCD <= 0) {
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::G)){
                    gravityON = !gravityON;
                    gravityText.setString(GetGravityString());
                    ResetInputCD();
                }
                else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
                    gravity = gravity.rotatedBy(sf::degrees(45));
                    gravityText.setString(GetGravityString());
                    ResetInputCD();
                }
                else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
                    gravity = gravity.rotatedBy(sf::degrees(-45));
                    gravityText.setString(GetGravityString());
                    ResetInputCD();
                }
                else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
                    gravityMultiplier *= 1.1f; 
                    gravityText.setString(GetGravityString());
                    ResetInputCD();
                }
                else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
                    gravityMultiplier *= 1.f/1.1f;
                    gravityText.setString(GetGravityString());
                    ResetInputCD();
                }
            }
        }


        Update();

        window.clear();

        Draw(window);

        window.draw(fpsText);
        window.draw(msText);
        window.draw(particleCountText);
        window.draw(gravityText);

        window.display();
        //window.setFramerateLimit(60);
    }
}






void Draw(sf::RenderWindow& window) {
    size_t count = particleCount;
    size_t span = count / mt.ActiveThreads();
    size_t leftOver = count - (span * mt.ActiveThreads());

    for (size_t i = 0; i < mt.ActiveThreads(); ++i) {
        mt.AddTask(DrawRange, i * span, span, leftOver * (i == mt.ActiveThreads() - 1));
    }
    mt.WaitForComplete();

    window.draw(quad, &sprite);
}

void DrawRange(size_t start, size_t span, size_t leftOver) {
   size_t end = start + span + leftOver;

   for (size_t i = start; i < end; ++i) {
        size_t index = i * 6; // vert count for two traingles to make a square. Its all squares baby
        
        uint8_t speed = 200; //((fabs(velocity[i].x) + fabs(velocity[i].y) * 120) +40;
        sf::Color color = {speed, 0, 100};

        quad[index].color = color; 
        quad[index + 1].color = color; 
        quad[index + 2].color = color; 
        quad[index + 3].color = color; 
        quad[index + 4].color = color; 
        quad[index + 5].color = color; 

        quad[index].position = {positions[i].x, positions[i].y}; 
        quad[index + 1].position = {positions[i].x + particleDiameter, positions[i].y}; 
        quad[index + 2].position = {positions[i].x, positions[i].y + particleDiameter}; 

        quad[index + 3].position = {positions[i].x, positions[i].y + particleDiameter}; 
        quad[index + 4].position = {positions[i].x + particleDiameter, positions[i].y}; 
        quad[index + 5].position = {positions[i].x + particleDiameter, positions[i].y + particleDiameter}; 


   }
}
