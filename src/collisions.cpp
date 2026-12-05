#include "collisions.h"

#include <algorithm>
#include <cmath>
#include <glm/vec4.hpp>

AABB AABB_Transform(glm::vec3 bbox_min, glm::vec3 bbox_max, const glm::mat4& model)
{
    AABB result;
    result.min = glm::vec3( 1e30f);
    result.max = glm::vec3(-1e30f);

    // Percorremos os 8 cantos da caixa: cada bit de 'i' escolhe min ou max.
    for (int i = 0; i < 8; ++i)
    {
        glm::vec4 corner(
            (i & 1) ? bbox_max.x : bbox_min.x,
            (i & 2) ? bbox_max.y : bbox_min.y,
            (i & 4) ? bbox_max.z : bbox_min.z,
            1.0f);

        glm::vec4 w = model * corner;

        result.min = glm::vec3(std::min(result.min.x, w.x),
                               std::min(result.min.y, w.y),
                               std::min(result.min.z, w.z));
        result.max = glm::vec3(std::max(result.max.x, w.x),
                               std::max(result.max.y, w.y),
                               std::max(result.max.z, w.z));
    }
    return result;
}

bool AABB_Intersects(const AABB& a, const AABB& b)
{
    return (a.min.x <= b.max.x && a.max.x >= b.min.x) &&
           (a.min.y <= b.max.y && a.max.y >= b.min.y) &&
           (a.min.z <= b.max.z && a.max.z >= b.min.z);
}

bool Ray_AABB(glm::vec3 origin, glm::vec3 dir, const AABB& box, float& t_hit)
{
    // A caixa é a intersecção de três "faixas" (slabs), uma por eixo. Para
    // cada eixo calculamos o intervalo [t1, t2] em que o raio está dentro da
    // faixa; o raio atinge a caixa se a intersecção dos três intervalos não
    // for vazia.
    float tmin = 0.0f;
    float tmax = 1e30f;

    for (int i = 0; i < 3; ++i)
    {
        if (std::fabs(dir[i]) < 1e-8f)
        {
            // Raio paralelo à faixa: só atinge se a origem já está dentro dela.
            if (origin[i] < box.min[i] || origin[i] > box.max[i])
                return false;
        }
        else
        {
            float t1 = (box.min[i] - origin[i]) / dir[i];
            float t2 = (box.max[i] - origin[i]) / dir[i];
            if (t1 > t2) std::swap(t1, t2);
            tmin = std::max(tmin, t1);
            tmax = std::min(tmax, t2);
            if (tmin > tmax)
                return false;
        }
    }

    t_hit = tmin;
    return true;
}

float DistanceXZ(glm::vec3 a, glm::vec3 b)
{
    const float dx = a.x - b.x;
    const float dz = a.z - b.z;
    return std::sqrt(dx*dx + dz*dz);
}

bool CirclesIntersectXZ(glm::vec3 center_a, float radius_a, glm::vec3 center_b, float radius_b)
{
    return DistanceXZ(center_a, center_b) < radius_a + radius_b;
}

float PointAABBDistanceXZ(glm::vec3 p, const AABB& box)
{
    // Em cada eixo, quanto o ponto está "fora" da caixa (0 se está dentro do
    // intervalo [min, max] daquele eixo).
    const float dx = std::max(std::max(box.min.x - p.x, 0.0f), p.x - box.max.x);
    const float dz = std::max(std::max(box.min.z - p.z, 0.0f), p.z - box.max.z);
    return std::sqrt(dx*dx + dz*dz);
}
