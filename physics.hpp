#pragma once
#include <SFML/Graphics.hpp>
#include <vector>


#include "global.hpp"





inline size_t particleCount = 0;
inline size_t toSpawn = maxParticles;

constexpr float dt = 0.01f;
constexpr size_t substeps = 8;
constexpr float stepDT = dt / substeps;


inline bool gravityON = false;
inline sf::Vector2f gravity = sf::Vector2f(0, 9.81);
inline float gravityMultiplier = 1;

inline float absorbtion = 0.75f;
inline float drag = 1.f;

constexpr float minCollision = particleDiameter * particleDiameter;


inline sf::Vector2f positions[maxParticles];
inline sf::Vector2f lastPositions[maxParticles];
inline sf::Vector2f accelerations[maxParticles];


inline size_t cells[maxCells];
inline size_t cellIDs[maxParticles];


inline float spawnLocX = windowX;
inline float spawnLocY = windowY - particleDiameter;



inline void InitPhysics() {
    for (size_t i = 0; i < maxCells; ++i) {
        cells[i] = 0;
    }

    for (size_t i = 0; i < maxParticles; ++i) {
        cellIDs[i] = 0;
    }

    return;
}


inline void AddParticle(sf::Text& _text) {
    spawnLocX -= particleDiameter;

    if (spawnLocX < 0) { spawnLocY -= particleDiameter; spawnLocX = windowX - particleDiameter; }

    positions[particleCount] = {spawnLocX, spawnLocY};
    lastPositions[particleCount] = {spawnLocX, spawnLocY};

    _text.setString(std::to_string(++particleCount));
}





inline void EdgeCheck(size_t const index) {
    sf::Vector2f dx = {-(positions[index].x - lastPositions[index].x), (positions[index].y - lastPositions[index].y)}; 
    sf::Vector2f dy = {(positions[index].x - lastPositions[index].x), -(positions[index].y - lastPositions[index].y)}; 

    if (positions[index].x + particleDiameter > windowX || positions[index].x < 0) {
        if (positions[index].x + particleDiameter > windowX) positions[index].x = windowX - particleDiameter;
        if (positions[index].x < 0) positions[index].x = 0;
        lastPositions[index] = positions[index] - dx * absorbtion;
    }
    if (positions[index].y + particleDiameter > windowY || positions[index].y < 0) {
        if (positions[index].y + particleDiameter > windowY) positions[index].y = windowY - particleDiameter;
        if (positions[index].y < 0) positions[index].y = 0;
        lastPositions[index] = positions[index] - dy * absorbtion;
    }
}


inline void UpdateRange(size_t start, size_t span, size_t leftOver) {
    size_t end = start + span + leftOver;
    for (size_t i = start; i < end; ++i) {
        if (gravityON) { accelerations[i] += gravity * gravityMultiplier / dt; }

        EdgeCheck(i);

        sf::Vector2f displacement = positions[i] - lastPositions[i];
        lastPositions[i] = positions[i];
        positions[i] += displacement + accelerations[i] * (dt * dt);
        accelerations[i] = {};
    }
}


inline void BuildGrid() {
    for (size_t i = 0; i < maxParticles; ++i) {
        
    }
}


inline void Update() {
    size_t count = particleCount;
    size_t span = count / mt.ActiveThreads();
    size_t leftOver = count - (span * mt.ActiveThreads());

    for (int steps = 0; steps < substeps; ++steps) { 

        for (size_t i = 0; i < threadCount; ++i) {
            mt.AddTask([span, leftOver, i]() {UpdateRange(i * span, span, leftOver * (i == threadCount - 1)); });
        }
        mt.WaitForComplete();
    }
}








