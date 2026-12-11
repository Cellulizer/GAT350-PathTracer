#pragma once
#include <glm/glm.hpp>

namespace nu
{
	class Material
	{
	public:
		Material() = default;
		Material(const glm::vec3& albedo) :
			m_albedo{ albedo }
		{
		}
		virtual ~Material() = default;

		// computes the scattered ray and attenuation color
		// returns false if no scattered ray is generated
		virtual bool Scatter(const struct Ray& incident, const struct HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const = 0;

		const glm::vec3& GetAlbedo() const { return m_albedo; }
		virtual glm::vec3 GetEmission() const { return glm::vec3{ 0, 0, 0 }; }

		static float Reflectance(float cosine, float refractionRatio)
		{
			float r0 = (1.0f - refractionRatio) / (1.0f + refractionRatio);
			r0 = r0 * r0;

			return r0 + (1.0f - r0) * glm::pow((1.0f - cosine), 5.0f);
		}

	protected:
		glm::vec3 m_albedo{ 0, 0, 0 }; // surface color
	};
}