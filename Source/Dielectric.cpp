#include "Dielectric.h"
#include "Ray.h"
#include "Random.h"
namespace nu
{

	bool Dielectric::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const
    {
        glm::vec3 direction = glm::normalize(incident.direction);

        // determine whether the ray is entering or exiting
        bool frontFace = glm::dot(direction, hit.normal) < 0.0f;

        // flip the normal if hitting back face
        glm::vec3 normal = frontFace ? hit.normal : -hit.normal;

        float refractionRatio = frontFace ?
            1.0f / m_refractiveIndex : m_refractiveIndex;

        // calculate the cosine and sine of the incident angle
        float cosTheta = glm::clamp(glm::dot(-direction, normal), 0.0f, 1.0f);
        float sinTheta = glm::sqrt(1.0f - cosTheta * cosTheta);

        // determine whether refraction is possible
        bool cannotRefract = refractionRatio * sinTheta > 1.0f;

        glm::vec3 scatterDirection;

        // reflect or refract based on the material properties
        if (cannotRefract || Reflectance(cosTheta, refractionRatio) > Random::GetFloat())
        {
            scatterDirection = glm::reflect(direction, normal);
        }
        else
        {
            scatterDirection = glm::refract(direction, normal, refractionRatio);
        }

        scattered.origin = hit.point;
        scattered.direction = scatterDirection;

        attenuation = m_albedo;

        return true;
    }

}