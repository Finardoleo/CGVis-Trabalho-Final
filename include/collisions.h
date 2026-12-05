#ifndef COLLISIONS_H
#define COLLISIONS_H

#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>

// Axis-Aligned Bounding Box (AABB) em coordenadas do mundo.
struct AABB
{
    glm::vec3 min;
    glm::vec3 max;
};

// Transforma a AABB de um modelo (bbox_min/bbox_max, em coordenadas do modelo)
// pela matriz Model e devolve a AABB resultante em coordenadas do mundo.
// Os 8 cantos da caixa são transformados e depois se toma o mínimo/máximo
// em cada eixo, o que funciona para qualquer rotação (nas paredes, 90 graus).
AABB AABB_Transform(glm::vec3 bbox_min, glm::vec3 bbox_max, const glm::mat4& model);

// Teste de intersecção AABB x AABB (sobreposição nos 3 eixos).
bool AABB_Intersects(const AABB& a, const AABB& b);

// Teste de intersecção raio x AABB (método das "slabs"). O raio é
// p(t) = origin + t*dir, com t >= 0. Se o raio atinge a caixa, devolve true e
// coloca em t_hit o menor t de entrada na caixa (0 se a origem está dentro).
bool Ray_AABB(glm::vec3 origin, glm::vec3 dir, const AABB& box, float& t_hit);

// Os testes abaixo trabalham no plano do chão (XZ), ignorando a altura: os
// personagens são aproximados por cilindros verticais (círculos vistos de cima).

// Distância entre dois pontos no plano XZ.
float DistanceXZ(glm::vec3 a, glm::vec3 b);

// Teste de intersecção círculo x círculo no plano XZ (cilindro x cilindro):
// há intersecção se a distância entre os centros é menor que a soma dos raios.
// Com raio 0 num deles, vira o teste "ponto dentro do círculo".
bool CirclesIntersectXZ(glm::vec3 center_a, float radius_a, glm::vec3 center_b, float radius_b);

// Distância (no plano XZ) de um ponto até uma AABB: 0 se o ponto está dentro
// dela; senão, a distância até o ponto mais próximo da caixa.
float PointAABBDistanceXZ(glm::vec3 p, const AABB& box);

#endif // COLLISIONS_H
