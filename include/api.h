#pragma once

#include "SDL_rect.h"
#include "SDL_render.h"
#include "SDL_ttf.h"
#include <memory>
#include <string>
class tImage{
    std::shared_ptr<SDL_Texture> ptr;
    public:
        SDL_Rect r={0,0,0,0};
        tImage();
        tImage(const char* img,bool autoS=true);
        tImage(Uint8 re,Uint8 g,Uint8 b,int w=32,int h=32,bool autoS=true);
        tImage(SDL_Texture* t,bool autoS=true);
        void set(const char* img,bool autoS=true);
        void set(Uint8 re,Uint8 g,Uint8 b,int w=32,int h=32,bool autoS=true);
        void set(SDL_Texture* t,bool autoS=true);
        void autoset();
        void draw();
        std::shared_ptr<SDL_Texture> get();
};

class tFont{
    std::shared_ptr<TTF_Font> ptr;
    public:
        tFont();
        tFont(const char* name,int ptsize=32);
        tFont(TTF_Font* f);
        void set(const char* name,int ptsize=32);
        void set(TTF_Font* f);
        std::shared_ptr<TTF_Font> get();
};

class tText{
    std::string text;
    tImage i;
    tFont* f;
    public:
        SDL_Rect r={0,0,0,0};
        tText(tFont* font,const char* txt,SDL_Color fg={255,255,255,255});
        void set(const char* txt,SDL_Color fg={255,255,255,255});
        bool setFont(tFont* font);
        void draw();
        std::string get();
};