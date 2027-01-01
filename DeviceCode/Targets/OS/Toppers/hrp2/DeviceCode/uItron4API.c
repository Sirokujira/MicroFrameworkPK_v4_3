////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Copyright (c) Device Drivers, Ltd.  All rights reserved.
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "uItron4API.h"
#include <fcntl.h>
#include <unistd.h>   // read(),close()

//
// The kernel dependent part lives in ToppersHRP2_kernel.c, which can only be compiled inside
// an HRP2 application project because it needs the generated kernel_cfg.h.
// These weak definitions let the library version of this file link without a kernel.
//
__attribute__((weak)) unsigned long uItron4_Kernel_Time(void)        { return 0; }
__attribute__((weak)) void          uItron4_Kernel_Delay(unsigned ms){ (void)ms; }
__attribute__((weak)) void          uItron4_Kernel_TimerStart(void)  { }
__attribute__((weak)) void          uItron4_Kernel_TimerStop(void)   { }

__attribute__((weak)) int uItron4_EV3_MotorConfig(int port, int type) { (void)port; (void)type; return -1; }
__attribute__((weak)) int uItron4_EV3_MotorSetPower(int port, int power) { (void)port; (void)power; return -1; }
__attribute__((weak)) int uItron4_EV3_MotorGetPower(int port) { (void)port; return -1; }
__attribute__((weak)) int uItron4_EV3_MotorStop(int port, int brake) { (void)port; (void)brake; return -1; }
__attribute__((weak)) int uItron4_EV3_MotorRotate(int port, int degrees, int speed) { (void)port; (void)degrees; (void)speed; return -1; }
__attribute__((weak)) int uItron4_EV3_MotorIsBusy(int port) { (void)port; return -1; }
__attribute__((weak)) int uItron4_EV3_MotorGetCount(int port) { (void)port; return -1; }
__attribute__((weak)) int uItron4_EV3_MotorResetCount(int port) { (void)port; return -1; }
__attribute__((weak)) int uItron4_EV3_MotorSteer(int left, int right, int power, int turnRatio) { (void)left; (void)right; (void)power; (void)turnRatio; return -1; }
__attribute__((weak)) void uItron4_EV3_StopMotors(void) {  }
__attribute__((weak)) int uItron4_EV3_SensorConfig(int port, int type) { (void)port; (void)type; return -1; }
__attribute__((weak)) int uItron4_EV3_SensorRead(int port, int mode, int size) { (void)port; (void)mode; (void)size; return -1; }
__attribute__((weak)) int uItron4_EV3_TouchIsPressed(int port) { (void)port; return -1; }
__attribute__((weak)) int uItron4_EV3_ButtonIsPressed(int button) { (void)button; return -1; }
__attribute__((weak)) int uItron4_EV3_LcdSetFont(int font) { (void)font; return -1; }
__attribute__((weak)) int uItron4_EV3_LcdDrawString(const char *text, int x, int y) { (void)text; (void)x; (void)y; return -1; }
__attribute__((weak)) int uItron4_EV3_LcdDrawLine(int x0, int y0, int x1, int y1) { (void)x0; (void)y0; (void)x1; (void)y1; return -1; }
__attribute__((weak)) int uItron4_EV3_LcdFillRect(int x, int y, int width, int height, int color) { (void)x; (void)y; (void)width; (void)height; (void)color; return -1; }

// Global datas
void *guItron4_CustomHeap;
void *guItron4_Heap;
jmp_buf guItron4_ResetBuffer;

int uItron4_USART_Write( int ComPortNum, const char* Data, size_t size )
{
	(void)ComPortNum;

	// newlib's write handler asserts on zero length
	if (Data == NULL || size == 0) return 0;

	size = fwrite(Data, 1, size, stdout);
	fflush(stdout);

	return (int)size;
}

int uItron4_USART_Read( int ComPortNum, char* Data, size_t size )
{
	(void)ComPortNum;

	return (int)fread(Data, 1, size, stdin);
}

void uItron4_debug_printf( const char* format, ... )
{
	char    buffer[256];
	va_list arg_ptr;
	int     len;

	va_start( arg_ptr, format );
	len = vsnprintf( buffer, sizeof(buffer), format, arg_ptr );
	va_end( arg_ptr );

	if (len >= (int)sizeof(buffer)) len = sizeof(buffer) - 1;
	if (len > 0) uItron4_USART_Write( 0, buffer, len );
}

////////////////////////////////////////////////////
//
// Arithmetics
//
double uItron4_ceil(double x)            { return ceil(x); }
double uItron4_pow(double x, double y)   { return pow(x, y); }
double uItron4_floor(double x)           { return floor(x); }
double uItron4_fmod(double x, double y)  { return fmod(x, y); }

////////////////////////////////////////////////////
//
// Interrupt mask and timer
//
// The .NET MF runtime runs in a task of a user domain, where it can neither mask interrupts nor
// install a timer interrupt handler. Both are emulated:
//
//  - "masked" is the interrupt mask that SmartPtr_IRQ manipulates.
//  - NETMF_TIMER_TASK (ToppersHRP2_kernel.c) plays the timer interrupt. It has a higher priority
//    than the task running the CLR and calls uItron4_Time_Tick() every millisecond. It never
//    blocks while the callbacks run, so the CLR task sees them as atomic, like an interrupt.
//  - While masked the tick only becomes pending, and is delivered when the CLR task unmasks.
//
static volatile int       masked;
static volatile int       pending;
static volatile long long compare = HAL_COMPLETION_IDELEVALUE;

