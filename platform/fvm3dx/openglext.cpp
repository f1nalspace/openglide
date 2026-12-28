//**************************************************************
//*            OpenGLide - Glide to OpenGL Wrapper
//*             http://openglide.sourceforge.net
//*
//*      fvm3dx: OpenGL extension functions through EGL or WGL
//*
//*         OpenGLide is OpenSource under LGPL license
//**************************************************************
#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#ifdef C_USE_FVM3DX

#ifdef _WIN32
#include <windows.h>
#else
#include <EGL/egl.h>
#endif

#include "platform/openglext.h"

ExtFn OGLGetProcAddress( const char *x )
{
#ifdef _WIN32
    // wglGetProcAddress knows what came after OpenGL 1.1, the rest is in the library itself; some drivers answer small numbers instead of NULL.
    const intptr_t highestFailure = 3;
    intptr_t address = (intptr_t)wglGetProcAddress( x );
    bool isFound = ( address != -1 ) && ( address < 0 || address > highestFailure );
    if ( !isFound )
    {
        HMODULE library = GetModuleHandleA( "opengl32.dll" );
        address = (intptr_t)GetProcAddress( library, x );
    }
    return (ExtFn)address;
#else
    return (ExtFn)eglGetProcAddress( x );
#endif
}

#endif // C_USE_FVM3DX
