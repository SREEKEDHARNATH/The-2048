#include "api.h"
#include "SDL_error.h"
#include "SDL_image.h"
#include "SDL_pixels.h"
#include "SDL_render.h"
#include "SDL_surface.h"
#include "app.h"
#include <iostream>
#include <memory>

tImage::tImage(){

}
tImage::tImage(const char* img,bool autoS){
    set(img,autoS);
}
tImage::tImage(Uint8 re,Uint8 g,Uint8 b,int w,int h,bool autoS){
    set(re,b,g,w,h,autoS);
}
tImage::tImage(SDL_Texture* t,bool autoS){
    set(t,autoS);
}
void tImage::set(const char* img,bool autoS){
    auto i = IMG_LoadTexture(tGetRenderer(), img);
    if (!i){
        std::cerr << IMG_GetError() << "\n";
        return;
    }
    ptr.reset(i,SDL_DestroyTexture);
    if (autoS){
        autoset();
    }
}
void tImage::set(Uint8 re,Uint8 g,Uint8 b,int w,int h,bool autoS){
    auto surf = SDL_CreateRGBSurface(0, w, h, 32, 0, 0, 0, 0);
    if (!surf){
        std::cerr << SDL_GetError() << "\n";
        return;
    }
    auto color = SDL_MapRGB(surf->format, re,g,b);
    if (!color){
        SDL_FreeSurface(surf);
        std::cerr << SDL_GetError() << "\n";
        return;
    }
    SDL_FillRect(surf, NULL,color);
    auto t = SDL_CreateTextureFromSurface(tGetRenderer(), surf);
    SDL_FreeSurface(surf);
    if (!t){
        std::cerr << SDL_GetError() << "\n";
        return;
    }
    ptr.reset(t,SDL_DestroyTexture);
    if (autoS){
        autoset();
    }
}
void tImage::set(SDL_Texture* t,bool autoS){
    if (t){
        ptr.reset(t,SDL_DestroyTexture);
        if (autoS){
            autoset();
        }
    }
}
void tImage::autoset(){
    if (get().get()){
        SDL_QueryTexture(get().get(), NULL,NULL, &r.w, &r.h);
    }
}
void tImage::draw(){
    if (get().get()){
        if (r.w == 0 || r.h == 0){
            SDL_RenderCopy(tGetRenderer(), get().get(), NULL, NULL);
        }
        else {
            SDL_RenderCopy(tGetRenderer(),get().get(),NULL,&r);
        }
    }
}
std::shared_ptr<SDL_Texture> tImage::get(){
    return ptr;
}