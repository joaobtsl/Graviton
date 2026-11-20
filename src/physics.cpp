#include "physics.hpp"

constexpr double G = 6.67430e-11;


// returns the gravitational force exerted by B on A
/*
    - caluculamos a distancia pelo vetor de deslocamento
    - calculamos a intensidade pela fórmula da Lei de Gravitacao
    - normalizamos o deslocamente para descobrir o sentido
    - combinamos os dois para obter a forca vetorial em ambas as coordenadas
*/
Vector2 gravitational_force(Body body_a, Body body_b) {
    Vector2 displacement = displacement_vector(body_a.position, body_b.position);
    double separation = magnitude(displacement);
    double intensity = 0;
    
    if (separation != 0) {
        intensity = G * body_a.mass * body_b.mass / (separation * separation);
    }

    Vector2 direction = unit_vector(displacement);

    Vector2 force{0.0, 0.0};
    force.x = direction.x * intensity;
    force.y = direction.y * intensity;

    return force;
}


// returns the acceleration vector of A caused by B
/*
    - calcular a força gravitacional exercida por B em A
    - dividir nos componentes x e y
    - calcular a acelerecao em x e y
*/
Vector2 gravitational_acceleration(Body body_a, Body body_b) {
    Vector2 force = gravitational_force(body_a, body_b);
    
    Vector2 acceleration{0.0, 0.0};

    if (body_a.mass > 0) {
        acceleration.x = force.x / body_a.mass;
        acceleration.y = force.y / body_a.mass;
    }

    return acceleration;
}
