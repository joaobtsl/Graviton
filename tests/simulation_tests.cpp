#include <cmath>
#include <cstddef>

#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

#include "body.hpp"
#include "simulation.hpp"
#include "vector2.hpp"


bool almost_equal(double actual, double expected, double atol, double rtol);

bool test_free_body();
bool test_two_bodies();
bool test_three_bodies();

bool test_invalid_mass();
bool reject_invalid_mass(double mass);

bool test_invalid_dt();
bool reject_invalid_dt(double dt);

bool reject_invalid_position(Vector2 position);
bool test_invalid_position();

bool test_invalid_velocity();
bool reject_invalid_velocity(Vector2 velocity);

bool test_coincident_center();

bool test_state_preservation();


using TestFunction = bool (*)();
struct TestCase {
    const char *name;
    TestFunction function;
};


int main() {
    const std::vector<TestCase> tests{
        {"Free body", test_free_body},
        {"Two bodies", test_two_bodies},
        {"Three bodies", test_three_bodies},
        {"Invalid mass", test_invalid_mass},
        {"Invalid dt", test_invalid_dt},
        {"Invalid position", test_invalid_position},
        {"Invalid velocity", test_invalid_velocity},
        {"Coincident centers", test_coincident_center},
        {"State preservation", test_state_preservation}};

    std::size_t errors = 0;

    for (const TestCase &test : tests) {
        if (test.function()) {
            std::cout << "[PASS] " << test.name << "\n";
        } else {
            errors++;
            std::cerr << "[FAIL] " << test.name << "\n";
        }
    }

    std::cout << "\n\n";
    std::cout << "Total: " << tests.size() << "\n";
    std::cout << "Passed: " << tests.size() - errors << "\n";
    std::cout << "Failed: " << errors << "\n\n\n";
    std::cout << "End of tests\n";

    if (errors == 0) {
        return 0;
    } else {
        return 1;
    }
}


// returns whether two values are equal within the given tolerances
bool almost_equal(double actual, double expected, double atol, double rtol) {

    if (!std::isfinite(actual) || !std::isfinite(expected) ||
        (atol < 0 || !std::isfinite(atol)) || (rtol < 0 || !std::isfinite(rtol))) {
        return false;
    }

    return std::abs(actual - expected) <= atol + rtol * std::abs(expected);
}


// returns whether a body without gravitational influence moves as expected
bool test_free_body() {
    std::vector<Body> body{
        {1000.0, {0.0, 0.0}, {2.0, 3.0}}};

    const double dt = 0.5;
    const double atol = 1e-15;
    const double rtol = 1e-12;

    step_euler(body, dt);

    const bool pos_x = almost_equal(body[0].position.x, 1.0, atol, rtol);
    const bool pos_y = almost_equal(body[0].position.y, 1.5, atol, rtol);
    const bool vel_x = almost_equal(body[0].velocity.x, 2.0, atol, rtol);
    const bool vel_y = almost_equal(body[0].velocity.y, 3.0, atol, rtol);

    return pos_x && pos_y && vel_x && vel_y;
}


// returns whether two bodies move as expected under gravity
bool test_two_bodies() {
    std::vector<Body> bodies{
        {10.0, {0.0, 0.0}, {0.0, 0.0}},
        {1000.0, {10.0, 0.0}, {0.0, 0.0}}};

    const double dt = 1.0;
    const double atol = 1e-15;
    const double rtol = 1e-12;

    step_euler(bodies, dt);

    const bool pos_a_x = almost_equal(bodies[0].position.x, 0.0, atol, rtol);
    const bool pos_a_y = almost_equal(bodies[0].position.y, 0.0, atol, rtol);
    const bool vel_a_x = almost_equal(bodies[0].velocity.x, 6.6743e-10, atol, rtol);
    const bool vel_a_y = almost_equal(bodies[0].velocity.y, 0.0, atol, rtol);

    const bool pos_b_x = almost_equal(bodies[1].position.x, 10.0, atol, rtol);
    const bool pos_b_y = almost_equal(bodies[1].position.y, 0.0, atol, rtol);
    const bool vel_b_x = almost_equal(bodies[1].velocity.x, -6.6743e-12, atol, rtol);
    const bool vel_b_y = almost_equal(bodies[1].velocity.y, 0.0, atol, rtol);

    return pos_a_x && pos_a_y && vel_a_x && vel_a_y &&
           pos_b_x && pos_b_y && vel_b_x && vel_b_y;
}


// returns whether three bodies move as expected under gravity
bool test_three_bodies() {
    std::vector<Body> bodies{
        {1000.0, {-10.0, 0.0}, {0.0, 0.0}},
        {1000.0, {0.0, 0.0}, {0.0, 0.0}},
        {1000.0, {10.0, 0.0}, {0.0, 0.0}}};

    const double dt = 1.0;
    const double atol = 1e-15;
    const double rtol = 1e-12;

    step_euler(bodies, dt);

    const bool pos_a_x = almost_equal(bodies[0].position.x, -10.0, atol, rtol);
    const bool pos_a_y = almost_equal(bodies[0].position.y, 0.0, atol, rtol);
    const bool vel_a_x = almost_equal(bodies[0].velocity.x, 8.342875e-10, atol, rtol);
    const bool vel_a_y = almost_equal(bodies[0].velocity.y, 0.0, atol, rtol);

    const bool pos_b_x = almost_equal(bodies[1].position.x, 0.0, atol, rtol);
    const bool pos_b_y = almost_equal(bodies[1].position.y, 0.0, atol, rtol);
    const bool vel_b_x = almost_equal(bodies[1].velocity.x, 0.0, atol, rtol);
    const bool vel_b_y = almost_equal(bodies[1].velocity.y, 0.0, atol, rtol);

    const bool pos_c_x = almost_equal(bodies[2].position.x, 10.0, atol, rtol);
    const bool pos_c_y = almost_equal(bodies[2].position.y, 0.0, atol, rtol);
    const bool vel_c_x = almost_equal(bodies[2].velocity.x, -8.342875e-10, atol, rtol);
    const bool vel_c_y = almost_equal(bodies[2].velocity.y, 0.0, atol, rtol);

    return pos_a_x && pos_a_y && vel_a_x && vel_a_y &&
           pos_b_x && pos_b_y && vel_b_x && vel_b_y &&
           pos_c_x && pos_c_y && vel_c_x && vel_c_y;
}


