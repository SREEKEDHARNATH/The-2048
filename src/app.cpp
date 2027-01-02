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
#include <cstdlib>
#include <iostream>
#include <map>
#include <random>
#include <utility>
#include <format>

SDL_Window* window=NULL;
SDL_Renderer* renderer=NULL;
bool tInit();

enum TYPE{
    Z=0,//None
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
    bool promoted=false;
    SDL_Rect r;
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
    int coverdist=0;
    int startw=300,starth=50;
    std::map<std::pair<int, int>, block*> map;
    std::uniform_int_distribution<int> dis;
    
    void summonrand(){
        int empty[size*size][2];
        int count=0;
        for (int i=0;i<size;i++){
            for (int j=0;j<size;j++){
                if (blocks[i][j].t == Z){
                    empty[count][0]=i;
                    empty[count][1]=j;
                    count++;
                }
            }
        }
        if (count == 0){
            return;
        }
        std::uniform_int_distribution<int> edist(0,count-1);
        int pick=edist(gen);
        auto randx=empty[pick][0],randy=empty[pick][1];
        auto& b = blocks[randx][randy];
        if (dis(gen) == 2){
            b.t=F;
            b.i.set("assets/images/4.png");
        }
        else {
            b.t=T;
            b.i.set("assets/images/2.png");
        }
        b.i.r=bgr[randx][randy];
        b.promoted=false;
        map[{b.i.r.x,b.i.r.y}]=&b;
    }
    public:
        game(){
            dis = std::uniform_int_distribution<int>(1,3);
            std::random_device rd;
            std::mt19937 genr(rd());
            std::uniform_int_distribution<int> distr(0,size-1);
            gen=genr;
            dist=distr;

            bg.set(64, 30, 22,64,64);
            int w=startw,h=starth,gap=12;
            coverdist=64+gap;
            for (int i=0;i<size;i++){
                for (int j=0;j<size;j++){
                    auto& b = bgr[i][j];
                    b.w=bg.r.w;
                    b.h=bg.r.h;
                    b.x=w;
                    b.y=h;
                    blocks[i][j].i.r=b;
                    blocks[i][j].r=b;
                    blocks[i][j].t=Z;
                    map[{b.x,b.y}]=NULL;
                    w+=64+gap;
                    if ((w-startw) >= (size*(64+gap))){
                        w=startw;
                        h+=64+gap;
                    }
                }
            }

            summonrand();
        }
        void mvleft(){
            bool moved=false;
            for (int i=1;i<size;i++){
                for (int j=0;j<size;j++){
                    auto& bl = blocks[j][i];
                    if (bl.t != Z){
                        int k=i;
                        while (k > 0 && blocks[j][k-1].t == Z){
                            k--;
                        }
                        if (k > 0 && blocks[j][k-1].t == bl.t && !blocks[j][k-1].promoted && bl.t != TTFE){
                            blocks[j][k-1].t=(TYPE)(((int)(bl.t))+1);
                            blocks[j][k-1].i.set(std::format("assets/images/{}.png",getText(blocks[j][k-1].t)).c_str());
                            blocks[j][k-1].i.r=bgr[j][k-1];
                            blocks[j][k-1].promoted=true;
                            bl.t=Z;
                            moved=true;
                        }
                        else if (k != i){
                            blocks[j][k].t=bl.t;
                            blocks[j][k].i.set(std::format("assets/images/{}.png",getText(blocks[j][k].t)).c_str());
                            blocks[j][k].i.r=bgr[j][k];
                            bl.t=Z;
                            moved=true;
                        }
                    }
                }
            }
            for (auto& bb : bgr){
                for (auto& b : bb){
                    map[{b.x,b.y}]=NULL;
                }
            }
            for (auto& bb : blocks){
                for (auto& b : bb){
                    b.promoted=false;
                    if (b.t != Z){
                        map[{b.i.r.x,b.i.r.y}]=&b;
                    }
                }
            }
            if (moved){
                summonrand();
            }
        }
        void mvright(){
            bool moved=false;
            for (int i=size-2;i>=0;i--){
                for (int j=0;j<size;j++){
                    auto& bl = blocks[j][i];
                    if (bl.t != Z){
                        int k=i;
                        while (k < size-1 && blocks[j][k+1].t == Z){
                            k++;
                        }
                        if (k < size-1 && blocks[j][k+1].t == bl.t && !blocks[j][k+1].promoted && bl.t != TTFE){
                            blocks[j][k+1].t=(TYPE)(((int)(bl.t))+1);
                            blocks[j][k+1].i.set(std::format("assets/images/{}.png",getText(blocks[j][k+1].t)).c_str());
                            blocks[j][k+1].i.r=bgr[j][k+1];
                            blocks[j][k+1].promoted=true;
                            bl.t=Z;
                            moved=true;
                        }
                        else if (k != i){
                            blocks[j][k].t=bl.t;
                            blocks[j][k].i.set(std::format("assets/images/{}.png",getText(blocks[j][k].t)).c_str());
                            blocks[j][k].i.r=bgr[j][k];
                            bl.t=Z;
                            moved=true;
                        }
                    }
                }
            }
            for (auto& bb : bgr){
                for (auto& b : bb){
                    map[{b.x,b.y}]=NULL;
                }
            }
            for (auto& bb : blocks){
                for (auto& b : bb){
                    b.promoted=false;
                    if (b.t != Z){
                        map[{b.i.r.x,b.i.r.y}]=&b;
                    }
                }
            }
            if (moved){
                summonrand();
            }
        }
        void mvup(){
            bool moved=false;
            for (int j=1;j<size;j++){
                for (int i=0;i<size;i++){
                    auto& bl = blocks[j][i];
                    if (bl.t != Z){
                        int k=j;
                        while (k > 0 && blocks[k-1][i].t == Z){
                            k--;
                        }
                        if (k > 0 && blocks[k-1][i].t == bl.t && !blocks[k-1][i].promoted && bl.t != TTFE){
                            blocks[k-1][i].t=(TYPE)(((int)(bl.t))+1);
                            blocks[k-1][i].i.set(std::format("assets/images/{}.png",getText(blocks[k-1][i].t)).c_str());
                            blocks[k-1][i].i.r=bgr[k-1][i];
                            blocks[k-1][i].promoted=true;
                            bl.t=Z;
                            moved=true;
                        }
                        else if (k != j){
                            blocks[k][i].t=bl.t;
                            blocks[k][i].i.set(std::format("assets/images/{}.png",getText(blocks[k][i].t)).c_str());
                            blocks[k][i].i.r=bgr[k][i];
                            bl.t=Z;
                            moved=true;
                        }
                    }
                }
            }
            for (auto& bb : bgr){
                for (auto& b : bb){
                    map[{b.x,b.y}]=NULL;
                }
            }
            for (auto& bb : blocks){
                for (auto& b : bb){
                    b.promoted=false;
                    if (b.t != Z){
                        map[{b.i.r.x,b.i.r.y}]=&b;
                    }
                }
            }
            if (moved){
                summonrand();
            }
        }
        void mvdown(){
            bool moved=false;
            for (int j=size-2;j>=0;j--){
                for (int i=0;i<size;i++){
                    auto& bl = blocks[j][i];
                    if (bl.t != Z){
                        int k=j;
                        while (k < size-1 && blocks[k+1][i].t == Z){
                            k++;
                        }
                        if (k < size-1 && blocks[k+1][i].t == bl.t && !blocks[k+1][i].promoted && bl.t != TTFE){
                            blocks[k+1][i].t=(TYPE)(((int)(bl.t))+1);
                            blocks[k+1][i].i.set(std::format("assets/images/{}.png",getText(blocks[k+1][i].t)).c_str());
                            blocks[k+1][i].i.r=bgr[k+1][i];
                            blocks[k+1][i].promoted=true;
                            bl.t=Z;
                            moved=true;
                        }
                        else if (k != j){
                            blocks[k][i].t=bl.t;
                            blocks[k][i].i.set(std::format("assets/images/{}.png",getText(blocks[k][i].t)).c_str());
                            blocks[k][i].i.r=bgr[k][i];
                            bl.t=Z;
                            moved=true;
                        }
                    }
                }
            }
            for (auto& bb : bgr){
                for (auto& b : bb){
                    map[{b.x,b.y}]=NULL;
                }
            }
            for (auto& bb : blocks){
                for (auto& b : bb){
                    b.promoted=false;
                    if (b.t != Z){
                        map[{b.i.r.x,b.i.r.y}]=&b;
                    }
                }
            }
            if (moved){
                summonrand();
            }
        }
        void draw(){
            for (auto& bb : bgr){
                for (auto& b : bb){
                    bg.r=b;
                    bg.draw();
                    map[{b.x,b.y}]=NULL;
                }
            }
            
            for (auto& bb : blocks){
                for (auto& b : bb){
                    if (b.t!=Z){
                        map[{b.i.r.x,b.i.r.y}]=&b;
                        b.i.draw();
                        b.promoted=false;
                    }
                }
            }
        }
};
#define tsize 8
void move(game<tsize>& g,float secs=2){
    bool left=false,right=false,up=false,down=false;

    static int startx=0,starty=0;
    if (tMIsDo(1)){
        if (tMIsPr(1)){
            startx=tMGetX();
            starty=tMGetY();
        }
        if (std::abs(tMGetX()-startx) >= 100){
            if ((tMGetX()-startx) >= 100){
                right=true;
            }
            else {
                left=true;
            }
            startx=tMGetX();
            starty=tMGetY();
        }
        else if (std::abs(tMGetY()-starty) >= 100){
            if ((tMGetY()-starty) >= 100){
                down=true;
            }
            else {
                up=true;
            }
            startx=tMGetX();
            starty=tMGetY();
        }
    }
    else {
        startx=tMGetX();
        starty=tMGetY();
    }
    
    static Uint64 start=0;
    if ((SDL_GetTicks64()-start) >= (secs*1000)){
        start=SDL_GetTicks64();
        if (tKIsPr(SDLK_LEFT) || left){
            g.mvleft();
        }
        else if (tKIsPr(SDLK_RIGHT) || right){
            g.mvright();
        }
        else if (tKIsPr(SDLK_UP) || up){
            g.mvup();
        }
        else if (tKIsPr(SDLK_DOWN) || down){
            g.mvdown();
        }
        else {
            start=0;
        }
    }
    left=false,right=false,up=false,down=false;
}
void tRun(){
    if (!tInit()){
        std::cerr << SDL_GetError() << "\n";
        return;
    }

    tFont f("assets/font.ttf");
    tImage img(255,0,0);
    tText txt(&f,"Hello World");
    game<tsize> g;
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
        move(g,1);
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