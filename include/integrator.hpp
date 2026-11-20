#pragma once

#include "vector2.hpp"


// declarations
Vector2 update_velocity(Vector2 velocity, Vector2 acceleration, double time_delta);
Vector2 update_position(Vector2 position, Vector2 velocity, double time_delta);
