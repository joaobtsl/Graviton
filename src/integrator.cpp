#include "integrator.hpp"

#include "vector2.hpp"

// returns the updated velocity of a body using the explicit Euler method
Vector2 update_velocity(Vector2 velocity, Vector2 acceleration, double time_step) {
    Vector2 new_velocity{velocity.x, velocity.y};

    new_velocity.x = velocity.x + acceleration.x * time_step;
    new_velocity.y = velocity.y + acceleration.y * time_step;
    
    return new_velocity;
}


// returns the updated postion of a body using the explicit Euler method
Vector2 update_position(Vector2 position, Vector2 velocity, double time_step) {
    Vector2 new_position{position.x, position.y};

    new_position.x = position.x + velocity.x * time_step;
    new_position.y = position.y + velocity.y * time_step;

    return new_position;
}
