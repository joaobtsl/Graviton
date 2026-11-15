//
// Created by joaob on 03 out. 2026.
//
#include <cmath>
#include <iostream>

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
void print_vector(Vector2);
Vector2 unit_vector(Vector2);
Vector2 gravitational_force(Body, Body);

int main() {
    Vector2 point_a{0.0, 1.0};
    Vector2 point_b{1.0, 0.0};

    // Body body_a{};
    // Body body_b{};

    Vector2 example = displacement_vector(point_a, point_b);
    print_vector(example);

    double mag = magnitude(point_a);
    std::cout << mag << "\n\n";

    double point_distance = distance(point_a, point_b);
    std::cout << point_distance << "\n\n";

    Vector2 norm = unit_vector(point_a);
    print_vector(point_a);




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


// returns the force applied by B on A
Vector2 gravitational_force(Body body_a, Body body_b) {
    
    Vector2 displacement = displacement_vector(body_a.position, body_b.position);
    double distance = magnitude(displacement);
    Vector2 unitVec = unit_vector(displacement);

    Vector2 gravForce;
    gravForce.x = unitVec.x * intensity;
    gravForce.y = unitVec.y * intensity;

    return gravForce;
}



void print_vector(Vector2 vector) {
    std::cout << '(' << vector.x << ',';
    std::cout << vector.y << ')';
    std::cout << "\n\n";
}
