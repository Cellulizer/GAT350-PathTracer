#include "Sphere.h"
#include "Intersection.h"
namespace nu
{
    bool Sphere::Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
    {
        float t = 0.0f;
        // TODO: Test for a ray-sphere intersection.
        if (!Intersection::RaySphere(ray, m_position, m_radius, tMin, tMax, t)) return false;
        // TODO: Populate the hit record.
        hit.t = t;
        hit.point = ray.At(t);
        hit.normal = (hit.point - m_position) / m_radius;
        hit.material = m_material;
        return true;
    }
}