#pragma once
#include "Material.h"
namespace nu
{
	class Lambertian : public Material
	{
	public:
		Lambertian(const glm::vec3& albedo) :
			Material{ albedo }
		{
		}

		bool Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const override;
	};
}