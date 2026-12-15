
/////////////////////////
// WindowsNT functions

typedef NTSTATUS W32_NtGetNextThread_Type(HANDLE ProcessHandle, HANDLE ThreadHandle, ACCESS_MASK DesiredAccess, ULONG HandleAttributes, ULONG Flags, PHANDLE NewThreadHandle);

global W32_NtGetNextThread_Type *NtGetNextThread = 0;

//////////////////////////
// Callbacks for DLL validation

typedef struct HK_DTR_Export_Context HK_DTR_Export_Context;
struct HK_DTR_Export_Context
{
    BOOL has_ordinal1;
    ULONG export_count;
};

internal BOOL
hk_dtr_export_callback(PVOID context, ULONG ordinal, LPCSTR symbol, PVOID target)
{
    HK_DTR_Export_Context *ec = (HK_DTR_Export_Context *)context;
    if(ordinal == 1)
    {
        ec->has_ordinal1 = TRUE;
    }
    ec->export_count += 1;

    return TRUE;
}

////////////////////////////
// Export stub
//
// NOTE(fbt): Detours requires that we export at least a single function.
// We export a stub here so we can more easily write test DLLs

#if BUILD_DYNAMIC_LIBRARY
shared_function void
hk_dtr_satisfy_single_export_requirement(void)
{}
#endif

///////////////////////////
// Helpers

internal void
hk_dtr_inspect_error(void)
{
    Temp scratch = scratch_begin(0, 0);
    DWORD error = GetLastError();

    LPSTR messageBuffer = NULL;

    // Ask Win32 to give us the string version of that message ID.
    // The parameters we pass in tell Win32 to create the buffer that holds 
    // the message for us (because we don't yet know how long the message string will be).
    size_t size = FormatMessageA(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | 
        FORMAT_MESSAGE_FROM_SYSTEM |
        FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL,
        error,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPSTR)&messageBuffer,
        0, 
        NULL
    );

    if (size > 0 && messageBuffer != NULL) {
        sh_message(1, s("Microsoft Detours Error"), str8f(scratch.arena, "%I64u: %S", error, str8(messageBuffer, size)));
        
        // Free the buffer allocated by FormatMessage
        LocalFree(messageBuffer);
    } else {
        sh_message(1, s("Microsoft Detours Error"), str8f(scratch.arena, "%I64u: (Unknown error message)\n", error));
    }
    
    scratch_end(scratch);
}

/////////////////////////
// Functions to be called by the parent

