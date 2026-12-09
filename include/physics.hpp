#pragma once

#include "body.hpp"

// declarations
// Requires positive, finite masses and distinct body positions.
Vector2 gravitational_force(const Body& body_a, const Body& body_b);
// Requires positive, finite masses and distinct body positions.
Vector2 gravitational_acceleration(const Body& body_a, const Body& body_b);
