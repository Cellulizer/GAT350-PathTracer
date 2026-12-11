#include "Scene.h"
#include "Random.h"
#include <iostream>
namespace nu
{
	void Scene::Render(FrameBuffer& framebuffer, Camera& camera, size_t numSamples)
	{
		if (numSamples < 1) numSamples = 1;
		for (int y = 0; y < framebuffer.GetHeight(); y++)
		{
			std::cout << "Row : " << y << '\n';
			for (int x = 0; x < framebuffer.GetWidth(); x++)
			{
				// Accumulate the color contributions for this pixel.
				glm::vec3 color{ 0.0f, 0.0f, 0.0f };

				for (size_t i = 0; i < numSamples; i++)
				{
					// Get a random location within the pixel for this sample.
					glm::vec2 offset{ Random::GetFloat(), Random::GetFloat() }; // TODO: Replace with random values.

					// Convert pixel coordinates to normalized UV coordinates.
					float u = (x + offset.x) / framebuffer.GetWidth();
					float v = 1.0f - ((y + offset.y) / framebuffer.GetHeight());
					glm::vec2 uv{ u, v };

					// Generate a ray from the camera through the viewport.
					Ray ray = camera.GetRay(uv);

					// Trace the ray and add its color to the pixel's accumulated color.
					color += Trace(ray, 10); // TODO: Replace with a call to Trace().
				}

				// Average the accumulated sample colors.
				glm::vec3 pixelColor = color / (float)numSamples; // TODO: Divide color by numSamples.

				// Set the framebuffer pixel.
				framebuffer.SetPixel(x, y, pixelColor);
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

	glm::vec3 Scene::Trace(const Ray& ray, int depth)
	{
		if (depth == 0) return { 0.0f, 0.0f, 0.0f };

		// find the closest object intersected by this ray
		HitRecord record;
		bool hit = false;
		float closest = std::numeric_limits<float>::infinity();

		for (auto& object : m_objects)
		{
			if (object->Hit(ray, 0.01f, closest, record))
			{
				closest = record.t;
				hit = true;
			}
		}

		// get color from ray
		if (hit)
		{
			glm::vec3 attenuation;
			Ray scatter;

			if (record.material->Scatter(ray, record, attenuation, scatter))
				return attenuation * Trace(scatter, depth - 1);

			return record.material->GetEmission();
		}

		return GetSkyColor(ray);
	}
}
