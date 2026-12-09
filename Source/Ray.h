#pragma once
#include <glm/glm.hpp>
namespace nu
{
	struct Ray
	{
		glm::vec3 origin{ 0.0f };
		glm::vec3 direction{ 0.0f };

		Ray() = default;
		Ray(const glm::vec3& origin, const glm::vec3& direction) {
			this->origin = origin;
			this->direction = direction;
			}

		const glm::vec3& At(float t) const { return origin + direction * t; }
		const glm::vec3& operator *(float t) const { return origin + direction * t; }
	};

	struct HitRecord
	{
		glm::vec3 point;
		glm::vec3 normal;
		float t;

		glm::vec3 color;
	};
}