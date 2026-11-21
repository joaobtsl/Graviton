//
// Created by joaob on 03 out. 2026.
//
#include "vector2.hpp"
#include "body.hpp"
#include "physics.hpp"
#include "integrator.hpp"

#include <vector>
#include <iostream>
#include <iomanip>


const double time_delta = 1;

Vector2 sumOfVectors(Vector2 vec_1, Vector2 vec_2);


int main() {
    std::vector<Body> bodies{
        {10.0, {0.0, 0.0}, {2.0, 0.0}},
        {1000.0, {10.0, 0.0}, {0.0, 0.0}},
    };
    std::vector<Body> previous_bodies = bodies;
    
    std::cout << std::setprecision(15);
    
    for (int i = 0; i <= 1000; i++) {
        std::vector<Vector2> accelerations(bodies.size());

        for (int j = 0; j < bodies.size(); j++) {
            for (int h = 0; h < bodies.size(); h++) {
                if (j == h) {
                    continue;
                }

                accelerations[j] = sumOfVectors(accelerations[j], gravitational_acceleration(bodies[j], bodies[h]));
            }
        }
        
        
        if (i % 100 == 0) {
            std::cout << "\n\nRodada: " << i << "\n";
        }

        for (std::size_t j = 0; j < bodies.size(); j++) {
            bodies[j].velocity = update_velocity(previous_bodies[j].velocity, accelerations[j], time_delta);
            bodies[j].position = update_position(previous_bodies[j].position, previous_bodies[j].velocity, time_delta);

            if (i % 100 == 0) {
                std::cout << "Body[" << j << "]\n";

                std::cout << "Velocidade: ";
                print_vector(bodies[j].velocity);

                std::cout << "Posicao: ";
                print_vector(bodies[j].position);
                std::cout << "\n";
            }
        }

        previous_bodies = bodies;
    }

    std::cout << "Distancia: " << distance(bodies[0].position, bodies[1].position) << "\n";

    return 0;
}


Vector2 sumOfVectors(Vector2 vec_1, Vector2 vec_2) {
    vec_1.x += vec_2.x;
    vec_1.y += vec_2.y;

    return vec_1;
}