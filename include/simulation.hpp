#pragma once

#include "body.hpp"

#include <vector>

// declarations
void step_euler(std::vector<Body>& bodies, const double dt);
// void validate_state(std::vector<Body>& bodies, const double dt);