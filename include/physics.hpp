#pragma once

#include "body.hpp"

// declarations
// requires positive, finite masses and distinct body positions
Vector2 gravitational_force(const Body& body_a, const Body& body_b);
// requires positive, finite masses and distinct body positions
Vector2 gravitational_acceleration(const Body& body_a, const Body& body_b);
