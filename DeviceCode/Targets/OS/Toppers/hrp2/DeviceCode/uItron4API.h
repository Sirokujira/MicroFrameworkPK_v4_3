////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Copyright (c) Device Drivers, Ltd.  All rights reserved.
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef _UITRON4_API_H_
#define _UITRON4_API_H_

// #include <tgmath.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <setjmp.h>

#if !defined(BUILD_RTM)
#define UITRON4_DEBUG_LEVEL 5
#endif

#define UITRON4_COM_ALWAYS_SER0 1

#define UITRON4_DEFAULT_DBG_PORT 0
#define UITRON4_DEFAULT_LCD_PORT 0
#define UITRON4_DEFAULT_SER_PORT 0
#define UITRON4_DEFAULT_TCP_PORT 0

#define HAL_COMPLETION_IDELEVALUE 0x000FFFFFFFFFFFFFull

#define UITRON4_HEAP_SIZE        ((1024*1024)+(256*1024)) // 1.25MB, managed heap
#define UITRON4_CUSTOM_HEAP_SIZE (256*1024)               // private_malloc()
#define UITRON4_ASSEMBLY_SIZE    (512*1024)               // TINYCLR.DAT and APP.PE

extern void *guItron4_CustomHeap;
extern void *guItron4_Heap;
extern jmp_buf guItron4_ResetBuffer;
extern char *uItron4_assembly;

// #define LINUXDBG_error(f, a) uItron4_debug_printf("** ERROR ** %s: " f, __FUNCTION__, ##a)
#if !defined(BUILD_RTM)
extern int uItron4_debug;
#define LINUXDBG uItron4_debug
// #define LINUXDBG_print(f,a) uItron4_debug_printf("# %s: " f, __FUNCTION__, ##a)
#else
#define LINUXDBG 0
#define LINUXDBG_print(f,a)
#endif

#ifdef __cplusplus
extern "C" {
#endif

//
// Timers
//
enum wakeup_actions
{
	INITIALIZE = 0,
    WAKEUP = 1,    /* Indicate current status to others */
    SLEEPING = 2,  /* Indicate current status to others */
    ALARM = 3,     /* External Instruction to set alarm */
    HIBERNATE = 4, /* External Instruction to hibernate, deep sleep */
    SHUTDOWN = 5,  /* External Instruction to exit, shutdown */
    RESTART = 6,   /* External Instruction to restart, reboot */
    EXIT = 9       /* External Instruction to stop this timer, terminate */
};

//
//	C_syntax_APIs()... //
//
extern int uItron4_USART_Write( int ComPortNum, const char* Data, size_t size );
extern int uItron4_USART_Read( int ComPortNum, char* Data, size_t size );

extern double uItron4_ceil(double x);
extern double uItron4_pow(double x, double y);
extern double uItron4_floor(double x);
extern double uItron4_fmod(double x, double y);

extern void uItron4_Time_Init();
extern void uItron4_Time_Exit();
extern long long uItron4_Time_CurrentTicks();
extern void uItron4_Time_SetCompare(unsigned long long CompareValue);
extern void uItron4_Time_Sleep_MicroSeconds(unsigned long uSec);
extern void uItron4_Time_Tick(void); // called every millisecond by NETMF_TIMER_TASK

// kernel services, see ToppersHRP2_kernel.c
extern unsigned long uItron4_Kernel_Time(void);         // microseconds, 32 bit
extern void          uItron4_Kernel_Delay(unsigned ms);
extern void          uItron4_Kernel_TimerStart(void);
extern void          uItron4_Kernel_TimerStop(void);

// EV3 devices, see ToppersHRP2_ev3.c. A negative result is an error code of TOPPERS.
#define UITRON4_EV3_NOT_READY ((int)0x80000000)

extern int  uItron4_EV3_MotorConfig(int port, int type);
extern int  uItron4_EV3_MotorSetPower(int port, int power);
extern int  uItron4_EV3_MotorGetPower(int port);
extern int  uItron4_EV3_MotorStop(int port, int brake);
extern int  uItron4_EV3_MotorRotate(int port, int degrees, int speed);
extern int  uItron4_EV3_MotorIsBusy(int port);
extern int  uItron4_EV3_MotorGetCount(int port);
extern int  uItron4_EV3_MotorResetCount(int port);
extern int  uItron4_EV3_MotorSteer(int left, int right, int power, int turnRatio);
extern void uItron4_EV3_StopMotors(void);
extern int  uItron4_EV3_SensorConfig(int port, int type);
extern int  uItron4_EV3_SensorRead(int port, int mode, int size);
extern int  uItron4_EV3_TouchIsPressed(int port);
extern int  uItron4_EV3_ButtonIsPressed(int button);
extern int  uItron4_EV3_LcdSetFont(int font);
extern int  uItron4_EV3_LcdDrawString(const char *text, int x, int y);
extern int  uItron4_EV3_LcdDrawLine(int x0, int y0, int x1, int y1);
extern int  uItron4_EV3_LcdFillRect(int x, int y, int width, int height, int color);

extern void uItron4_CPU_Change_State(int status);
extern void uItron4_CPU_Restart(void);
extern void uItron4_CPU_Sleep(void);
extern void uItron4_CPU_Shutdown(void);

extern int  uItron4_InterruptsAreEnabled(void);
extern void uItron4_InterruptEnable(void);
extern void uItron4_InterruptDisable(void);

extern int    uItron4_loadAssembly(char *name, char *addr, int size);

extern void uItron4_debug_printf( const char* format, ... );

extern void periodic_timer();

// Runs the .NET MF runtime. Returns 0 when the managed program ended,
// 1 when it ended but there was no managed program (APP.PE) to run, or a
// negative value when a file could not be loaded:
//   TINYCLR.DAT  -1 empty, -2 not found, -3 too big, -4 read error
//   APP.PE                              -13 too big, -14 read error
extern int MFmain(void);

#ifdef __cplusplus
}
#endif  // __cplusplus

//
//
//
// typedef unsigned int uint32_t;

#endif // _UITRON4_API_H_
// EOF =======================================================================
