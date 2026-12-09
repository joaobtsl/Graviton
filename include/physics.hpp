#pragma once

#include "body.hpp"

// declarations
Vector2 gravitational_force(const Body& body_a, const Body& body_b);
Vector2 gravitational_acceleration(const Body& body_a, const Body& body_b);
