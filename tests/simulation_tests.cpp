#include "body.hpp"
#include "simulation.hpp"

#include <cmath>
#include <vector>
#include <iostream>

const double dt = 0.5;

bool almost_equal(double actual, double expected, double atol, double rtol);
bool test_free_body();


int main() {
    if (test_free_body()) {
        std::cerr << "[PASS] Free body\n";
        return 0;
    } else {
        std::cerr << "[FAIL] Free body]\n";
        return 1;
    }
}


bool almost_equal(double actual, double expected, double atol, double rtol) {

    if (!std::isfinite(actual) || !std::isfinite(expected) ||
        (atol < 0 || !std::isfinite(atol)) || (rtol < 0 || !std::isfinite(rtol))) {
        return false;
    }

    return std::abs(actual - expected) <= atol + rtol * std::abs(expected);
}


bool test_free_body() {
    std::vector<Body> body{
        {1000.0, {0.0, 0.0}, {2.0, 3.0}}
    };

    const double atol = 1e-15;
    const double rtol = 1e-12;

    step_euler(body, dt);

    const bool posX = almost_equal(body[0].position.x, 1.0, atol, rtol);
    const bool posY = almost_equal(body[0].position.y, 1.5, atol, rtol);
    const bool velX = almost_equal(body[0].velocity.x, 2.0, atol, rtol);
    const bool velY = almost_equal(body[0].velocity.y, 3.0, atol, rtol);

    return posX && posY && velX && velY;
}
