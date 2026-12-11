#include "Lambertian.h"
#include "Random.h"
#include "Ray.h"
namespace nu
{
    bool Lambertian::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const
    {
        // set direction from normal + random unit sphere
        glm::vec3 direction = hit.normal + Random::OnUnitSphere();
        // prevent a zero-length scattering direction.
        if (glm::dot(direction, direction) < 0.000001f)
        {
            direction = hit.normal;
        }

        // set scattered ray (bounce ray)
        scattered.origin = hit.point;
        scattered.direction = glm::normalize(direction);

        attenuation = m_albedo;

        return true;
    }
}