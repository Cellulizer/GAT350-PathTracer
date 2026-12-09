#include "Renderer.h"
#include "FrameBuffer.h"
#include "Ray.h"
#include "Camera.h"
#include "Scene.h"
#include "Sphere.h"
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

	scene.AddObject(std::make_unique<nu::Sphere>(
		glm::vec3{ -1, 0, -10 },
		2.5f,
		glm::vec3{ 0.1, 0.1, 0.1 }
	));
	scene.AddObject(std::make_unique<nu::Sphere>(
		glm::vec3{ 0, 0, -7 },
		1.25f,
		glm::vec3{ 0.4, 0.4, 0.4 }
	));
	scene.AddObject(std::make_unique<nu::Sphere>(
		glm::vec3{ 0.5, 0, -5 },
		0.75f,
		glm::vec3{ 0.8, 0.8, 0.8 }
	));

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
		framebuffer.Clear();

		scene.Render(framebuffer, camera);

		framebuffer.Update();
		renderer.Present(framebuffer.GetTexture());
	}
	return 0;
}