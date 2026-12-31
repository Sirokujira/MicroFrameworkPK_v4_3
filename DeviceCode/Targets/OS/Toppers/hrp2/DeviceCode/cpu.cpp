////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Copyright (c) Microsoft Corporation.  All rights reserved.
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include <tinyhal.h>

static volatile INT32 SystemStates[SYSTEM_STATE_TOTAL_STATES];

void SystemState_SetNoLock( SYSTEM_STATE State )
{
    ASSERT_IRQ_MUST_BE_OFF();

    SystemStates[State]++;
}

void SystemState_ClearNoLock( SYSTEM_STATE State )
{
    ASSERT_IRQ_MUST_BE_OFF();

    SystemStates[State]--;
}

BOOL SystemState_QueryNoLock( SYSTEM_STATE State )
{
    ASSERT_IRQ_MUST_BE_OFF();

    return (SystemStates[State] > 0) ? TRUE : FALSE;
}

void SystemState_Set( SYSTEM_STATE State )
{
    GLOBAL_LOCK(irq);

    SystemState_SetNoLock( State );
}

void SystemState_Clear( SYSTEM_STATE State )
{
    GLOBAL_LOCK(irq);

    SystemState_ClearNoLock( State );
}

BOOL SystemState_Query( SYSTEM_STATE State )
{
    GLOBAL_LOCK(irq);

    return SystemState_QueryNoLock( State );
}

////////////////////////////////////////////////////////////////////////////////////////////////////

bool g_fDoNotUninitializeDebuggerPort = false;

static ON_SOFT_REBOOT_HANDLER s_rebootHandlers[16] = {NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL};

void HAL_AddSoftRebootHandler(ON_SOFT_REBOOT_HANDLER handler)
{
    for(int i=0; i<ARRAYSIZE(s_rebootHandlers); i++)
    {
        if(s_rebootHandlers[i] == NULL)
        {
            s_rebootHandlers[i] = handler;
            return;
        }
        else if(s_rebootHandlers[i] == handler)
        {
            return;
        }
    }

    ASSERT(FALSE);
}

void HAL_EnterBooterMode()
{
}

void HAL_Initialize()
{
    // a restart leaves MFmain() through longjmp(), without unwinding
    memset( (void*)SystemStates, 0, sizeof(SystemStates) );

    HAL_CONTINUATION::InitializeList();
    HAL_COMPLETION  ::InitializeList();

    HAL_Init_Custom_Heap();

    Time_Initialize();
    Events_Initialize();

    ENABLE_INTERRUPTS();

    BlockStorageList::Initialize();
    BlockStorage_AddDevices();
    BlockStorageList::InitializeDevices();

    FS_Initialize();
    FileSystemVolumeList::Initialize();
    FS_AddVolumes();
    FileSystemVolumeList::InitializeVolumes();

    LCD_Initialize();

    CPU_InitializeCommunication();

    I2C_Initialize();

    PalEvent_Initialize();

    TimeService_Initialize();
}

void HAL_Uninitialize()
{
    for(int i=0; i<ARRAYSIZE(s_rebootHandlers); i++)
    {
        if(s_rebootHandlers[i] == NULL) break;

        s_rebootHandlers[i]();
    }

    TimeService_UnInitialize();

    PalEvent_Uninitialize();

    I2C_Uninitialize();

    CPU_UninitializeCommunication();

    LCD_Uninitialize();

    FileSystemVolumeList::UninitializeVolumes();

    BlockStorageList::UnInitializeDevices();

    DISABLE_INTERRUPTS();

    Events_Uninitialize();
    Time_Uninitialize();

    HAL_CONTINUATION::Uninitialize();
    HAL_COMPLETION  ::Uninitialize();
}

////////////////////////////////////////////////////////////////////////////////////////////////////

void HARD_Breakpoint()
{
    return;
}
