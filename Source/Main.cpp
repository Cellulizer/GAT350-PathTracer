#include "Renderer.h"
#include "FrameBuffer.h"
#include <cstdlib>
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_events.h>

int main()
{
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;

    nu::Renderer renderer;

    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    nu::FrameBuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);

    bool quit = false;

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

        // Generate randomly positioned white pixels.
        for (int i = 0; i < 300; i++)
        {
            framebuffer.SetPixel(
                std::rand() % WIDTH,
                std::rand() % HEIGHT,
                glm::vec3(1.0f)
            );
        }

        // Upload the pixel data to the SDL texture.
        framebuffer.Update();

        // Display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}