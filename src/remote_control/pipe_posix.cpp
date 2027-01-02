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
#include "pipe.h"
#include <cstring>
#include <fcntl.h>
#include <string>
#include <unistd.h>

#define INVALID_VALUE -1

bool PipeHandler::openPipe(std::string_view named_pipe)
{
    pipe_handle = open(std::string(named_pipe).c_str(), O_WRONLY | O_NONBLOCK);
    if(pipe_handle == INVALID_VALUE)
    {
        fprintf(stderr, "Failed to open named pipe: %s\n", std::string(named_pipe).c_str());
        return false;
    }

    init = true;

    return true;
}
void PipeHandler::closePipe()
{
    if (!init)
    {
        return;
    }

    close(pipe_handle);
    pipe_handle = INVALID_VALUE;
    init = false;
}

bool PipeHandler::sendMessage(uint8_t message)
{
    uint8_t write_buffer[2] = {message, '\0'};
    int16_t write_bytes = (int16_t)write(pipe_handle, write_buffer, 2*sizeof(uint8_t));

    if (write_bytes == INVALID_VALUE)
    {
        fprintf(stderr, "Error %i writing to Named pipe: %s\n", errno, strerror(errno));
        return false;
    }

    return true;
}
