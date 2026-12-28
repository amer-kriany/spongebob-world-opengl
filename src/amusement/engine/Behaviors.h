#pragma once
#include <cmath>
#include <glm/glm.hpp>
#include "amusement/engine/SceneObject.h"

namespace amusement {

// Small reusable animation nodes. Put geometry inside them as children
// and the geometry moves; no per-object animation code is needed.

// Rotates continuously (radians per second around each local axis).
class Rotator : public SceneObject {
public:
    explicit Rotator(const glm::vec3& angularVelocity) : m_velocity(angularVelocity) {}

protected:
    void onUpdate(float deltaTime) override { transform().rotation += m_velocity * deltaTime; }

private:
    glm::vec3 m_velocity;
};

// Swings back and forth: rotation = amplitude * sin(t * frequency + phase).
class Swayer : public SceneObject {
public:
    Swayer(const glm::vec3& amplitude, float frequency, float phase = 0.0f)
        : m_amplitude(amplitude), m_frequency(frequency), m_phase(phase) {}

protected:
    void onUpdate(float deltaTime) override
    {
        m_time += deltaTime;
        transform().rotation = m_amplitude * std::sin(m_time * m_frequency + m_phase);
    }

private:
    glm::vec3 m_amplitude;
    float m_frequency;
    float m_phase;
    float m_time = 0.0f;
};

// Moves up and down around the height it was placed at.
class Bobber : public SceneObject {
public:
    Bobber(float amplitude, float frequency, float phase = 0.0f)
        : m_amplitude(amplitude), m_frequency(frequency), m_phase(phase) {}

protected:
    void onUpdate(float deltaTime) override
    {
        if (!m_initialised) {
            m_baseY = transform().position.y;
            m_initialised = true;
        }
        m_time += deltaTime;
        transform().position.y = m_baseY + m_amplitude * std::sin(m_time * m_frequency + m_phase);
    }

private:
    float m_amplitude;
    float m_frequency;
    float m_phase;
    float m_time = 0.0f;
    float m_baseY = 0.0f;
    bool m_initialised = false;
};

// Breathing scale (jellyfish bell).
class Pulser : public SceneObject {
public:
    Pulser(float amplitude, float frequency, float phase = 0.0f)
        : m_amplitude(amplitude), m_frequency(frequency), m_phase(phase) {}

protected:
    void onUpdate(float deltaTime) override
    {
        m_time += deltaTime;
        const float s = m_amplitude * std::sin(m_time * m_frequency + m_phase);
        transform().scale = glm::vec3(1.0f + s, 1.0f - s, 1.0f + s);
    }

private:
    float m_amplitude;
    float m_frequency;
    float m_phase;
    float m_time = 0.0f;
};

} // namespace amusement
