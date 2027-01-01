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
#include "common/command_line.h"
#include "common/path_util.h"
#include "common/term_io.h"
#include "config.h"
#include "pipe.h"
#include "remote_control.h"
#include <string>

void printHelp()
{
    constexpr const char* USAGE_STR = R"(Remote Control for the Nuked SC-55 (Supports SC5-55, SC-55mkII, SC-155 only)

Usage: %s [options]

General options:
  -? -h, --help                 Display this information.
  -v, --version                 Display version information.

Pipe options:
  -p, --pipe <named_pipe>       Set the name of the named pipe to be opened by emulator.

)";

    std::string name = common::GetProcessPath().stem().generic_string();
    common::Printf(USAGE_STR, name.c_str());
}

bool parseArguments(int argc, char* argv[], std::string& pipename)
{
    if (argc < 2)
    {
        common::Printf("No arguments passed\n");
        return false;
    }

    common::CommandLineReader reader(argc, argv);

    while (reader.Next())
    {
        if (reader.Any("-p", "--pipe"))
        {
            if (!reader.Next())
            {
                common::Printf("No named pipe passed\n");
                return false;
            }

            pipename = reader.Arg();
        }
        else if (reader.Any("-h", "--help", "-?"))
        {
            printHelp();
            return false;
        }
        else if (reader.Any("-v", "--version"))
        {
            Cfg_WriteVersionInfo(stdout);
            return false;
        }
        else 
        {
            common::Printf("No valid arguments passed\n");
            return false;
        }
    }

    return true;
}

int main(int argc, char* argv[])
{
    std::string named_pipe;
    if (!parseArguments(argc, argv, named_pipe))
        return 2;

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) < 0)
    {
        common::Printf("FATAL ERROR: Failed to initialize SDL: %s.\n", SDL_GetError());
        fflush(stderr);
        return 1;
    }
    RemoteControl rc;
    rc.setupRemote();

    PipeHandler ph;

    ph.openPipe(named_pipe);
    
    bool running = true;
    while(running)
    {
        rc.renderRemote();
        running = rc.receiveSDLInput();

        if(rc.isInputAvailable())
        {
            ph.sendMessage(rc.getMessage());
            rc.resetInput();
        }

        SDL_Delay(16);
    }

    ph.closePipe();

    return 0;
}