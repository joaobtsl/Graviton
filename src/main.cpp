//
// Created by joaob on 03 out. 2026.
//
#include "vector2.hpp"
#include "body.hpp"
#include "simulation.hpp"

#include <vector>
#include <iostream>
#include <iomanip>
#include <exception>


const double time_delta = 1;


int main() {
    std::vector<Body> bodies{
        {1000.0, {-10.0, 0.0}, {0.0, 0.0}},
        {1000.0, {0.0, 0.0}, {0.0, 0.0}},
        {1000.0, {10.0, 0.0}, {0.0, 0.0}}
    };
    
    std::cout << std::setprecision(15);
    std::cout << "Inicio da simulacao";
    
    for (int i = 0; i < 2; i++) {
        std::cout << "\n\nRodada: " << i << "\n";
        
        for (const Body& body : bodies) {
            std::cout << "bodt_a\n" << "Posicao: ";
            print_vector(body.position);
            std::cout << "Velocidade: ";
            print_vector(body.velocity);
        }

        try {
            step_euler(bodies, time_delta);
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n\n";
            return 1;
        }
    }

    std::cout << "Distancia: " << distance(bodies[0].position, bodies[1].position) << "\n";

    return 0;
}
