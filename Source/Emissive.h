#pragma once
#include "Material.h"

namespace nu
{
    class Emissive : public Material
    {
    public:
        Emissive(const glm::vec3& albedo, float intensity = 1) :
            Material{ albedo },
            m_intensity{ intensity }
        {
        }

        // ray that hits emissive material isn't scattered (gets absorbed)
        bool Scatter(const Ray& incident, const HitRecord& hit,
            glm::vec3& attenuation, Ray& scattered) const override
        {
            return false;
        }

        glm::vec3 GetEmission() const override
        {
            return m_albedo * m_intensity;
        }

    private:
        float m_intensity{ 1.0f };
    };
}