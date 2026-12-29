#include "app.h"
#include "SDL.h"
#include "SDL_events.h"
#include "SDL_keycode.h"
#include "SDL_render.h"
#include "SDL_timer.h"
#include "SDL_video.h"
#include "SDL_image.h"
#include "SDL_ttf.h"
#include "SDL_mixer.h"
#include "api.h"
#include "listeners.h"
#include <iostream>
#include <random>

SDL_Window* window=NULL;
SDL_Renderer* renderer=NULL;
bool tInit();

enum TYPE{
    Z,//None
    T,//Two
    F,//Four
    E,//Eight
    ST,//Sixteen
    TT,//Thirty Two
    SF,//Sizty Four
    OTE,//128
    TFS,//256
    FTW,//512
    OTTF,//1024
    TTFE//2048
};

struct block{
    tImage i;
    TYPE t=TYPE::Z;
    tText te;
};

std::string getText(TYPE t){
    switch (t) {
        case T:
            return "2";
        case F:
            return "4";
        case E:
            return "8";
        case ST:
            return "16";
        case TT:
            return "32";
        case SF:
            return "64";
        case OTE:
            return "128";
        case TFS:
            return "256";
        case FTW:
            return "512";
        case OTTF:
            return "1024";
        case TTFE:
            return "2048";
        default:
            return "";
    }
}

TYPE getType(std::string t){
    if (t == "2"){
        return T;
    }
    else if (t == "4"){
        return F;
    }
    else if (t == "8"){
        return E;
    }
    else if (t == "16"){
        return ST;
    }
    else if (t == "32"){
        return TT;
    }
    else if (t == "64"){
        return SF;
    }
    else if (t == "128"){
        return OTE;
    }
    else if (t == "256"){
        return TFS;
    }
    else if (t == "512"){
        return FTW;
    }
    else if (t == "1024"){
        return OTTF;
    }
    else if (t == "2048"){
        return TTFE;
    }
    else {
        return Z;
    }
}

template<int size>class game{
    tImage bg;
    SDL_Rect bgr[size][size];
    block blocks[size][size];
    std::mt19937 gen;
    std::uniform_int_distribution<int>dist;

    public:
        game(){
            std::random_device rd;
            std::mt19937 genr(rd());
            std::uniform_int_distribution<int> distr(0,((size*size)-1));
            gen=genr;
            dist=distr;

            bg.set(64, 30, 22,64,64);
            int startw=300,starth=50;
            int w=startw,h=starth,gap=12;
            for (auto& bb : bgr){
                for (auto& b : bb){
                    b.w=bg.r.w;
                    b.h=bg.r.h;
                    b.x=w;
                    b.y=h;
                    w+=64+gap;
                    if ((w-startw) >= (size*(64+gap))){
                        w=startw;
                        h+=64+gap;
                    }
                }
            }
        }
        void draw(){
            std::cout << dist(gen) << "\n";
            for (auto& bb : bgr){
                for (auto& b : bb){
                    bg.r=b;
                    bg.draw();
                }
            }
        }
};
void tRun(){
    if (!tInit()){
        std::cerr << SDL_GetError() << "\n";
        return;
    }

    tFont f("assets/font.ttf");
    tImage img(255,0,0);
    tText txt(&f,"Hello World");
    game<8> g;
    SDL_Event e;
    bool running=true;

    SDL_ShowWindow(window);
    while (running){
        while (SDL_PollEvent(&e)){
            switch (e.type) {
                case SDL_QUIT:
                    running=false;
                    break;;
                case SDL_KEYUP:
                case SDL_KEYDOWN:
                    tKReg(e.key);
                    break;
                case SDL_MOUSEMOTION:
                    tMReg(e.motion);
                    break;
                case SDL_MOUSEWHEEL:
                    tMReg(e.wheel);
                    break;
                case SDL_MOUSEBUTTONUP:
                case SDL_MOUSEBUTTONDOWN:
                    tMReg(e.button);
                    break;
            }
        }

        if (tKIsPr(SDLK_ESCAPE)){
            running=false;
        }

        SDL_RenderClear(renderer);
        g.draw();
        SDL_RenderPresent(renderer);

        tKUpdate();
        tMUpdate();
        SDL_Delay(16);
    }
}

bool tInit(){
    int img_flags=IMG_INIT_PNG | IMG_INIT_JPG;
    int sound_flags=MIX_INIT_MP3;
    if (SDL_Init(SDL_INIT_EVERYTHING)){
        return false;
    }
    if ((IMG_Init(img_flags) & img_flags) != img_flags){
        return false;
    }
    if ((Mix_Init(sound_flags) & sound_flags) != sound_flags){
        return false;
    }
    if (Mix_OpenAudio(MIX_DEFAULT_FREQUENCY, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024)){
        return false;
    }
    if (TTF_Init()){
        return false;
    }
    if (!(window = SDL_CreateWindow(tGetTitle(), SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED, tGetW(), tGetH(), SDL_WINDOW_HIDDEN))){
        return false;
    }
    if (!(renderer = SDL_CreateRenderer(window, -1, 0))){
        return false;
    }
    return true;
}
void tQuit(){
    if (renderer){
        SDL_DestroyRenderer(renderer);
        renderer=NULL;
    }
    if (window){
        SDL_DestroyWindow(window);
        window=NULL;
    }
    Mix_CloseAudio();
    Mix_Quit();
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
}
SDL_Window* tGetWindow(){
    return window;
}
SDL_Renderer* tGetRenderer(){
    return renderer;
}
int tGetW(){
    return 1280;
}
int tGetH(){
    return 720;
}
const char* tGetTitle(){
    return "The 2048";
}