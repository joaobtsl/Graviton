//
// Created by joaob on 03 out. 2026.
//
#include <cmath>
#include <iostream>

const double time_step = 1;
constexpr double G = 6.67430e-11;

struct Vector2 {
    double x;
    double y;
};

struct Body {
    double mass;
    Vector2 position;
    Vector2 velocity;
};

Vector2 displacement_vector(Vector2 origin, Vector2 destination);
double magnitude(Vector2 vector);
double distance(Vector2 point_a, Vector2 point_b);
Vector2 unit_vector(Vector2 vector);
Vector2 gravitational_force(Body body_a, Body body_b);
Vector2 gravitational_acceleration(Body body_a, Body body_b);
Vector2 update_velocity(Vector2 velocity, Vector2 acceleration, double time_step);
Vector2 update_position(Vector2 position, Vector2 velocity, double time_step);
void print_vector(Vector2 vector);

int main() {
    Vector2 point_a{0.0, 1.0};
    Vector2 point_b{1.0, 0.0};

    Body body_a{10.0, {0.0, 0.0}, {2.0, 0.0}};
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

    Vector2 acceleration = gravitational_acceleration(body_a, body_b);
    std::cout << "Vetor acelereacao: ";
    print_vector(acceleration);

    body_a.velocity = update_velocity(prev_body_a.velocity, acceleration, time_step);
    std::cout << "Nova velocidade: ";
    print_vector(body_a.velocity);

    std::cout << "Antiga posicao: ";
    print_vector(prev_body_a.position);

    body_a.position = update_position(prev_body_a.position, prev_body_a.velocity, time_step);
    std::cout << "Nova posicao: ";
    print_vector(body_a.position);

    return 0;
}

// returns the displacement vector from origin to destination
Vector2 displacement_vector(Vector2 origin, Vector2 destination) {
    Vector2 displacement;

    displacement.x = destination.x - origin.x;
    displacement.y = destination.y - origin.y;

    return displacement;
}

// returns de magnitude of a vector
double magnitude(Vector2 vector) {
    return std::sqrt(
        vector.x * vector.x +
        vector.y * vector.y
    );
}

// returns de distance between two points
double distance(Vector2 point_a, Vector2 point_b) {
    Vector2 displacement = displacement_vector(point_a, point_b);

    return magnitude(displacement);
}

// returns the unit vector of a vector
Vector2 unit_vector (Vector2 vector) {
    Vector2 norm{0.0, 0.0};
    double mag = magnitude(vector);

    if (mag != 0) {
        norm.x = vector.x / mag;
        norm.y = vector.y / mag;
    }

    return norm;
}

// returns the gravitational force exerted by B on A
/*
    - caluculamos a distancia pelo vetor de deslocamento
    - calculamos a intensidade pela fórmula da Lei de Gravitacao
    - normalizamos o deslocamente para descobrir o sentido
    - combinamos os dois para obter a forca vetorial em ambas as coordenadas
*/
Vector2 gravitational_force(Body body_a, Body body_b) {
    Vector2 displacement = displacement_vector(body_a.position, body_b.position);
    double separation = magnitude(displacement);
    double intensity = 0;
    
    if (separation != 0) {
        intensity = G * body_a.mass * body_b.mass / (separation * separation);
    }

    Vector2 direction = unit_vector(displacement);

    Vector2 force{0.0, 0.0};
    force.x = direction.x * intensity;
    force.y = direction.y * intensity;

    return force;
}

// returns the acceleration vector of A caused by B
/*
    - calcular a força gravitacional exercida por B em A
    - dividir nos componentes x e y
    - calcular a acelerecao em x e y
*/
Vector2 gravitational_acceleration(Body body_a, Body body_b) {
    Vector2 force = gravitational_force(body_a, body_b);
    
    Vector2 acceleration{0.0, 0.0};

    if (body_a.mass > 0) {
        acceleration.x = force.x / body_a.mass;
        acceleration.y = force.y / body_a.mass;
    }

    return acceleration;
}

// returns the updated velocity of a body using the explicit Euler method
Vector2 update_velocity(Vector2 velocity, Vector2 acceleration, double time_step) {
    Vector2 new_velocity{velocity.x, velocity.y};

    new_velocity.x = velocity.x + acceleration.x * time_step;
    new_velocity.y = velocity.y + acceleration.y * time_step;
    
    return new_velocity;
}

// returns the updated postion of a body using the explicit Euler method
Vector2 update_position(Vector2 position, Vector2 velocity, double time_step) {
    Vector2 new_position{position.x, position.y};

    new_position.x = position.x + velocity.x * time_step;
    new_position.y = position.y + velocity.y * time_step;

    return new_position;
}

void print_vector(Vector2 vector) {
    std::cout << '(' << vector.x << ',';
    std::cout << vector.y << ')';
    std::cout << "\n\n";
}
