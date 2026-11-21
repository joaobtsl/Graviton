//
// Created by joaob on 03 out. 2026.
//
#include "vector2.hpp"
#include "body.hpp"
#include "physics.hpp"
#include "integrator.hpp"

#include <iostream>
#include <iomanip>


const double time_delta = 1;


int main() {
    Vector2 point_a{0.0, 1.0};
    Vector2 point_b{1.0, 0.0};

    Body body_a{10.0, {0.0, 0.0}, {0.0, 0.0}};
    Body prev_body_a = body_a;

    Body body_b{1000.0, {10.0, 0.0}, {0.0, 0.0}};
    Body prev_body_b = body_b;

    // Vector2 example = displacement_vector(point_a, point_b);
    // std::cout << "Vetor deslocamento: ";
    // print_vector(example);

    // double mag = magnitude(point_a);
    // std::cout << "Magnitude: " << mag << "\n\n";

    // double point_distance = distance(point_a, point_b);
    // std::cout << "Distancia entre dois pontos: " << point_distance << "\n\n";

    // Vector2 norm = unit_vector(point_a);
    // std::cout << "Vetor normalizado: ";
    // print_vector(norm);

    // Vector2 force = gravitational_force(body_b, body_a);
    // std::cout << "Forca gravitacional: ";
    // print_vector(force);

    

    std::cout << std::setprecision(15);

    for (int i = 0; i < 1000; i++) {
        Vector2 acceleration_a = gravitational_acceleration(body_a, body_b);
        Vector2 acceleration_b = gravitational_acceleration(body_b, body_a);
        
        if (i % 100 == 0) {
            std::cout << "\n\n" << "Rodada: " << i << "\n";
        }

        body_a.velocity = update_velocity(prev_body_a.velocity, acceleration_a, time_delta);
        body_b.velocity = update_velocity(prev_body_b.velocity, acceleration_b, time_delta);

        if (i % 100 == 0) {
            std::cout << "Nova velocidade de A: ";
            print_vector(body_a.velocity);

            // std::cout << "Antiga posicao de A: ";
            // print_vector(prev_body_a.position);

            std::cout << "Nova velocidade de B: ";
            print_vector(body_b.velocity);
        
            // std::cout << "Antiga posicao de B: ";
            // print_vector(prev_body_b.position);
        }
    
        body_a.position = update_position(prev_body_a.position, prev_body_a.velocity, time_delta);
        body_b.position = update_position(prev_body_b.position, prev_body_b.velocity, time_delta);

        if (i % 100 == 0) {
            std::cout << "Nova posicao de A: ";
            print_vector(body_a.position);

            std::cout << "Nova posicao de B: ";
            print_vector(body_b.position);
        }

        prev_body_a.velocity = body_a.velocity;
        prev_body_a.position = body_a.position;

        prev_body_b.velocity = body_b.velocity;
        prev_body_b.position = body_b.position;
    }

    std::cout << "Distancia: " << distance(body_a.position, body_b.position) << "\n";

    return 0;
}
