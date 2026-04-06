#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

void FillCircle(SDL_Renderer* renderer, int centerX, int centerY, int radius) {
    for (int w = 0; w < radius * 2; w++) {
        for (int h = 0; h < radius * 2; h++) {
            int dx = radius - w; // horizontal distance from center
            int dy = radius - h; // vertical distance from center
            if ((dx*dx + dy*dy) <= (radius * radius)) {
                SDL_RenderPoint(renderer, centerX + dx, centerY + dy);
            }
        }
    }
}

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window; SDL_Renderer* renderer;
    SDL_CreateWindowAndRenderer("Task 1: Static Circle", 800, 600, 0, &window, &renderer);

    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) running = false;
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0); // Black BG
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);   // yellow Fill
        FillCircle(renderer, 400, 300, 150);

        SDL_RenderPresent(renderer);
    }
    SDL_Quit();
    return 0;
}