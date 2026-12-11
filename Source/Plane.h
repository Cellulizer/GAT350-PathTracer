#pragma once
#include "Object.h"
#include <memory>

namespace nu
{
	class Plane : public Object
	{
	public:
		Plane() = default;
		Plane(const glm::vec3& position, const glm::vec3& normal, std::shared_ptr<Material> material) :
			Object{ position, material },
			m_normal{ normal }
		{
		}
		
		bool Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const override;

	private:
		glm::vec3 m_normal;
	};
}