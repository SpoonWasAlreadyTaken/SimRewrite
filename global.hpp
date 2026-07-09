#pragma once
#include <SFML/Graphics.hpp>
#include "FaultyUtilitiesMT.hpp"

// basic setup
constexpr uint32_t windowX = 1920;
constexpr uint32_t windowY = 1080;

constexpr size_t maxParticles = 80000;
constexpr float particleSize = 2;
constexpr float particleDiameter = particleSize * 2;

inline float deltaTime = 0;

constexpr size_t threadCount = 10; 


// rendering
constexpr size_t vertexBuffer = maxParticles * 6;
inline sf::VertexArray quad(sf::PrimitiveType::Triangles, vertexBuffer);
inline sf::Texture sprite;
inline sf::Font font;


// spatial partioning 
constexpr size_t maxCells = (windowX / particleDiameter) * (windowY / particleDiameter);


inline TaskSystem mt(threadCount);


