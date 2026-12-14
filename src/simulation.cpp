#include "simulation.hpp"

#include <cmath>
#include <cstddef>

#include <stdexcept>
#include <vector>

#include "body.hpp"
#include "integrator.hpp"
#include "physics.hpp"
#include "vector2.hpp"


namespace {
    // validates the simulation time step and body state
    void validate_state(const std::vector<Body>& bodies, const double dt) {
        if (dt <= 0 || !std::isfinite(dt)) {
            throw std::invalid_argument("dt must be a positive and finite number");
        }
    
        for (const Body& body : bodies) {
            if (body.mass <= 0 || !std::isfinite(body.mass)) {
                throw std::domain_error("Body mass must be a positive and finite number");
            }
    
            if (!std::isfinite(body.position.x) || !std::isfinite(body.position.y)) {
                throw std::invalid_argument("Body position must be a finite number");
            }
    
            if (!std::isfinite(body.velocity.x) || !std::isfinite(body.velocity.y)) {
                throw std::invalid_argument("Body velocity must be a finite number");
            }
        }
    }
}

// advances the simulation by one time step using the explicit Euler method
void step_euler(std::vector<Body>& bodies, const double dt) {
    validate_state(bodies, dt);
    
    std::vector<Vector2> accelerations(bodies.size());

    for (std::size_t j = 0; j < bodies.size(); j++) {
        for (std::size_t h = 0; h < bodies.size(); h++) {
            if (j == h) {
                continue;
            }

            accelerations[j] = sum_of_vectors(accelerations[j], gravitational_acceleration(bodies[j], bodies[h]));
        }
    }

    for (std::size_t j = 0; j < bodies.size(); j++) {
        bodies[j].position = update_position(bodies[j].position, bodies[j].velocity, dt);
        bodies[j].velocity = update_velocity(bodies[j].velocity, accelerations[j], dt);
    }
}
