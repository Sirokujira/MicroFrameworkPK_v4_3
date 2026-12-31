////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The TOPPERS/HRP2 services used by uItron4API.c
//
// The application must create NETMF_TIMER_TASK in the domain of the task that calls MFmain(),
// with a higher priority than that task and without TA_ACT:
//
//   CRE_TSK(NETMF_TIMER_TASK, { TA_NULL, 0, netmf_timer_task, <priority>, <stack size>, NULL });
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <kernel.h>
#include "kernel_cfg.h"
#include "uItron4API.h"

unsigned long uItron4_Kernel_Time(void)
{
	SYSUTM now = 0;

	get_utm(&now);

	return now;
}

void uItron4_Kernel_Delay(unsigned ms)
{
	dly_tsk(ms);
}

void uItron4_Kernel_TimerStart(void)
{
	act_tsk(NETMF_TIMER_TASK);
}

void uItron4_Kernel_TimerStop(void)
{
	// E_OBJ when it is not running
	ter_tsk(NETMF_TIMER_TASK);
}

void netmf_timer_task(intptr_t exinf)
{
	for (;;)
	{
		tslp_tsk(1);
		uItron4_Time_Tick();
	}
}
