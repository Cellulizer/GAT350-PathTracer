#include "Renderer.h"
#include "FrameBuffer.h"
#include "Ray.h"
#include "Camera.h"
#include "Scene.h"
#include "Sphere.h"
#include "Plane.h"
#include "Lambertian.h"
#include "Metal.h"
#include "Dielectric.h"
#include "Emissive.h"
#include <cstdlib>
#include <glm/glm.hpp>
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_events.h>
#include <iostream>

int main()
{
	constexpr int WIDTH = 800;
	constexpr int HEIGHT = 600;

	float aspectRatio = (float)WIDTH / HEIGHT;
	nu::Renderer renderer;
	nu::Camera camera(aspectRatio);
	nu::Scene scene;

	if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
	{
		SDL_Log("Renderer initialization failed: %s", SDL_GetError());
		return 1;
	}

	nu::FrameBuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);
	bool quit = false;

	auto glassMaterial = std::make_shared<nu::Dielectric>(glm::vec3{ 1.0f, 1.0f, 2.0f }, 2.5f);
	auto whiteLightMaterial = std::make_shared<nu::Emissive>(glm::vec3{ 1.0f, 1.0f, 1.0f }, 4.5f);
	auto metalMaterial = std::make_shared<nu::Metal>(glm::vec3{ 0.0f, 0.0f, 0.4f }, 0.3f);
	auto lambertianMaterial = std::make_shared<nu::Lambertian>(glm::vec3{ 1.0f, 0.52f, 1.0f });

	scene.AddObject(std::make_unique<nu::Sphere>(glm::vec3{ -3.0f, 0.0f, -3.0f }, 2.0f, glassMaterial));
	scene.AddObject(std::make_unique<nu::Sphere>(glm::vec3{ -1.0f, 4.0, -6.0f }, 1.5f, whiteLightMaterial));
	scene.AddObject(std::make_unique<nu::Sphere>(glm::vec3{ 1.0f, 0.0f, -3.0f }, 1.0f, metalMaterial));
	scene.AddObject(std::make_unique<nu::Sphere>(glm::vec3{ 3.0f, 1.0f, -3.0f }, 0.5f, lambertianMaterial));

	// add ground plane
	auto groundMaterial = std::make_shared<nu::Lambertian>(glm::vec3{ 0.5f, 0.5f, 0.5f });
	scene.AddObject(std::make_unique<nu::Plane>(glm::vec3{ 0.0f, -2.0f, 0.0f }, glm::vec3{ 0.0f, 1.0f, 0.0f }, groundMaterial));

	scene.Render(framebuffer, camera, 1);


	while (!quit)
	{
		SDL_Event event;

		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
				quit = true;

			if (event.type == SDL_EVENT_KEY_DOWN &&
				event.key.scancode == SDL_SCANCODE_ESCAPE)
				quit = true;
		}

		if (quit)
			break;

		// Clear the framebuffer to black.
		//framebuffer.Clear();

		framebuffer.Update();

		renderer.Present(framebuffer.GetTexture());
	}
	return 0;
}