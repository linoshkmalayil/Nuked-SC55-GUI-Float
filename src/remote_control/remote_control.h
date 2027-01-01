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
#pragma once

#include <SDL.h>

enum {
    ALL      = 0x00,
    MUTE     = 0x01,
    POWER    = 0x03,
    PART_L   = 0x04,
    PART_R   = 0x05,
    INST_L   = 0x06,
    INST_R   = 0x07,
    LEVEL_L  = 0x08,
    LEVEL_R  = 0x09,
    REVERB_L = 0x0A,
    REVERB_R = 0x0B,
    SONG_L   = 0x0C,
    SONG_R   = 0x0D,
    TEMPO_L  = 0x0E,
    TEMPO_R  = 0x0F,
    STOP     = 0x10,
    PLAY     = 0x11,
    REW      = 0x12,
    FF       = 0x13,
};

class RemoteControl
{
    private:
        SDL_Window*   m_window     = nullptr;
        SDL_Renderer* m_renderer   = nullptr;
        SDL_Surface*  m_image      = nullptr;
        SDL_Texture*  m_background = nullptr;

        SDL_Rect srcrect;

        uint8_t message = 0xFF;
        bool input_received = false;

        void processSDLInput(const SDL_Event&);
    public:
        bool setupRemote();
        void renderRemote();
        bool receiveSDLInput();
        void destroyRemote();
        uint8_t getMessage() { return message; }
        bool isInputAvailable() { return input_received; }
        void resetInput() { input_received = false; }
};