// returns whether invalid body masses are rejected
bool test_invalid_mass() {
    const bool mass_zero = reject_invalid_mass(0.0);
    const bool mass_negative = reject_invalid_mass(-1000.0);
    const bool mass_infinity = reject_invalid_mass(std::numeric_limits<double>::infinity());
    const bool mass_nan = reject_invalid_mass(std::numeric_limits<double>::quiet_NaN());

    return mass_zero && mass_negative && mass_infinity && mass_nan;
}


// returns whether the simulation rejects the given invalid mass
bool reject_invalid_mass(double mass) {
    std::vector<Body> body{
        {mass, {0.0, 0.0}, {0.0, 0.0}}};

    const double dt = 1.0;

    try {
        step_euler(body, dt);
    } catch (const std::domain_error &) {
        return true;
    } catch (...) {
        return false;
    }

    return false;
}


// returns whether invalid time steps are rejected
bool test_invalid_dt() {
    const bool dt_zero = reject_invalid_dt(0.0);
    const bool dt_negative = reject_invalid_dt(-1.0);
    const bool dt_infinity = reject_invalid_dt(std::numeric_limits<double>::infinity());
    const bool dt_nan = reject_invalid_dt(std::numeric_limits<double>::quiet_NaN());

    return dt_zero && dt_negative && dt_infinity && dt_nan;
}


// returns whether the simulation rejects the given invalid time step
bool reject_invalid_dt(double dt) {
    std::vector<Body> body{
        {1000.0, {0.0, 0.0}, {0.0, 0.0}}};

    try {
        step_euler(body, dt);
    } catch (const std::invalid_argument &) {
        return true;
    } catch (...) {
        return false;
    }

    return false;
}


// returns whether non-finite body positions are rejected
bool test_invalid_position() {
    const double infinity = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();

    const bool inf_x_zero_y = reject_invalid_position({infinity, 0.0});
    const bool zero_x_inf_y = reject_invalid_position({0.0, infinity});
    const bool nan_x_zero_y = reject_invalid_position({nan, 0.0});
    const bool zero_x_nan_y = reject_invalid_position({0.0, nan});

    return inf_x_zero_y && zero_x_inf_y && nan_x_zero_y && zero_x_nan_y;
}


// returns whether the simulation rejects the given invalid position
bool reject_invalid_position(Vector2 position) {
    std::vector<Body> body{
        {1000.0, position, {0.0, 0.0}}};

    const double dt = 1.0;

    try {
        step_euler(body, dt);
    } catch (const std::invalid_argument &) {
        return true;
    } catch (...) {
        return false;
    }

    return false;
}


// returns whether non-finite body velocities are rejected
bool test_invalid_velocity() {
    const double infinity = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();

    const bool inf_x_zero_y = reject_invalid_velocity({infinity, 0.0});
    const bool zero_x_inf_y = reject_invalid_velocity({0.0, infinity});
    const bool nan_x_zero_y = reject_invalid_velocity({nan, 0.0});
    const bool zero_x_nan_y = reject_invalid_velocity({0.0, nan});

    return inf_x_zero_y && zero_x_inf_y && nan_x_zero_y && zero_x_nan_y;
}


// returns whether the simulation rejects the given invalid velocity
bool reject_invalid_velocity(Vector2 velocity) {
    std::vector<Body> body{
        {1000.0, {0.0, 0.0}, velocity}};

    const double dt = 1.0;

    try {
        step_euler(body, dt);
    } catch (const std::invalid_argument &) {
        return true;
    } catch (...) {
        return false;
    }

    return false;
}


// returns whether coincident body centers are rejected
bool test_coincident_center() {
    std::vector<Body> bodies{
        {1000.0, {5.0, 5.0}, {0.0, 0.0}},
        {2000.0, {5.0, 5.0}, {0.0, 0.0}}};

    const double dt = 1.0;

    try {
        step_euler(bodies, dt);
    } catch (const std::domain_error &) {
        return true;
    } catch (...) {
        return false;
    }

    return false;
}


// returns whether the simulation state is preserved after an error
bool test_state_preservation() {
    std::vector<Body> bodies{
        {1000.0, {0.0, 0.0}, {2.0, 3.0}},
        {2000.0, {10.0, 0.0}, {1.0, 2.0}},
        {3000.0, {10.0, 0.0}, {3.0, 4.0}}};

    const std::vector<Body> original = bodies;
    const double dt = 1.0;

    try {
        step_euler(bodies, dt);
    } catch (const std::domain_error &) {
        if (bodies.size() != original.size()) {
            return false;
        }

        for (std::size_t i = 0; i < bodies.size(); i++) {
            if (bodies[i].mass != original[i].mass ||
                bodies[i].position.x != original[i].position.x ||
                bodies[i].position.y != original[i].position.y ||
                bodies[i].velocity.x != original[i].velocity.x ||
                bodies[i].velocity.y != original[i].velocity.y) {
                return false;
            }
        }

        return true;
    } catch (...) {
        return false;
    }

    return false;
}
