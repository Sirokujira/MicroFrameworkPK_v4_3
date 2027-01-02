////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Copyright (c) Microsoft Corporation.  All rights reserved.
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <tinyhal.h>

//--//
// adding your native codes here...

#include "tinyclr_application.h"

#include "uItron4API.h"
////////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef vsnprintf
#undef vsnprintf
#endif
////////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef __cplusplus
extern "C"
{
void MFabort(void);
}
#endif

#if !defined(BUILD_RTM)
int uItron4_debug;
#endif
char *uItron4_assembly;

//
// Memory blocks. The runtime takes everything between two symbols, and the order in which the
// linker places separate variables is not defined, so the symbols are aliases into one array.
// HeapEnd and CustomHeapEnd are the last word of their block, TinyClr_Dat_End is behind it.
//
extern "C"
{
char uItron4_AssemblyArea[UITRON4_ASSEMBLY_SIZE]    __attribute__((aligned(8)));
char uItron4_HeapArea[UITRON4_HEAP_SIZE]            __attribute__((aligned(8)));
char uItron4_CustomHeapArea[UITRON4_CUSTOM_HEAP_SIZE] __attribute__((aligned(8)));
}

#define TO_STRING_(x) #x
#define TO_STRING(x)  TO_STRING_(x)
#define ALIAS(name, target) asm(".global " #name "\n.set " #name ", " target)

ALIAS(TinyClr_Dat_Start, "uItron4_AssemblyArea");
ALIAS(TinyClr_Dat_End,   "uItron4_AssemblyArea + "   TO_STRING(UITRON4_ASSEMBLY_SIZE));
ALIAS(HeapBegin,         "uItron4_HeapArea");
ALIAS(HeapEnd,           "uItron4_HeapArea + "       TO_STRING(UITRON4_HEAP_SIZE) " - 4");
ALIAS(CustomHeapBegin,   "uItron4_CustomHeapArea");
ALIAS(CustomHeapEnd,     "uItron4_CustomHeapArea + " TO_STRING(UITRON4_CUSTOM_HEAP_SIZE) " - 4");

#if !defined(BUILD_RTM)

void debug_printf(char const* format, ... )
{
    char    buffer[256];
    va_list arg_ptr;

    va_start( arg_ptr, format );

	int len = vsnprintf( buffer, sizeof(buffer), format, arg_ptr );
	if (len >= (int)sizeof(buffer)) len = sizeof(buffer) - 1; // truncated
    // flush existing characters
    DebuggerPort_Flush( USART_DEFAULT_PORT );

    // write string
    DebuggerPort_Write( USART_DEFAULT_PORT, buffer, len );

    // flush new characters
    DebuggerPort_Flush( USART_DEFAULT_PORT );

    va_end( arg_ptr );
}

void lcd_printf(char const * format,...)
{
    char    buffer[256];
    va_list arg_ptr;

    va_start( arg_ptr, format );

	int len = vsnprintf( buffer, sizeof(buffer), format, arg_ptr );
	if (len >= (int)sizeof(buffer)) len = sizeof(buffer) - 1; // truncated
    // flush existing characters
    DebuggerPort_Flush( USART_DEFAULT_PORT );

    // write string
    DebuggerPort_Write( USART_DEFAULT_PORT, buffer, len );

    // flush new characters
    DebuggerPort_Flush( USART_DEFAULT_PORT );

    va_end( arg_ptr );
}

#endif

/////////////////////////////////////////////////////////////////////

void InitCRuntime()
{
    //setlocale( LC_ALL, "" );
}

/////////////////////////////////////////////////////////////////////

#ifdef hal_strlen_s
#undef hal_strlen_s
int hal_strlen_s(char const*str)
{
    return(strlen(str));
}
#define hal_strlen_s( str ) strlen(str)
#endif

#ifdef hal_strncmp_s
#undef hal_strncmp_s
int hal_strncmp_s(const char* str1, const char* str2, size_t num )
{
    return(strncmp(str1, str2, num));
}
#define hal_strncmp_s( str1, str2, num ) strncmp(str1, str2, num)
#endif

///////////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef __cplusplus
void MFabort(void)
{
}
#endif


//-//
static void StopRuntime()
{
	uItron4_EV3_StopMotors(); // whatever the program left running

	HAL_Uninitialize();

	HAL_Time_Uninitialize(); // stops NETMF_TIMER_TASK
}

// Returns the size of the assemblies at the start of the buffer. This can be
// less than the file size: the tools pad TINYCLR.DAT, and the runtime stops
// looking for assemblies at the padding.
static int GetAssembliesSize( const char* start, int size )
{
	const int headerSize = 124; // sizeof(CLR_RECORD_ASSEMBLY)
	const int endOfTable = 100; // startOfTables[TBL_EndOfAssembly]
	int pos = 0;

	while (pos + headerSize <= size && memcmp(start + pos, "MSSpot1", 8) == 0)
	{
		UINT32 length = *(const UINT32*)(start + pos + endOfTable);

		if (length < (UINT32)headerSize || length > (UINT32)(size - pos)) break; // damaged
		pos += (length + 3) & ~3;
	}

	return pos;
}

int MFmain()
{
	int size;
	int appSize;

	uItron4_assembly = (char *) "TINYCLR.DAT";

	// Assembly IOs
	size = uItron4_loadAssembly(uItron4_assembly, TinyClr_Dat_Start, UITRON4_ASSEMBLY_SIZE);
	if (size <= 0)
	{
#if !defined(BUILD_RTM)
		debug_printf("MFmain: failed to load %s (%d)\r\n", uItron4_assembly, size);
#endif
		return (size < 0) ? size : -1; // nothing has been started yet
	}

	// the previous run may have loaded a bigger file
	memset(TinyClr_Dat_Start + size, 0, UITRON4_ASSEMBLY_SIZE - size);

	// the managed program goes right behind the system assemblies; without it
	// the runtime starts and ends at once
	size = GetAssembliesSize(TinyClr_Dat_Start, size);
	appSize = uItron4_loadAssembly((char *) "APP.PE", TinyClr_Dat_Start + size, UITRON4_ASSEMBLY_SIZE - size);
	if (appSize < 0 && appSize != -2)
	{
#if !defined(BUILD_RTM)
		debug_printf("MFmain: failed to load APP.PE (%d)\r\n", appSize);
#endif
		return appSize - 10;
	}

	// CPU_Reset() and CPU_Halt() come back here through longjmp()
	switch (setjmp(guItron4_ResetBuffer))
	{
	case RESTART:
#if !defined(BUILD_RTM)
		debug_printf("MFmain: restart\r\n");
#endif
		StopRuntime();
		// fall through
	case 0:
		InitCRuntime();

		CPU_Initialize();

		HAL_Time_Initialize();

		HAL_Initialize();

		ApplicationEntryPoint();
		break;

	default: // SHUTDOWN
#if !defined(BUILD_RTM)
		debug_printf("MFmain: shutdown\r\n");
#endif
		break;
	}

	StopRuntime();

	return (appSize > 0) ? 0 : 1;
}

///////////////////////////////////////////////////////////////////////////////////////////

// Helpers //

extern "C" {

	void periodic_timer()
	{
		// this also schedules the next one, if there is one
		HAL_COMPLETION::DequeueAndExec();
	}
}
///////////////////////////////////////////////////////////////////////////////////////////
