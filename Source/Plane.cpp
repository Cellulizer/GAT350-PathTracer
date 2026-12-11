#include "Plane.h"
#include "Intersection.h"

namespace nu
{
	bool Plane::Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
	{
		float t = 0.0f;
		if (!Intersection::RayPlane(ray, m_position, m_normal, tMin, tMax, t)) return false;
		hit.t = t;
		hit.point = ray.At(t);
		hit.normal = m_normal;
		hit.material = m_material;
		return true;
	}
}
