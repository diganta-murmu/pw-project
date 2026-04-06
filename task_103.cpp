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
    SDL_CreateWindowAndRenderer("Task 3: Colored Collision", 800, 600, 0, &window, &renderer);

    float c1x = 0, c1y = 300, c1r = 40;   // Auto circle
    float c2x = 400, c2y = 100, c2r = 50; // Player circle (The Blue one)

    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) { if (event.type == SDL_EVENT_QUIT) running = false; }

        const bool* keys = SDL_GetKeyboardState(NULL);
        if (keys[SDL_SCANCODE_UP]) c2y -= 5; if (keys[SDL_SCANCODE_DOWN]) c2y += 5;
        if (keys[SDL_SCANCODE_LEFT]) c2x -= 5; if (keys[SDL_SCANCODE_RIGHT]) c2x += 5;

        c1x += 3; if (c1x - c1r > 800) c1x = -c1r;

        float dx = c2x - c1x, dy = c2y - c1y;
        bool collide = (dx*dx + dy*dy) < ((c1r+c2r)*(c1r+c2r));

        // 1. Clear Screen (Black)
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); 
        SDL_RenderClear(renderer);

        // 2. Draw Auto Circle (yellow or Red if colliding)
        if (collide) SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); 
        else SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255); 
        FillCircle(renderer, (int)c1x, (int)c1y, (int)c1r);

        // 3. Draw Player Circle (Blue or Red if colliding)
        if (collide) SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); 
        else SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // PURE BLUE
        FillCircle(renderer, (int)c2x, (int)c2y, (int)c2r);

        SDL_RenderPresent(renderer);
        SDL_Delay(10);
    }
    SDL_Quit();
    return 0;
}