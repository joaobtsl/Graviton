#include "simulation.hpp"
#include "vector2.hpp"
#include "physics.hpp"
#include "integrator.hpp"

#include <vector>


void step_euler(std::vector<Body>& bodies, const double dt) {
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
