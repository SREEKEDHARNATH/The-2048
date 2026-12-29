#pragma once
#include "SDL_render.h"
#include "SDL_video.h"

void tRun();
void tQuit();
SDL_Window* tGetWindow();
SDL_Renderer* tGetRenderer();
int tGetW();
int tGetH();
const char* tGetTitle();