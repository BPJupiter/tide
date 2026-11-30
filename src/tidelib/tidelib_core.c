// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

///////////////////
// Generated Code

#include "generated/tidelib.meta.c"

///////////////////
// On Load/Unload Points

internal void
tl_load_point(void)
{
    hk_lib_init();
    hk_lib_restore_import_table();
    hk_lib_transaction_begin();
    {
        hk_lib_register_all_threads_for_transaction();
#define X(truefunc, hookfunc) hk_lib_install_function(&(void *)truefunc, hookfunc);
        TL_NetworkFunctionHook_XList
#undef X
    }
    bool32 ok = hk_lib_transaction_commit();
#if 0
    if(ok)
    {
        sh_message(0, s("HOOK"), s("Did it!"));
    }
    else
    {
        sh_message(0, s("HOOK"), s("Error trying to hook"));
    }
#endif
}

internal void
tl_unload_point(void)
{
    
}