hk_hook Rich_Process
hk_parent_create_process_with_dll(Process_Launch_Params *params, String8 dll_name, void *create_process_func)
{
    Rich_Process result = {0};
    Temp scratch = scratch_begin(0, 0);

    String8 cmd = str8_list_join(scratch.arena, &params->cmd_line, &(String_Join){.sep = s(" ")});
    //String8 cmd = win32_make_command_line_string(scratch.arena, params->cmd_line);

    // form environment
    bool32 use_null_env_arg = 0;
    String8 env = {0};
    {
        String_Join join_params2 = {0};
        join_params2.sep = s("\0");
        join_params2.post = s("\0");
        String8_List all_opts = params->env;
        if(params->flags & ProcessLaunchFlag_InheritEnv)
        {
            if(all_opts.node_count != 0)
            {
                MemoryZeroStruct(&all_opts);
                for(String8_Node *n = params->env.first; n != 0; n = n->next)
                {
                    str8_list_push(scratch.arena, &all_opts, n->string);
                }
                for(String8_Node *n = w32_state.process_info.environment.first; n != 0; n = n->next)
                {
                    str8_list_push(scratch.arena, &all_opts, n->string);
                }
            }
            else
            {
                use_null_env_arg = 1;
            }
        }
        if(use_null_env_arg == 0)
        {
            env = str8_list_join(scratch.arena, &all_opts, &join_params2);
        }
    }
    
    // Validate DLL
    HMODULE dll = LoadLibraryExA(dll_name.str, 0, DONT_RESOLVE_DLL_REFERENCES);
    HK_DTR_Export_Context ec = {0};
    DetourEnumerateExports(dll, &ec, hk_dtr_export_callback);
    FreeLibrary(dll);

    if(!ec.has_ordinal1)
    {
        sh_message(0, s("HOOK"), s("DLL does not export ordinal #1"));
    }

    // grab true (non-hooked) process creation function
    //PDETOUR_CREATE_PROCESS_ROUTINEA create_process = (PDETOUR_CREATE_PROCESS_ROUTINEA)create_process_func;

    // utf-8 -> utf-16
    String16 exe16 = str16_from_8(scratch.arena, params->cmd_line.first->string);
    String16 cmd16 = str16_from_8(scratch.arena, cmd);
    String16 dir16 = str16_from_8(scratch.arena, params->path);
    String16 env16 = {0};
    if(use_null_env_arg == 0)
    {
        env16 = str16_from_8(scratch.arena, env);
    }

    // determine creation flags
    DWORD creation_flags = CREATE_UNICODE_ENVIRONMENT;
    if(params->flags & ProcessLaunchFlag_Consoleless)
    {
        creation_flags |= CREATE_NO_WINDOW;
    }
    if(params->flags & ProcessLaunchFlag_NewConsole)
    {
        creation_flags |= CREATE_NEW_CONSOLE | CREATE_NEW_PROCESS_GROUP;
    }
    if(params->flags & ProcessLaunchFlag_CreateSuspended || params->process_group.u64[0] != 0)
    {
        creation_flags |= CREATE_SUSPENDED;
    }

    // launch
    BOOL inherit_handles = 0;
    STARTUPINFOW startup_info = {sizeof(startup_info)};
    if(!file_match(params->stdout_file, file_zero()))
    {
        HANDLE stdout_handle = (HANDLE)params->stdout_file.u64[0];
        startup_info.hStdOutput = stdout_handle;
        startup_info.dwFlags |= STARTF_USESTDHANDLES;
        inherit_handles = 1;
    }
    if(!file_match(params->stderr_file, file_zero()))
    {
        HANDLE stderr_handle = (HANDLE)params->stderr_file.u64[0];
        startup_info.hStdError = stderr_handle;
        startup_info.dwFlags |= STARTF_USESTDHANDLES;
        inherit_handles = 1;
    }
    if(!file_match(params->stdin_file, file_zero()))
    {
        HANDLE stdin_handle = (HANDLE)params->stdin_file.u64[0];
        startup_info.hStdInput = stdin_handle;
        startup_info.dwFlags |= STARTF_USESTDHANDLES;
        inherit_handles = 1;
    }
    PROCESS_INFORMATION process_info = {0};

    if(DetourCreateProcessWithDllsW(0, (WCHAR *)cmd16.str, 0, 0, inherit_handles, creation_flags, use_null_env_arg ? 0 : (WCHAR *)env16.str, (WCHAR *)dir16.str, &startup_info, &process_info, 1, &dll_name.str, create_process_func)) // @NOTE: dll_name is String8 here even though we are using the 'W' variant of this function.
    {
        bool32 group_is_ok = params->process_group.u64[0] == 0 || AssignProcessToJobObject((HANDLE)params->process_group.u64[0], process_info.hProcess);
        bool32 autoresume_is_ok = 0;
        if     (params->flags & ProcessLaunchFlag_CreateSuspended)                                    { autoresume_is_ok = 1; }
        else if(params->process_group.u64[0] == 0 || ResumeThread(process_info.hThread) != (DWORD)-1) { autoresume_is_ok = 1; }
        
        if(group_is_ok && autoresume_is_ok)
        {
            result.process.u64[0]     = (u64)process_info.hProcess;
            result.main_thread.u64[0] = (u64)process_info.hThread;
            result.pid                = (u32)process_info.dwProcessId;
            result.main_tid           = (u32)process_info.dwThreadId;
        }
        else
        {
            TerminateProcess(process_info.hProcess, 999);
            WaitForSingleObject(process_info.hProcess, INFINITE);
            CloseHandle(process_info.hProcess);
        }
    }
    else
    {
        hk_dtr_inspect_error();
    }

    scratch_end(scratch);
    return result;
}