// The kernel's clock is 32 bit (it wraps in about 71 minutes), so it is extended to 64 bit here.
// Only uItron4_Time_Tick() moves the base; readers retry when it moved underneath them.
static volatile unsigned           tick_sequence;
static volatile unsigned long long tick_base;
static volatile unsigned long      tick_last;

static unsigned long time_delta(unsigned long now, unsigned long last)
{
	unsigned long delta = now - last;

	// the clock may step back slightly around a tick; do not take that for a wrap around
	return (delta > 0xFFF00000ul) ? 0 : delta;
}

// microseconds
long long uItron4_Time_CurrentTicks()
{
	unsigned           sequence;
	unsigned long long now;

	do
	{
		sequence = tick_sequence;
		now      = tick_base + time_delta(uItron4_Kernel_Time(), tick_last);
	}
	while (sequence != tick_sequence);

	return (long long)now;
}

static void fire_due_timers(void)
{
	masked = 1;

	do
	{
		pending = 0;

		// a callback, or the scheduling of the next one, sets a new compare value
		while (uItron4_Time_CurrentTicks() >= compare)
		{
			compare = HAL_COMPLETION_IDELEVALUE;
			periodic_timer();
		}
	}
	while (pending);

	masked = 0;
}

// called from NETMF_TIMER_TASK
void uItron4_Time_Tick(void)
{
	unsigned long now   = uItron4_Kernel_Time();
	unsigned long delta = time_delta(now, tick_last);

	if (delta != 0)
	{
		tick_base += delta;
		tick_last  = now;
		tick_sequence++;
	}

	if ((long long)tick_base >= compare)
	{
		if (masked) pending = 1;
		else        fire_due_timers();
	}
}

void uItron4_Time_Init()
{
	uItron4_Kernel_TimerStop();

	masked        = 0;
	pending       = 0;
	compare       = HAL_COMPLETION_IDELEVALUE;
	tick_base     = 1; // completions treat time 0 as invalid
	tick_last     = uItron4_Kernel_Time();
	tick_sequence++;

	uItron4_Kernel_TimerStart();
}

void uItron4_Time_Exit()
{
	uItron4_Kernel_TimerStop();

	compare = HAL_COMPLETION_IDELEVALUE;
	pending = 0;
}

void uItron4_Time_SetCompare(unsigned long long CompareValue)
{
	int state = masked;

	// 64 bit stores are not atomic; keep the timer task away
	masked  = 1;
	compare = (long long)CompareValue;
	if (uItron4_Time_CurrentTicks() >= compare) pending = 1;

	if (!state) uItron4_InterruptEnable();
}

void uItron4_Time_Sleep_MicroSeconds(unsigned long uSec)
{
	unsigned long start = uItron4_Kernel_Time();

	if (uSec >= 1000) uItron4_Kernel_Delay(uSec / 1000);

	while (time_delta(uItron4_Kernel_Time(), start) < uSec);
}

int uItron4_InterruptsAreEnabled(void)
{
	return !masked;
}

void uItron4_InterruptEnable(void)
{
	masked = 0;

	if (pending) fire_due_timers();
}

void uItron4_InterruptDisable(void)
{
	masked = 1;
}

////////////////////////////////////////////////////
//
// CPU
//

// Waits for the next timer. Called with interrupts masked and returns with them masked, like a
// "wait for interrupt" instruction: the caller unmasks afterwards and gets the pending timer.
#define MAX_SLEEP_MSEC 100

void uItron4_CPU_Sleep(void)
{
	long long wait;

	if (pending) return;

	wait = compare - uItron4_Time_CurrentTicks();
	if (wait <= 0) return;

	wait = (wait + 999) / 1000;

	uItron4_Kernel_Delay(wait > MAX_SLEEP_MSEC ? MAX_SLEEP_MSEC : (unsigned)wait);
}

void uItron4_CPU_Change_State(int status)
{
	switch(status)
	{
	case RESTART:
		uItron4_CPU_Restart();
		break;
	case SHUTDOWN:
		uItron4_CPU_Shutdown();
		break;
	default:
		break;
	}
}

// These two return to MFmain(), so they must only be called from the task that runs it.
void uItron4_CPU_Restart(void)
{
	longjmp(guItron4_ResetBuffer, RESTART);
	/* NOTREACHED */
}

void uItron4_CPU_Shutdown(void)
{
	longjmp(guItron4_ResetBuffer, SHUTDOWN);
	/* NOTREACHED */
}

////////////////////////////////////////////////////
//
// Assembly IOs
//
// Returns the size of the file, or a negative value: -2 open, -3 too big, -4 read error
//
int uItron4_loadAssembly(char *name, char *addr, int size)
{
	int fdi;
	int length;
	int total = 0;

	fdi = open(name, O_RDONLY);
	if (fdi < 0) return -2;

	while (total < size)
	{
		length = read(fdi, addr + total, (size - total) < 512 ? (size - total) : 512);
		if (length <= 0) break;
		total += length;
	}

	if (total >= size) total = -3; // no room for an end mark: treat as too big
	else if (length < 0) total = -4;

	close(fdi);

	return total;
}
