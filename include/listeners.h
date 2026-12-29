#pragma once
#include "SDL_events.h"
#include "SDL_keycode.h"
#include "SDL_rect.h"

void tKReg(SDL_KeyboardEvent key);
bool tKIsPr(SDL_KeyCode k);
bool tKIsPr(SDL_Scancode sc);
bool tKIsDo(SDL_KeyCode k);
bool tKIsDo(SDL_Scancode sc);
void tKUpdate();

void tMReg(SDL_MouseMotionEvent m);
void tMReg(SDL_MouseWheelEvent w);
void tMReg(SDL_MouseButtonEvent b);
bool tMIsPr(int b);
bool tMIsDo(int b);
int tMGetX();
int tMGetY();
float tMGetScrlx();
float tMGetScrly();
SDL_Rect tMGetRect();
void tMUpdate();