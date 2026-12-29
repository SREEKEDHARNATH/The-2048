#include "api.h"
#include "SDL_error.h"
#include "SDL_image.h"
#include "SDL_mixer.h"
#include "SDL_pixels.h"
#include "SDL_render.h"
#include "SDL_surface.h"
#include "SDL_ttf.h"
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

tFont::tFont(){

}
tFont::tFont(const char* name,int ptsize){
    set(name,ptsize);
}
tFont::tFont(TTF_Font* f){
    set(f);
}
void tFont::set(const char* name,int ptsize){
    auto f = TTF_OpenFont(name, ptsize);

    if (!f){
        std::cerr << TTF_GetError() << "\n";
        return;
    }

    ptr.reset(f,TTF_CloseFont);
}
void tFont::set(TTF_Font* f){
    if (f){
        ptr.reset(f,TTF_CloseFont);
    }
}
std::shared_ptr<TTF_Font> tFont::get(){
    return ptr;
}
tText::tText(){
    
}
tText::tText(tFont* font,const char* txt,SDL_Color fg){
    if (setFont(font)){
        set(txt,fg);
    }
}
void tText::set(const char* txt,SDL_Color fg){
    if (std::string(txt).empty()){
        std::cerr << "Text cannot be empty\n";
        return;
    }
    if (f){
        auto surf = TTF_RenderUTF8_Blended(f->get().get(), txt, fg);
        if (!surf){
            std::cerr << TTF_GetError() << "\n";
            return;
        }
        auto t = SDL_CreateTextureFromSurface(tGetRenderer(), surf);
        SDL_FreeSurface(surf);
        if (!t){
            std::cerr << SDL_GetError() << "\n";
            return;
        }
        i.set(t);
        r=i.r;
        text=txt;
    }
}
bool tText::setFont(tFont* font){
    if (!font){
        std::cerr << "Invalid font pointer\n";
        return false;
    }
    if (!font->get().get()){
        std::cerr << "Invalid font\n";
        return false;
    }
    f=font;
    return true;
}
void tText::draw(){
    i.r=r;
    i.draw();
}
std::string tText::get(){
    return text;
}

tSound::tSound(){

}
tSound::tSound(const char* name){
    set(name);
}
void tSound::set(const char* name){
    auto s = Mix_LoadWAV(name);
    if (!s){
        std::cerr << Mix_GetError() << "\n";
    }
    ptr.reset(s,Mix_FreeChunk);
}
void tSound::setVol(int v){
    if (v >= 0 && v <= 100){
        vol=v;
        Mix_VolumeChunk(get().get(), vol);
    }
}
int tSound::getVol(){
    return vol;
}
void tSound::play(){
    if (get().get()){
        Mix_PlayChannel(-1, get().get(), false);
    }
}
std::shared_ptr<Mix_Chunk> tSound::get(){
    return ptr;
}

tMusic::tMusic(){

}
tMusic::tMusic(const char* name){
    set(name);
}
void tMusic::set(const char* name){
    auto m = Mix_LoadMUS(name);
    if (!m){
        std::cerr << Mix_GetError() << "\n";
        return;
    }
    ptr.reset(m,Mix_FreeMusic);
}
void tMusic::setVol(int v){
    if (v >= 0 && v <= 100){
        vol=v;
        Mix_VolumeMusic(vol);
    }
}
int tMusic::getVol(){
    return vol;
}
void tMusic::play(bool loops){
    if (get().get()){
        Mix_PlayMusic(get().get(), (loops ? 9999 : 0));
        playing=true;
    }
}
void tMusic::pause(){
    if (get().get()){
        if (playing){
            Mix_PauseMusic();
            playing=false;
        }
    }
}
void tMusic::resume(){
    if (get().get()){
        if (!playing){
            Mix_ResumeMusic();
        }
    }
}
void tMusic::halt(){
    if (get().get()){
        if (playing){
            Mix_HaltMusic();
        }
    }
}
std::shared_ptr<Mix_Music> tMusic::get(){
    return ptr;
}