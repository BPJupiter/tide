// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

#ifndef MEASUREMENT_ENGINE_CORE_H
#define MEASUREMENT_ENGINE_CORE_H

//////////////////////
// Generated Code

#include "generated/measurement_engine.meta.h"

//////////////////////
// Entity Handle Types

typedef struct M_Socket M_Socket;
struct M_Socket
{
    u64 u64[1];
};

//////////////////////
// Tick Input Types

typedef struct M_Target M_Target;
struct M_Target
{
    String8 exe;
    String8 args;
    String8 working_directory;
    String8 stdout_path;
    String8 stderr_path;
    String8 stdin_path;
    bool32 measure_subprocesses;
};

typedef struct M_Target_Array M_Target_Array;
struct M_Target_Array
{
    M_Target *v;
    u64 count;
};


#endif // MEASUREMENT_ENGINE_CORE_H
