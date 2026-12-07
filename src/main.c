#include <SDL3/SDL.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>

#define WIDTH 100
#define HEIGHT 200
#define SCALE 4
uint32_t frameBuffer[WIDTH * HEIGHT];
const double targetFrameRate = 1.0f/60.0f; //Desired framerate - 60 fps
const int verticalDiffusion = 2;
const int horizontalDiffusion = 2;
const int heatLoss = 2;


uint8_t fireBuffer[WIDTH * HEIGHT];
uint32_t firePalette[] = {
    0x000000, //  0 - black
    0x070000, //  1
    0x0F0000, //  2
    0x170000, //  3
    0x1F0000, //  4
    0x2B0000, //  5
    0x370000, //  6
    0x430000, //  7
    0x530000, //  8
    0x630000, //  9

    0x730400, // 10 - deep red
    0x830800, // 11
    0x930C00, // 12
    0xA31000, // 13
    0xB71800, // 14
    0xC72000, // 15

    0xD72A00, // 16 - red-orange
    0xE73400, // 17
    0xF13E00, // 18
    0xF94A00, // 19
    0xFF5600, // 20
    0xFF6400, // 21

    0xFF7200, // 22 - orange
    0xFF8000, // 23
    0xFF9000, // 24
    0xFFA000, // 25
    0xFFB000, // 26
    0xFFC000, // 27

    0xFFD000, // 28 - amber/yellow
    0xFFDC18, // 29
    0xFFE838, // 30
    0xFFF05A, // 31
    0xFFF47A, // 32

    0xFFF89A, // 33 - pale yellow
    0xFFFBB8, // 34
    0xFFFDD8, // 35
    0xFFFFFF  // 36 - white hot
};
const size_t pallateSize = sizeof(firePalette) / sizeof(firePalette[0]);

uint32_t *index_frame_buffer(size_t x, size_t y) {
    return &(frameBuffer[y * WIDTH + x]);
}

uint8_t *index_fire_buffer(size_t x, size_t y) {
    return &(fireBuffer[y * WIDTH + x]);
}

int rand_in_range(int min, int max) { //min, max inclusive
    return min + rand() % (max - min + 1);
}

void heat_bottom(void) {

    for(size_t x = 0; x < WIDTH; x++) {
        uint8_t *packet = index_fire_buffer(x, HEIGHT - 1);
        *packet = pallateSize - 1; //Set to max heat
    }

    return;
}

void zero_fire_buffer(void) {
    for(size_t i = 0; i < WIDTH * HEIGHT; i++) {
        fireBuffer[i] = 0;
    }
    return;
}


void update_fire(void) {

    for(size_t y = 0; y < HEIGHT; y++) {
        for(size_t x = 0; x < WIDTH; x++) {

            int newXDelta = rand_in_range(-horizontalDiffusion, horizontalDiffusion);
            int newYDelta = rand_in_range(0, verticalDiffusion);
            int heatLossDelta = rand_in_range(0, heatLoss);

            int newX = x + newXDelta;
            int newY = y - newYDelta;

            uint8_t *packet = index_fire_buffer(x, y);
            uint8_t *packetNew = index_fire_buffer(newX, newY);


            if(0 > newX || newX >= WIDTH) {
                continue;

            } else if(0 > newY || newY >= HEIGHT) {
                continue;
            
            } else if(heatLossDelta > *packet) {
                continue;

            } else {

                //printf("Moved [%zu, %zu] to [%lld, %lld]\n", x, y, newX, newY);
                int newHeat = (*packet - heatLossDelta);
                *packetNew = newHeat;
            }

        }
    }

    return;
}


void update_framebuffer(void) {
    for(size_t i = 0; i < WIDTH * HEIGHT; i++) {

        uint8_t fireIndex = fireBuffer[i];
        //printf("%d\n", fireIndex);

        frameBuffer[i] = firePalette[fireIndex];
    }

    return;
}

int main(void) {

    //Init
    bool running = true;
    if(!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "SDL Init failure: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Framebuffer", WIDTH * SCALE, HEIGHT * SCALE, 0);
    if(!window) {
        fprintf(stderr, "SDL Window failure: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);
    if(!renderer) {
        fprintf(stderr, "SDL Renderer failure: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Texture *texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
    if(!texture) {
        fprintf(stderr, "SDL Texture failure: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);



    zero_fire_buffer();
    while(running) {

        uint64_t start = SDL_GetPerformanceCounter(); //Start of frame - hardware counter
        SDL_Event event;
        
        while(SDL_PollEvent(&event)) {
            if(event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }


        //Framebuffer manipulation
        heat_bottom();
        update_framebuffer();
        update_fire();

        //Texture update
        SDL_UpdateTexture(texture, NULL, frameBuffer, WIDTH * sizeof(uint32_t)); //Update framebuffer with texture


        //Display framebuffer in renderer
        SDL_RenderClear(renderer); //Clear renderer
        SDL_RenderTexture(renderer, texture, NULL, NULL); //Load texture
        SDL_RenderPresent(renderer); //Display texture



        //Framerate cap
        uint64_t end = SDL_GetPerformanceCounter(); //End of frame - hardware counter
        double elapsed = (double)(end - start) / (double)SDL_GetPerformanceFrequency();


        if(elapsed < targetFrameRate) {
            SDL_Delay((targetFrameRate - elapsed) * 1000); //Sleep until reach target for target fps (x1000 due to milliseconds)
        }

    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}




