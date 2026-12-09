#pragma once

// vector struct
struct Vector2 {
    double x;
    double y;
};

// declarations
Vector2 displacement_vector(Vector2 origin, Vector2 destination);
double magnitude(Vector2 vector);
double distance(Vector2 point_a, Vector2 point_b);
Vector2 unit_vector(Vector2 vector);
Vector2 sum_of_vectors(Vector2 vec_1, Vector2 vec_2);
void print_vector(Vector2 vector);
