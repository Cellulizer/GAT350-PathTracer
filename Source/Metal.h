#pragma once
#include "Material.h"
namespace nu
{
	class Metal : public Material
	{
	public:
		Metal(const glm::vec3& albedo, float fuzz) :
			Material{ albedo },
			m_fuzz{ glm::clamp(fuzz, 0.0f, 1.0f) }
		{
		}

		bool Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const override;

	private:
		float m_fuzz{ 0.0f };
	};
}