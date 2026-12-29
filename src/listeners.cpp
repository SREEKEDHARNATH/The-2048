#include "listeners.h"
#include "SDL_events.h"
#include "SDL_keyboard.h"
#include "SDL_keycode.h"
#include "SDL_mouse.h"
#include "SDL_scancode.h"

bool keys[SDL_NUM_SCANCODES];
bool prvkeys[SDL_NUM_SCANCODES];

void tKReg(SDL_KeyboardEvent key){
    if (key.keysym.scancode > 0 && key.keysym.scancode < SDL_NUM_SCANCODES){
        keys[key.keysym.scancode]=(key.state==SDL_PRESSED);
    }
}
bool tKIsPr(SDL_KeyCode k){
    return tKIsPr(SDL_GetScancodeFromKey(k));
}
bool tKIsPr(SDL_Scancode sc){
    if (sc > 0 && sc < SDL_NUM_SCANCODES){
        return keys[sc] && !prvkeys[sc];
    }
    return false;
}
bool tKIsDo(SDL_KeyCode k){
    return tKIsDo(SDL_GetScancodeFromKey(k));
}
bool tKIsDo(SDL_Scancode sc){
    if (sc > 0 && sc < SDL_NUM_SCANCODES){
        return keys[sc];
    }
    return false;
}
void tKUpdate(){
    for (int i=1;i<SDL_NUM_SCANCODES;i++){
        prvkeys[i]=keys[i];
    }
}

int x=0;
int y=0;
float scrlx=0;
float scrly=0;
bool buttons[3];
bool prvbuttons[3];

void tMReg(SDL_MouseMotionEvent m){
    x=m.x;
    y=m.y;
}
void tMReg(SDL_MouseWheelEvent w){
    scrlx=w.preciseX;
    scrly=w.preciseY;

    if (w.direction == SDL_MOUSEWHEEL_FLIPPED){
        scrlx*=-1;
        scrly*=-1;
    }
}
void tMReg(SDL_MouseButtonEvent b){
    if (b.button > 0 && b.button < 4){
        buttons[b.button-1]=(b.state==SDL_PRESSED);
    }
}
bool tMIsPr(int b){
    if (b > 0 && b < 4){
        return buttons[b-1] && !prvbuttons[b-1];
    }
    return false;
}
bool tMIsDo(int b){
    if (b > 0 && b < 4){
        return buttons[b-1];
    }
    return false;
}
int tMGetX(){
    return x;
}
int tMGetY(){
    return y;
}
float tMGetScrlx(){
    return scrlx;
}
float tMGetScrly(){
    return scrly;
}
SDL_Rect tMGetRect(){
    return {x,y,1,1};
}
void tMUpdate(){
    for (int i=0;i<3;i++){
        prvbuttons[i]=buttons[i];
    }
    scrlx=0;
    scrly=0;
}