//
// Created by joaob on 03 out. 2026.
//
#include <iostream>
#include <cmath>


// STRUCTS
struct vetor2d
{
    double componenteX;     // componente x
    double componenteY;     // componente y
};


// INTERFACES
double distDoisPontos(vetor2d, vetor2d);        // retorna a distancia de dois pontos
vetor2d vetorDeDeslocamento(vetor2d, vetor2d);  // retorna o valor de deslocamente entre dois pontos
void imprimirVetor(vetor2d);                    // imprime o vetor


// IMPLEMENTAÇÃO
int main() {

    vetor2d parOrdenadoA, parOrdenadoB, vTest;
    double test;

    parOrdenadoA.componenteX = 0; parOrdenadoA.componenteY = 1;
    parOrdenadoB.componenteX = 1; parOrdenadoB.componenteY = 0;
    

    test = distDoisPontos(parOrdenadoA, parOrdenadoB);
    std::cout << test << "\n\n";

    vTest = vetorDeDeslocamento(parOrdenadoB, parOrdenadoA);
    
    imprimirVetor(vTest);

    return 0;
}

// retorna o valor de deslocamente entre dois pontos
vetor2d vetorDeDeslocamento(vetor2d v1, vetor2d v2) {
    
    vetor2d v3;
    v3.componenteX = v2.componenteX - v1.componenteX;
    v3.componenteY = v2.componenteY - v1.componenteY;
    
    return v3;
}

// retorna a distancia de dois pontos
double distDoisPontos(vetor2d v1, vetor2d v2) {

    vetor2d deslocamento = vetorDeDeslocamento(v1, v2);

    return std::sqrt(
        deslocamento.componenteX * deslocamento.componenteX +
        deslocamento.componenteY * deslocamento.componenteY
    );
}

// imprime um vetor
void imprimirVetor(vetor2d v) {

    std::cout << '(' << v.componenteX << ',';
    std::cout << v.componenteY << ')';
}