hk_hook Rich_Process
hk_parent_create_process_with_dlls(Process_Launch_Params *params, String8_List dll_names, void *create_process_func)
{
    Rich_Process result = {0};
    return result;
}

hk_hook bool32
hk_parent_start_process_with_hooks(Rich_Process process)
{
    DWORD prev_suspend_count = ResumeThread((HANDLE)process.main_thread.u64[0]);
    if(prev_suspend_count == (DWORD)-1)
    {
        hk_dtr_inspect_error();
    }
    bool32 result = (prev_suspend_count == 1);
    return result;
}

hk_hook bool32
hk_update_process_with_dll(Rich_Process process, bool32 is_32bit, String8 dll_name)
{
    //bool32 result = DetourUpdateProcessWithDllEx((HANDLE)process.process.u64[0], 0, is_32bit, &dll_name.str, 1);
    bool32 result = DetourUpdateProcessWithDll((HANDLE)process.process.u64[0], &dll_name.str, 1);
    if(!result)
    {
        hk_dtr_inspect_error();
    }
    return result;
}

/////////////////////////
// Functions to be called by the library

hk_hook void
hk_lib_init(void)
{
    // we use some NT functions in this layer.
    HMODULE module = LoadLibraryA("ntdll.dll");
    NtGetNextThread = (void *)GetProcAddress(module, "NtGetNextThread");
    FreeLibrary(module);
}

hk_hook bool32
hk_lib_transaction_begin(void)
{
    LONG err = DetourTransactionBegin();
    return err == NO_ERROR;
}

hk_hook bool32
hk_lib_transaction_commit(void)
{
    LONG err = DetourTransactionCommit();
    return err == NO_ERROR;
}

hk_hook bool32
hk_lib_transaction_abort(void)
{
    LONG err = DetourTransactionAbort();
    return err == NO_ERROR;
}

hk_hook bool32
hk_lib_install_function(void **real_func, void *hook_func)
{
    LONG err = DetourAttach(real_func, hook_func);
    return err == NO_ERROR;
}

hk_hook bool32
hk_lib_uninstall_function(void **real_func, void *hook_func)
{
    LONG err = DetourDetach(real_func, hook_func);
    return err == NO_ERROR;
}

hk_hook void *
hk_lib_find_function(String8 dll_name, String8 function_name)
{
    void *func_addr = DetourFindFunction(dll_name.str, function_name.str);
    return func_addr;
}

hk_hook bool32
hk_lib_register_all_threads_for_transaction(void)
{
    // NOTE(fbt): !!WARNING!! use of undocumented kernel
    // functions incoming. Because microsoft
    // doesn't want to offer reasonable thread enumeration
    // through regular APIs for some reason.

    Temp scratch = scratch_begin(0, 0);

    typedef struct Thread_Task Thread_Task;
    struct Thread_Task
    {
        Thread_Task *next;
        HANDLE handle;
    };
    Thread_Task *first_thread_task = 0;
    Thread_Task *last_thread_task  = 0;

    NTSTATUS status = 0;
    for(HANDLE thread = 0, next_thread = 0; status == 0;)
    {
        status = NtGetNextThread(GetCurrentProcess(), thread, THREAD_QUERY_INFORMATION, 0, 0, &next_thread);
        thread = next_thread;
        
        Thread_Task *task = push_array(scratch.arena, Thread_Task, 1);
        task->handle = thread;
        SLLQueuePush(first_thread_task, last_thread_task, task);
    }
    if(status == ERROR_NO_MORE_ITEMS)
    {
        HANDLE our_thread = GetCurrentThread();
        DWORD our_thread_id = GetThreadId(our_thread);
        for(Thread_Task *t = first_thread_task; t != 0; t = t->next)
        {
            // we must pass the pseudo-handle for our current thread who is executing this code
            if(GetThreadId(t->handle) == our_thread_id)
            {
                DetourUpdateThread(our_thread);
            }
            else
            {
                DetourUpdateThread(t->handle);
            }
        }
    }

    scratch_end(scratch);
    
    return status == ERROR_NO_MORE_ITEMS;
}


hk_hook bool32
hk_lib_restore_import_table(void)
{
    return DetourRestoreAfterWith();
}


