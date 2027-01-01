/*
 * Copyright (C) 2021, 2026 Linosh K M
 *
 * This file is part of Nuked-SC55-GUI-Float (Originally Nuked-SC55).
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

#include "remote_control.h"
#include "common/path_util.h"
#include <SDL.h>

const SDL_Rect remote_button_regions[32] = {
    { 40,  46, 40, 40}, // ALL
    {101,  46, 40, 40}, // MUTE
    {223,  46, 40, 40}, // POWER
    { 40, 114, 38, 38}, // PART L
    {101, 114, 38, 38}, // PART R
    {163, 114, 38, 38}, // INST L
    {224, 114, 38, 38}, // INST R
    { 40, 180, 38, 38}, // LEVEL L
    {101, 180, 38, 38}, // LEVEL R
    {163, 180, 38, 38}, // REVERB L
   {224, 180, 38, 38}, // REVERB R
   { 40, 246, 38, 38}, // SONG L
   {101, 246, 38, 38}, // SONG R
   {163, 246, 38, 38}, // TEMPO L
   {224, 246, 38, 38}, // TEMPO R
   { 40, 323, 38, 38}, // STOP
   {101, 323, 38, 38}, // PLAY
   {163, 323, 38, 38}, // REW
   {224, 323, 38, 38}, // FF
   {  0,   0,  0,  0},
   {  0,   0,  0,  0},
   {  0,   0,  0,  0},
   {  0,   0,  0,  0},
   {  0,   0,  0,  0},
   {  0,   0,  0,  0},
   {  0,   0,  0,  0},
   {  0,   0,  0,  0},
   {  0,   0,  0,  0},
   {  0,   0,  0,  0},
   {  0,   0,  0,  0},
   {  0,   0,  0,  0},
   {  0,   0,  0,  0},
};

bool RemoteControl::setupRemote()
{
    std::filesystem::path base_path = common::GetProcessPath().parent_path();

    if (std::filesystem::exists(base_path / "../share/nuked-sc55"))
        base_path = base_path / "../share/nuked-sc55";

    int screen_width = 300;
    int screen_height = 480;

    m_image = SDL_LoadBMP((const char*)(base_path / "rc_background.bmp").u8string().c_str());
    if (!m_image)
        return false;

    m_window = SDL_CreateWindow("Remote Control",
                                SDL_WINDOWPOS_UNDEFINED,
                                SDL_WINDOWPOS_UNDEFINED,
                                screen_width,
                                screen_height,
                                SDL_WINDOW_SHOWN);
    if (!m_window)
        return false;

    m_renderer = SDL_CreateRenderer(m_window, -1, 0);
    if (!m_renderer)
        return false;

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "BEST");

    m_background = SDL_CreateTextureFromSurface(m_renderer, m_image);
    if (!m_background)
        return false;

    srcrect.x =    0;
    srcrect.y =    0;
    srcrect.w =  300;
    srcrect.h =  480;

    return true;
}

void RemoteControl::renderRemote()
{
    SDL_RenderCopy(m_renderer, m_background, &srcrect, NULL);
    SDL_RenderPresent(m_renderer);
}

void RemoteControl::destroyRemote()
{
    SDL_DestroyTexture(m_background);
    m_background = nullptr;
    SDL_DestroyRenderer(m_renderer);
    m_renderer = nullptr;
    SDL_DestroyWindow(m_window);
    m_window = nullptr;
}

void RemoteControl::processSDLInput(const SDL_Event& sdl_event)
{
    // Do not respond if not acting on the window
    switch (sdl_event.type)
    {
        case SDL_MOUSEBUTTONUP:
        case SDL_MOUSEBUTTONDOWN:
        case SDL_MOUSEMOTION:        
        case SDL_MOUSEWHEEL:        
        case SDL_KEYDOWN:
        case SDL_KEYUP:
            if (sdl_event.key.windowID != SDL_GetWindowID(m_window))
            {
                return;
            }
            break;
        case SDL_WINDOWEVENT:
            if (sdl_event.window.windowID != SDL_GetWindowID(m_window))
            {
                return;
            }
            break;
        default:
            break;
    }

    switch (sdl_event.type)
    {
        case SDL_MOUSEBUTTONUP:
        if (sdl_event.button.button == SDL_BUTTON_LEFT)
        {
            int32_t x = sdl_event.button.x;
            int32_t y = sdl_event.button.y;
            for (int i = 0; i < 32; i++) {
                const SDL_Rect *rect = &remote_button_regions[i];
                if (rect->x == 0 && rect->y == 0 && rect->w == 0 && rect->h == 0) continue;
                if (x >= rect->x && x <= rect->x + rect->w && y >= rect->y && y <= rect->y + rect->h) {
                    message = (i > 1)? ((uint8_t)i + 1) : (uint8_t)i;
                    input_received = true;
                }
            }
        }
        default:
            break;
    }
}

bool RemoteControl::receiveSDLInput()
{
    SDL_Event sdl_event;
    while (SDL_PollEvent(&sdl_event))
    {
        if (sdl_event.type == SDL_QUIT)
            return false;
        
        processSDLInput(sdl_event);
    }

    return true;
}
