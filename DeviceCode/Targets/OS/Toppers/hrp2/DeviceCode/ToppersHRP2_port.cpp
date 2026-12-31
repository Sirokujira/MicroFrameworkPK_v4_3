////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Copyright (c) Microsoft Corporation.  All rights reserved.
// Time, power and debug output for TOPPERS/HRP2. Based on the EddyLinux port by Device Drivers Limited.
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <tinyhal.h>
#include "uItron4API.h"

//--//

void HAL_Time_GetDriftParameters  ( INT32* a, INT32* b, INT64* c )
{
    *a = 1;
    *b = 1;
    *c = 0;
}

BOOL HAL_Time_Initialize()
{
	uItron4_Time_Init();
    return TRUE;
}

BOOL HAL_Time_Uninitialize()
{
	uItron4_Time_Exit();
    return TRUE;
}

UINT64 HAL_Time_CurrentTicks()
{
    return(uItron4_Time_CurrentTicks());
}

UINT64 Time_CurrentTicks()
{
    return HAL_Time_CurrentTicks();
}


INT64 HAL_Time_TicksToTime( UINT64 Ticks )
{
    return(CPU_TicksToTime(Ticks));
}

INT64 HAL_Time_CurrentTime()
{
    return(uItron4_Time_CurrentTicks() * 10);
}

void HAL_Time_SetCompare( UINT64 CompareValue )
{
    uItron4_Time_SetCompare(CompareValue);
}

void HAL_Time_Sleep_MicroSeconds( UINT32 uSec )
{
    uItron4_Time_Sleep_MicroSeconds(uSec);
}

void HAL_Time_Sleep_MicroSeconds_InterruptEnabled( UINT32 uSec )
{
    HAL_Time_Sleep_MicroSeconds(uSec);
}


void HAL_Time_GetLocalTime( SYSTEMTIME *CurrentTime )
{
    // Does nothing for this processor - leaves the default time unchanged
}

void HAL_Time_SetLocalTime( const SYSTEMTIME *CurrentTime )
{
}

UINT64 CPU_MicrosecondsToTicks( UINT64 uSec );
UINT64 HAL_Time_MicrosecondsToTicks( INT64 ms )
{
    return(CPU_MicrosecondsToTicks((UINT64) ms));
}

UINT32 CPU_SystemClock()
{
    return SYSTEM_CLOCK_HZ;
}


UINT32 CPU_TicksPerSecond()
{
    return SLOW_CLOCKS_PER_SECOND;
}

UINT64 CPU_MillisecondsToTicks( UINT64 Ticks )
{
    Ticks *= (SLOW_CLOCKS_PER_SECOND/SLOW_CLOCKS_MILLISECOND_GCD);
    Ticks /= (1000                  /SLOW_CLOCKS_MILLISECOND_GCD);

    return Ticks;
}

UINT64 CPU_MillisecondsToTicks( UINT32 Ticks32 )
{
    UINT64 Ticks;

    Ticks  = (UINT64)Ticks32 * (SLOW_CLOCKS_PER_SECOND/SLOW_CLOCKS_MILLISECOND_GCD);
    Ticks /=                   (1000                  /SLOW_CLOCKS_MILLISECOND_GCD);

    return Ticks;
}

UINT64 CPU_MicrosecondsToTicks( UINT64 uSec )
{
#if ONE_MHZ < SLOW_CLOCKS_PER_SECOND
    return uSec * (SLOW_CLOCKS_PER_SECOND / ONE_MHZ);
#else
    return uSec / (ONE_MHZ / SLOW_CLOCKS_PER_SECOND);
#endif
}

UINT32 CPU_MicrosecondsToTicks( UINT32 uSec )
{
#if ONE_MHZ < SLOW_CLOCKS_PER_SECOND
    return uSec * (SLOW_CLOCKS_PER_SECOND / ONE_MHZ);
#else
    return uSec / (ONE_MHZ / SLOW_CLOCKS_PER_SECOND);
#endif
}

UINT32 CPU_MicrosecondsToSystemClocks( UINT32 uSec )
{
    uSec *= (SYSTEM_CLOCK_HZ/CLOCK_COMMON_FACTOR);
    uSec /= (ONE_MHZ        /CLOCK_COMMON_FACTOR);

    return uSec;
}

UINT64 CPU_TicksToTime( UINT64 Ticks )
{
    Ticks *= (TEN_MHZ               /SLOW_CLOCKS_TEN_MHZ_GCD);
    Ticks /= (SLOW_CLOCKS_PER_SECOND/SLOW_CLOCKS_TEN_MHZ_GCD);

    return Ticks;
}

UINT64 CPU_TicksToTime( UINT32 Ticks32 )
{
    UINT64 Ticks;

    Ticks  = (UINT64)Ticks32 * (TEN_MHZ               /SLOW_CLOCKS_TEN_MHZ_GCD);
    Ticks /=                   (SLOW_CLOCKS_PER_SECOND/SLOW_CLOCKS_TEN_MHZ_GCD);

    return Ticks;
}

////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Power
//

BOOL CPU_Initialize()
{
    return TRUE;
}

void CPU_ChangePowerLevel( POWER_LEVEL level )
{
}

void CPU_Sleep( SLEEP_LEVEL level, UINT64 wakeEvents )
{
    uItron4_CPU_Sleep();
}

void CPU_Reset()
{
    uItron4_CPU_Restart();
}

void CPU_Halt()
{
    uItron4_CPU_Shutdown();
}

BOOL CPU_IsSoftRebootSupported()
{
    return TRUE;
}

#if !defined(BUILD_RTM)
void HAL_AssertEx()
{
    debug_printf( "HAL_AssertEx\r\n" );
}
#endif

////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Debugger port: text goes to stdout. There is no input, so no debugger can attach, and the
// binary packets sent to the debugger's port are dropped.
//

BOOL DebuggerPort_Initialize( COM_HANDLE ComPortNum )
{
    return TRUE;
}

BOOL DebuggerPort_Uninitialize( COM_HANDLE ComPortNum )
{
    return TRUE;
}

int DebuggerPort_Write( COM_HANDLE ComPortNum, const char* Data, size_t size )
{
    if(ComPortNum == HalSystemConfig.DebuggerPorts[0]) return size;

    return uItron4_USART_Write( 0, Data, size );
}

int DebuggerPort_Read( COM_HANDLE ComPortNum, char* Data, size_t size )
{
    return 0;
}

BOOL DebuggerPort_Flush( COM_HANDLE ComPortNum )
{
    return TRUE;
}

BOOL DebuggerPort_IsSslSupported( COM_HANDLE ComPortNum )
{
    return FALSE;
}

BOOL DebuggerPort_UpgradeToSsl( COM_HANDLE ComPortNum, UINT32 flags )
{
    return FALSE;
}

BOOL DebuggerPort_IsUsingSsl( COM_HANDLE ComPortNum )
{
    return FALSE;
}

void CPU_InitializeCommunication()
{
}

void CPU_UninitializeCommunication()
{
}

void CPU_ProtectCommunicationGPIOs( BOOL On )
{
}
