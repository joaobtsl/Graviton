#include "vector2.hpp"

#include <cmath>

#include <iostream>


// returns the displacement vector from origin to destination
Vector2 displacement_vector(Vector2 origin, Vector2 destination) {
    Vector2 displacement;

    displacement.x = destination.x - origin.x;
    displacement.y = destination.y - origin.y;

    return displacement;
}


// returns the magnitude of a vector
double magnitude(Vector2 vector) {
    return std::sqrt(
        vector.x * vector.x +
        vector.y * vector.y);
}


// returns the distance between two points
double distance(Vector2 point_a, Vector2 point_b) {
    Vector2 displacement = displacement_vector(point_a, point_b);

    return magnitude(displacement);
}


// returns the unit vector of a vector
Vector2 unit_vector(Vector2 vector) {
    Vector2 norm{0.0, 0.0};
    double mag = magnitude(vector);

    if (mag != 0) {
        norm.x = vector.x / mag;
        norm.y = vector.y / mag;
    }

    return norm;
}

// returns the sum of two vectors
Vector2 sum_of_vectors(Vector2 vec_1, Vector2 vec_2) {
    vec_1.x += vec_2.x;
    vec_1.y += vec_2.y;

    return vec_1;
}


// prints a vector to the console
void print_vector(Vector2 vector) {
    std::cout << '(' << vector.x << ',';
    std::cout << vector.y << ')';
    std::cout << "\n";
}
