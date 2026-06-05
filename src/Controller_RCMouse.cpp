/*
 * This file is part of ClanBomber;
 * you can get it at "http://www.nongnu.org/clanbomber".
 *
 * Copyright (C) 1999-2004, 2007 Andreas Hundt, Denis Oliver Kropp
 * Copyright (C) 2009, 2010 Rene Lopez <rsl@members.fsf.org>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
 *
 */

#include "ClanBomber.h"
#include "Controller_RCMouse.h"
#include "GameConfig.h"

#include <SDL3/SDL.h>

extern SDL_Window *gameWindow;

Controller_RCMouse::Controller_RCMouse() : Controller()
{
    if (!Config::get_fullscreen()) SDL_SetWindowRelativeMouseMode(gameWindow, true);
}

Controller_RCMouse::~Controller_RCMouse()
{
    if (!Config::get_fullscreen()) SDL_SetWindowRelativeMouseMode(gameWindow, false);
}

void Controller_RCMouse::update()
{
    float x, y;
    Uint8 buttons;
    buttons = SDL_GetRelativeMouseState(&x, &y);

    mouse_x += x;
    mouse_y += y;

    //X Axis - consume accumulated movement
    if (mouse_x > 0.0f)
    {
        left = false;
        right = true;
        mouse_x -= 1.0f;
    }
    else if (mouse_x < 0.0f)
    {
        right = false;
        left = true;
        mouse_x += 1.0f;
    }
    else
    {
        right = false;
        left = false;
    }

    //Y Axis - consume accumulated movement
    if (mouse_y > 0.0f)
    {
        up = false;
        down = true;
        mouse_y -= 1.0f;
    }
    else if (mouse_y < 0.0f)
    {
        down = false;
        up = true;
        mouse_y += 1.0f;
    }
    else
    {
        down = false;
        up = false;
    }

    //Reverse
    if (reverse)
    {
        bool r_right = left;
        left = right;
        right = r_right;

        bool r_down = up;
        up = down;
        down = r_down;
    }

    //Button
    if (buttons & SDL_BUTTON_MASK(1))
    {
        if (bomb_button_down)
        {
            put_bomb = true;
        }
        else
        {
            put_bomb = false;
        }
        bomb_button_down = false;
    }
    else
    {
        put_bomb = false;
        bomb_button_down = true;
    }
}

void Controller_RCMouse::reset()
{
    right = false;
    left = false;
    down = false;
    up = false;

    put_bomb = false;
    reverse = false;

    bomb_button_down = false;
}

bool Controller_RCMouse::is_left()
{
    return left;
}

bool Controller_RCMouse::is_right()
{
    return right;
}

bool Controller_RCMouse::is_up()
{
    return up;
}

bool Controller_RCMouse::is_down()
{
    return down;
}

bool Controller_RCMouse::is_bomb()
{
    if (!active)
    {
        return false;
    }

    switch (bomb_mode)
    {
    case NEVER:
        return false;
    case ALWAYS:
        return true;
    default:
        break;
    }

    return put_bomb;
}
