#pragma once
#include <vector>
#include <SDL3/SDL.h>
#include <functional>
#include <memory>
#include "SoftRender.h"
#include "Cube.h"



namespace SGL
{
    class Scene
    {
    public:
        void Loop(std::function<void()> update)
        {
            Init();
            while (isRunning)
            {
                FixedUpdate();
                update();
                Update();
                Render();
            }
            End();
        }

        void SetProjection(const Mat4& projection)
        {
            this->projection = projection;
        }

        Model* AddObject()
        {
            return NewObject(std::make_unique<Model>());
        }

    private:
        void Init()
        {
            

            SDL_Init(SDL_INIT_VIDEO);

            window = SDL_CreateWindow("Title", WIDTH * 2, HEIGHT * 2, 0);
            renderer = SDL_CreateRenderer(window, NULL);
            texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
            isRunning = true;
        }

        Model* NewObject(std::unique_ptr<Model> obj)
        {
            Model* ptr = obj.get();
            objs.push_back(std::move(obj));
            return ptr;
        }

        void FixedUpdate()
        {
            while (SDL_PollEvent(&event))
            {
                if (event.type == SDL_EVENT_QUIT)
                {
                    isRunning = false;
                }

                if (event.key.key == SDLK_ESCAPE)
                {
                    isRunning = false;
                }
            }
        }

        void DrawObjects()
        {       
            for (auto i = objs.begin(); i != objs.end(); i++)
            {
                Mat4 finalMatrix = projection * (*i)->transform.GetMatrix();
                (*i)->Draw(finalMatrix);
            }
        }

        void Update()
        {
            Clear();
            DrawObjects();
            SDL_UpdateTexture(texture, NULL, framebuffer, WIDTH * sizeof(uint32_t));
        }

        void Render()
        {
            SDL_RenderClear(renderer);
            SDL_RenderTexture(renderer, texture, NULL, NULL);
            SDL_RenderPresent(renderer);
        }

        void End()
        {
            SDL_DestroyTexture(texture);
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            SDL_Quit();
        }

        bool isRunning;
        SDL_Window *window;
        SDL_Renderer *renderer;
        SDL_Texture *texture;
        SDL_Event event;

        std::vector<std::unique_ptr<Model>> objs;
        Mat4 projection;

    };
}
