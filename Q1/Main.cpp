#include <iostream>
#include <cstdlib>
#include "SDL_image.h"
#include "SDL.h"

using namespace std;

int main(int argv, char** argc)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        cerr << "Unable to initialize SDL: " << SDL_GetError() << endl;

        return -1;
    }

    atexit(SDL_Quit);

    cout << "SDL initialized" << endl;

    SDL_Window* window = SDL_CreateWindow(
        "Blackjack",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        640,
        480,
        SDL_WINDOW_SHOWN
    );

    if (window == nullptr)
    {
        cerr << "Unable to create window: " << SDL_GetError() << endl;

        return -1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    if (renderer == nullptr)
    {
        cerr << "Unable to create renderer: " << SDL_GetError() << endl;

        SDL_DestroyWindow(window);

        return -1;
    }

    SDL_Texture* background = IMG_LoadTexture(renderer, "images/bg.png");

    if (background == nullptr)
    {
        cerr << "Unable to load background: " << IMG_GetError() << endl;

        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);

        return -1;
    }

    SDL_Texture* logo = IMG_LoadTexture(renderer, "images/logo.png");

    if (logo == nullptr)
    {
        cerr << "Unable to load logo: " << IMG_GetError() << endl;

        SDL_DestroyTexture(background);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);

        return -1;
    }

    SDL_Rect logoRect;

    logoRect.x = 105;
    logoRect.y = 94;
    logoRect.w = 430;
    logoRect.h = 168;

    SDL_Texture* playButton = IMG_LoadTexture(renderer, "images/play.png");

    if (playButton == nullptr)
    {
        cerr << "Unable to load play button: " << IMG_GetError() << endl;

        SDL_DestroyTexture(logo);
        SDL_DestroyTexture(background);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);

        return -1;
    }

    SDL_Rect playRect;

    playRect.x = 240;
    playRect.y = 277;
    playRect.w = 160;
    playRect.h = 52;

    bool isRunning = true;
    SDL_Event event;

    while (isRunning)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                isRunning = false;
            }
        }

        SDL_RenderClear(renderer);

        SDL_RenderCopy(renderer, background, nullptr, nullptr);
        SDL_RenderCopy(renderer, logo, nullptr, &logoRect);
        SDL_RenderCopy(renderer, playButton, nullptr, &playRect);

        SDL_RenderPresent(renderer);

        SDL_Delay(16);
    }

    SDL_DestroyTexture(playButton);
    SDL_DestroyTexture(logo);
    SDL_DestroyTexture(background);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    return 0;
}