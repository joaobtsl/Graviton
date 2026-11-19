//
// Created by joaob on 03 out. 2026.
//
#include <cmath>
#include <iostream>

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

Vector2 displacement_vector(Vector2, Vector2);
double magnitude(Vector2);
double distance(Vector2, Vector2);
Vector2 unit_vector(Vector2);
Vector2 gravitational_force(Body, Body);
Vector2 gravitational_acceleration(Body, Body);
Vector2 update_velocity(Vector2, Vector2, double);
void print_vector(Vector2);

int main() {
    Vector2 point_a{0.0, 1.0};
    Vector2 point_b{1.0, 0.0};

    Body body_a{10.0, {0.0, 0.0}, {0.0, 0.0}};
    Body body_b{1000.0, {10.0, 0.0}, {0.0, 0.0}};

    Vector2 example = displacement_vector(point_a, point_b);
    std::cout << "Vetor deslocamento: ";
    print_vector(example);

    double mag = magnitude(point_a);
    std::cout << "Magnitude: " << mag << "\n\n";

    double point_distance = distance(point_a, point_b);
    std::cout << "Distancia entre dois pontos: " << point_distance << "\n\n";

    Vector2 norm = unit_vector(point_a);
    std::cout << "Vetor normalizado: ";
    print_vector(norm);

    Vector2 force = gravitational_force(body_b, body_a);
    std::cout << "Forca gravitacional: ";
    print_vector(force);

    Vector2 acceleration = gravitational_acceleration(body_b, body_a);
    std::cout << "Vetor acelereacao: ";
    print_vector(acceleration);

    Vector2 new_velocity = update_velocity(mag);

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

Vector2 update_velocity(Vector2 velocity, Vector2 acceleration, double delta_time) {
    Vector2 new_velocity{0.0, 0.0};

    if (delta_time > 0) {
        new_velocity.x = velocity.x + acceleration.x * delta_time;
        new_velocity.y = velocity.y + acceleration.y * delta_time;
    }

    return new_velocity;
}


void print_vector(Vector2 vector) {
    std::cout << '(' << vector.x << ',';
    std::cout << vector.y << ')';
    std::cout << "\n\n";
}
