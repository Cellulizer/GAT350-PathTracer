#pragma once
#include "FrameBuffer.h"
#include "Camera.h"
#include "Object.h"
#include <memory>
namespace nu
{
	class Scene
	{
	public:
		Scene() = default;

		void Render(FrameBuffer& framebuffer, Camera& camera, size_t numSamples = 1);
		void AddObject(std::unique_ptr<Object> object);

	private:
		glm::vec3 GetSkyColor(const Ray& ray) const;
		glm::vec3 Trace(const Ray& ray, int depth);
	private:
		std::vector<std::unique_ptr<Object>> m_objects;
		glm::vec3 m_skyTop{ 0.3f, 0.3f, 0.3f };
		glm::vec3 m_skyBottom{ 0.8f, 0.8f, 0.8f };
	};
}