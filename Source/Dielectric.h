#pragma once
#include "Material.h"

namespace nu
{
    class Dielectric : public Material
    {
    public:
        Dielectric(const glm::vec3& albedo, float refractiveIndex) :
            Material{ albedo },
            m_refractiveIndex{ glm::max(refractiveIndex, 1.0f) }
        {
        }

        bool Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const override;

    private:
        float m_refractiveIndex{ 1.0f };
    };
}