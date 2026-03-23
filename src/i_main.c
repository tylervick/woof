//
//  Copyright (C) 1999 by
//  id Software, Chi Hoang, Lee Killough, Jim Flynn, Rand Phares, Ty Halderman
//
//  This program is free software; you can redistribute it and/or
//  modify it under the terms of the GNU General Public License
//  as published by the Free Software Foundation; either version 2
//  of the License, or (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
// DESCRIPTION:
//      Main program, simply calls D_DoomMain high level loop.
//
//-----------------------------------------------------------------------------

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

#if TARGET_OS_IOS

#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <locale.h>

#include "config.h"
#include "d_main.h"
#include "d_loop.h"
#include "i_exit.h"
#include "i_printf.h"
#include "i_system.h"
#include "i_video.h"
#include "m_argv.h"

void WoofInit(void)
{
    SDL_SetMainReady();

    myargc = 1;
    static char *ios_argv[] = {"woof", NULL};
    myargv = ios_argv;

    setlocale(LC_TIME, "");
    I_Printf(VB_ALWAYS, "%s\n", PROJECT_STRING);
    I_Signal();

    IOS_ResetExitFlag();
    D_DoomInit();
}

int WoofIterate(void)
{
    if (IOS_IsExitRequested())
        return 1;

    SDL_PumpEvents();
    I_StartFrame();
    TryRunTics();
    if (screenvisible)
        D_Display();

    return IOS_IsExitRequested() ? 1 : 0;
}

void WoofQuit(void)
{
    I_SafeExit(0);
}

#else // !TARGET_OS_IOS

#include <SDL3/SDL_main.h>

#include <stdlib.h>
#include <locale.h>

#include "config.h"
#include "i_exit.h"
#include "i_printf.h"
#include "m_argv.h"

void D_DoomMain(void);

int main(int argc, char **argv)
{
   myargc = argc;
   myargv = argv;

   // Print date and time in the Load/Save Game menus in the current locale
   setlocale(LC_TIME, "");

   I_Printf(VB_ALWAYS, "%s\n", PROJECT_STRING);

   //!
   //
   // Print the program version and exit.
   //

   if (M_ParmExists("-version") || M_ParmExists("--version"))
   {
      exit(0);
   }

#if !defined(_WIN32)
   I_Signal();
#endif

   D_DoomMain();

   return 0;
}

#endif // TARGET_OS_IOS

//----------------------------------------------------------------------------
//
// $Log: i_main.c,v $
// Revision 1.8  1998/05/15  00:34:03  killough
// Remove unnecessary crash hack
//
// Revision 1.7  1998/05/13  22:58:04  killough
// Restore Doom bug compatibility for demos
//
// Revision 1.6  1998/05/03  22:38:36  killough
// beautification
//
// Revision 1.5  1998/04/27  02:03:11  killough
// Improve signal handling, to use Z_DumpHistory()
//
// Revision 1.4  1998/03/09  07:10:47  killough
// Allow CTRL-BRK during game init
//
// Revision 1.3  1998/02/03  01:32:58  stan
// Moved __djgpp_nearptr_enable() call from I_video.c to i_main.c
//
// Revision 1.2  1998/01/26  19:23:24  phares
// First rev with no ^Ms
//
// Revision 1.1.1.1  1998/01/19  14:02:57  rand
// Lee's Jan 19 sources
//
//----------------------------------------------------------------------------
