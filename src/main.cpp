//
// Created by joaob on 03 out. 2026.
//
#include "vector2.hpp"
#include "body.hpp"
#include "physics.hpp"

#include <iostream>

const double time_delta = 1;


int main() {
    Vector2 point_a{0.0, 1.0};
    Vector2 point_b{1.0, 0.0};

    Body body_a{10.0, {0.0, 0.0}, {2.0, 0.0}};
    Body prev_body_a = body_a;

    Body body_b{1000.0, {10.0, 0.0}, {0.0, 0.0}};
    Body prev_body_b = body_b;

    Vector2 example{3.0, 4.0};
    std::cout << magnitude(example) << '\n';

    return 0;
}
