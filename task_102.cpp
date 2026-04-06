#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

void FillCircle(SDL_Renderer* renderer, int centerX, int centerY, int radius) {
    int x = radius - 1, y = 0, dx = 1, dy = 1;
    int err = dx - (radius << 1);
    while (x >= y) {
        SDL_RenderLine(renderer, centerX - x, centerY + y, centerX + x, centerY + y);
        SDL_RenderLine(renderer, centerX - y, centerY + x, centerX + y, centerY + x);
        SDL_RenderLine(renderer, centerX - x, centerY - y, centerX + x, centerY - y);
        SDL_RenderLine(renderer, centerX - y, centerY - x, centerX + y, centerY - x);
        if (err <= 0) { y++; err += dy; dy += 2; }
        if (err > 0) { x--; dx += 2; err += dx - (radius << 1); }
    }
}

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window; SDL_Renderer* renderer;
    SDL_CreateWindowAndRenderer("Task 2: Expanding Circle", 800, 600, 0, &window, &renderer);

    float radius = 10.0f;
    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) running = false;
        }

        radius += 1.0f; // Increase size
        // Collision with walls (Center is 400, 300)
        if (400 + radius >= 800 || 400 - radius <= 0 || 300 + radius >= 600 || 300 - radius <= 0) {
            radius = 10.0f;
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0); // Black BG
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);   // yellow Fill
        FillCircle(renderer, 400, 300, (int)radius);

        SDL_RenderPresent(renderer);
        SDL_Delay(10);
    }
    SDL_Quit();
    return 0;
}