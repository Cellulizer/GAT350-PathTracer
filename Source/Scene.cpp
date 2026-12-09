#include "Scene.h"

namespace nu
{
	void Scene::Render(FrameBuffer& framebuffer, Camera& camera)
	{
		for (int y = 0; y < framebuffer.GetHeight(); y++)
		{
			for (int x = 0; x < framebuffer.GetWidth(); x++)
			{
				float u = (x + 0.5f) / framebuffer.GetWidth();
				float v = 1 - ((y + 0.5f) / framebuffer.GetHeight());
				glm::vec2 uv{ u, v };
				Ray ray = camera.GetRay(uv);
				HitRecord rec;
				bool validIntersection = false;
				float closestT = 1000.0f;
				for(auto& obj : m_objects)
				{
					if (obj->Hit(ray, 0.0f, closestT, rec))
					{
						closestT = rec.t;
						validIntersection = true;
					}
				}

				glm::vec3 color = (validIntersection) ? rec.color : GetSkyColor(ray);
				framebuffer.SetPixel(x, y, color);
			}
		}
	}

	void Scene::AddObject(std::unique_ptr<Object> object)
	{
		m_objects.push_back(std::move(object));
	}

	glm::vec3 Scene::GetSkyColor(const Ray& ray) const
	{
		glm::vec3 direction = glm::normalize(ray.direction);
		float t = (direction.y + 1.0f) * 0.5f;

		glm::vec3 white{ 1.0f, 1.0f, 1.0f };
		glm::vec3 blue{ 0.5f, 0.7f, 1.0f };

		// linearly interpolate between white and blue using t.
		return glm::mix(m_skyBottom, m_skyTop, t);
	}
}
