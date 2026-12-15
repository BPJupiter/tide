// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

#ifndef HOOKS_H
#define HOOKS_H

#define hk_hook C_LINKAGE

//////////////////////
// Backend functions to be called by the parent (hk_parent_)

hk_hook Rich_Process hk_parent_create_process_with_dll(Process_Launch_Params *params, String8 dll_name, void *create_process_func);
hk_hook Rich_Process hk_parent_create_process_with_dlls(Process_Launch_Params *params, String8_List dll_names, void *create_process_func);
hk_hook bool32 hk_parent_start_process_with_hooks(Rich_Process process);
hk_hook bool32 hk_update_process_with_dll(Rich_Process process, bool32 is_32bit, String8 dll_name);

//////////////////////
// Backend function to be called by the library (hk_lib_)

hk_hook void hk_lib_init(void);

hk_hook bool32 hk_lib_transaction_begin(void);
hk_hook bool32 hk_lib_transaction_commit(void);
hk_hook bool32 hk_lib_transaction_abort(void);

hk_hook bool32 hk_lib_install_function(void **real_func, void *hook_func);
hk_hook bool32 hk_lib_uninstall_function(void **real_func, void *hook_func);
hk_hook void *hk_lib_find_function(String8 dll_name, String8 function_name);
hk_hook bool32 hk_lib_register_all_threads_for_transaction(void);
hk_hook bool32 hk_lib_restore_import_table(void);

/////////////////
// Macro Loop Wrappers

#define HK_LIB_TransactionScope() DeferLoop(hk_lib_transaction_begin(), hk_lib_transaction_commit())


#endif // HOOKS_H
