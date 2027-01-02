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
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <random>
#include <string>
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
    std::mt19937 gen;
    std::uniform_int_distribution<int>dist;
    int coverdist=0;
    int startw=300,starth=50;
    std::map<std::pair<int, int>, block*> map;
    std::map<TYPE, bool> firstime;
    std::uniform_int_distribution<int> dis;
    tSound upd;
    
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
        block blocks[size][size];
        int score=0,moves=0;
        bool won=false;
        game() : upd("assets/sounds/upgrade.mp3"){
            reset();
        }
        void reset(){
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
            score=0;
            moves=0;
            won=false;
        }
        bool mvleft(bool change=true){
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
                            if (change){
                                if (getText((TYPE)(((int)(bl.t))+1)) == "2048"){
                                    won=true;
                                }
                                if (!firstime[(TYPE)(((int)(bl.t))+1)] && (TYPE)(((int)(bl.t))+1) != F){
                                    upd.play();
                                    firstime[(TYPE)(((int)(bl.t))+1)]=true;
                                }
                                score+= std::stoi(getText((TYPE)(((int)(bl.t))+1)));
                                blocks[j][k-1].t=(TYPE)(((int)(bl.t))+1);
                                blocks[j][k-1].i.set(std::format("assets/images/{}.png",getText(blocks[j][k-1].t)).c_str());
                                blocks[j][k-1].i.r=bgr[j][k-1];
                                blocks[j][k-1].promoted=true;
                                bl.t=Z;
                            }
                            moved=true;
                        }
                        else if (k != i){
                            if (change){
                                blocks[j][k].t=bl.t;
                                blocks[j][k].i.set(std::format("assets/images/{}.png",getText(blocks[j][k].t)).c_str());
                                blocks[j][k].i.r=bgr[j][k];
                                bl.t=Z;
                            }
                            moved=true;
                        }
                    }
                }
            }
            if (change){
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
                    moves++;
                }
            }
            return moved;
        }
        bool mvright(bool change=true){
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
                            if (change){
                                if (getText((TYPE)(((int)(bl.t))+1)) == "2048"){
                                    won=true;
                                }
                                if (!firstime[(TYPE)(((int)(bl.t))+1)] && (TYPE)(((int)(bl.t))+1) != F){
                                    upd.play();
                                    firstime[(TYPE)(((int)(bl.t))+1)]=true;
                                }
                                score+= std::stoi(getText((TYPE)(((int)(bl.t))+1)));
                                blocks[j][k+1].t=(TYPE)(((int)(bl.t))+1);
                                blocks[j][k+1].i.set(std::format("assets/images/{}.png",getText(blocks[j][k+1].t)).c_str());
                                blocks[j][k+1].i.r=bgr[j][k+1];
                                blocks[j][k+1].promoted=true;
                                bl.t=Z;
                            }
                            moved=true;
                        }
                        else if (k != i){
                            if (change){
                                blocks[j][k].t=bl.t;
                                blocks[j][k].i.set(std::format("assets/images/{}.png",getText(blocks[j][k].t)).c_str());
                                blocks[j][k].i.r=bgr[j][k];
                                bl.t=Z;
                            }
                            moved=true;
                        }
                    }
                }
            }
            if (change){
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
                    moves++;
                }
            }
            return moved;
        }
        bool mvup(bool change=true){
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
                            if (change){
                                if (getText((TYPE)(((int)(bl.t))+1)) == "2048"){
                                    won=true;
                                }
                                if (!firstime[(TYPE)(((int)(bl.t))+1)] && (TYPE)(((int)(bl.t))+1) != F){
                                    upd.play();
                                    firstime[(TYPE)(((int)(bl.t))+1)]=true;
                                }
                                score+= std::stoi(getText((TYPE)(((int)(bl.t))+1)));
                                blocks[k-1][i].t=(TYPE)(((int)(bl.t))+1);
                                blocks[k-1][i].i.set(std::format("assets/images/{}.png",getText(blocks[k-1][i].t)).c_str());
                                blocks[k-1][i].i.r=bgr[k-1][i];
                                blocks[k-1][i].promoted=true;
                                bl.t=Z;
                            }
                            moved=true;
                        }
                        else if (k != j){
                            if (change){
                                blocks[k][i].t=bl.t;
                                blocks[k][i].i.set(std::format("assets/images/{}.png",getText(blocks[k][i].t)).c_str());
                                blocks[k][i].i.r=bgr[k][i];
                                bl.t=Z;
                            }
                            moved=true;
                        }
                    }
                }
            }
            if (change){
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
                    moves++;
                }
            }
            return moved;
        }
        bool mvdown(bool change=true){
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
                            if (change){
                                if (getText((TYPE)(((int)(bl.t))+1)) == "2048"){
                                    won=true;
                                }
                                if (!firstime[(TYPE)(((int)(bl.t))+1)] && (TYPE)(((int)(bl.t))+1) != F){
                                    upd.play();
                                    firstime[(TYPE)(((int)(bl.t))+1)]=true;
                                }
                                score+= std::stoi(getText((TYPE)(((int)(bl.t))+1)));
                                blocks[k+1][i].t=(TYPE)(((int)(bl.t))+1);
                                blocks[k+1][i].i.set(std::format("assets/images/{}.png",getText(blocks[k+1][i].t)).c_str());
                                blocks[k+1][i].i.r=bgr[k+1][i];
                                blocks[k+1][i].promoted=true;
                                bl.t=Z;
                            }
                            moved=true;
                        }
                        else if (k != j){
                            if (change){
                                blocks[k][i].t=bl.t;
                                blocks[k][i].i.set(std::format("assets/images/{}.png",getText(blocks[k][i].t)).c_str());
                                blocks[k][i].i.r=bgr[k][i];
                                bl.t=Z;
                            }
                            moved=true;
                        }
                    }
                }
            }
            if (change){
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
                    moves++;
                }
            }
            return moved;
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
#define tsize 5
std::pair<bool, bool> move(game<tsize>& g,bool forced=false,SDL_KeyCode key=SDLK_UNKNOWN,float secs=2){
    bool left=false,right=false,up=false,down=false;
    if (forced){
        if (key == SDLK_LEFT){
            left=true;
        }
        else if (key == SDLK_RIGHT){
            right=true;
        }
        else if (key == SDLK_UP){
            up=true;
        }
        else if (key == SDLK_DOWN){
            down=true;
        }
        else {
            forced=false;
        }
    }

    static int startx=0,starty=0;
    if (!forced){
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
    }
    bool mvd=false,wait;
    static Uint64 start=0;
    wait=true;
    if ((SDL_GetTicks64()-start) >= (secs*1000)){
        start=SDL_GetTicks64();
        wait=false;
        if ((forced ? false : tKIsPr(SDLK_LEFT)) || left){
            mvd=g.mvleft(!forced);
        }
        else if ((forced ? false : tKIsPr(SDLK_RIGHT)) || right){
            mvd=g.mvright((!forced));
        }
        else if ((forced ? false : tKIsPr(SDLK_UP)) || up){
            mvd=g.mvup((!forced));
        }
        else if ((forced ? false : tKIsPr(SDLK_DOWN)) || down){
            mvd=g.mvdown((!forced));
        }
        else {
            start=0;
            wait=true;
        }
    }
    left=false,right=false,up=false,down=false;
    return {mvd,wait};
}
void tRun(){
    if (!tInit()){
        std::cerr << SDL_GetError() << "\n";
        return;
    }

    tFont f("assets/font.ttf");
    tImage img(255,0,0);
    tText scoretxt(&f,"Score:- ");
    tText score(&f,"0");
    score.r.x = scoretxt.r.w+20;
    tText movestxt(&f,"Moves:- ");
    movestxt.r.y = scoretxt.r.h+20;
    tText moves(&f,"0");
    moves.r.x = movestxt.r.w+20;
    moves.r.y = movestxt.r.y;
    tText status(&f, "Status:- Play");
    status.r.y = movestxt.r.y+50;
    game<tsize> g;
    SDL_Event e;
    bool running=true;
    bool lost=false,played=false;
    tSound winS("assets/sounds/win.mp3");
    tSound loseS("assets/sounds/lose.mp3");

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
        if (std::stoi(score.get()) != g.score){
            score.set(std::to_string(g.score).c_str());
        }
        if (std::stoi(moves.get()) != g.moves){
            moves.set(std::to_string(g.moves).c_str());
        }
        
        if (!g.won && !lost){
            auto s = move(g,false,SDLK_UNKNOWN,0.1);
            if (!s.second && !g.won){
                bool st1=false,st2=false,st3=false,st4=false;
                auto st=move(g,true,SDLK_LEFT,0);
                if (!st.second){
                    st1=!st.first;
                }
                st=move(g,true,SDLK_RIGHT,0);
                if (!st.second){                   st2=!st.first;
                }
                st=move(g,true,SDLK_UP,0);
                if (!st.second){
                    st3=!st.first;
                }
                st=move(g,true,SDLK_DOWN,0);
                if (!st.second){
                    st4=!st.first;
                }
                lost = st1 && st2 && st3 && st4;
            }
        }
        auto st = status.get();
        if (st.find("Play") != st.npos){
            if (g.won){
                status.set("Status:- You Won");
            }
            else if (lost){
                status.set("Status:- You Lost");
            }
        }

        if (tKIsDo(SDLK_r)){
            std::cout << "Are you sure(y/n): ";
            std::string response;
            SDL_HideWindow(window);
            std::getline(std::cin,response);
            SDL_ShowWindow(window);
            if (response == "y" || response == "Y"){
                g.reset();
                lost=false;
                played=false;
                status.set("Status:- Play");    
            }
        }

        bool ctrl = tKIsDo(SDLK_LCTRL) || tKIsDo(SDLK_RCTRL);
        if (ctrl && tKIsPr(SDLK_s)){
            std::ofstream save("save.txt",std::ios::app);
            if (save.is_open()){
                std::cout << "Enter a Name\n";
                std::string response,highest="";
                SDL_HideWindow(window);
                std::getline(std::cin, response);
                if (g.score != 0){
                    int high=0;
                    for (auto& bb : g.blocks){
                        for (auto& b : bb){
                            if (b.t != Z){
                                high = std::max(high, (int)b.t);
                            }
                        }
                    }
                    highest = std::format(" And the Higghest Block is The {} {}", getText((TYPE)high), ((getText((TYPE)high) == "2048") ? std::format(" Which means {} Has Won",response) : ""));
                }
                SDL_ShowWindow(window);
                save << response << " Scored " << score.get() << " In " << moves.get() << " Moves" << highest << "\n";
                save.close();
            }
        }
        if (!played){
            if (g.won){
                winS.play();
                played=true;
            }
            else if (lost){
                loseS.play();
                played=true;
            }
        }
        SDL_RenderClear(renderer);
        g.draw();
        scoretxt.draw();
        score.draw();
        movestxt.draw();
        moves.draw();
        status.draw();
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
    return 854;
}
int tGetH(){
    return 480;
}
const char* tGetTitle(){
    return "The 2048";
}