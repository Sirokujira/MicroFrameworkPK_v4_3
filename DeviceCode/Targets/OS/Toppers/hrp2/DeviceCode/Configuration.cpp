////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Copyright (c) Microsoft Corporation.  All rights reserved.
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <tinyhal.h>

//--//


OEM_MODEL_SKU OEM_Model_SKU;

HAL_SYSTEM_CONFIG HalSystemConfig =
{
    { TRUE },                                       // HAL_DRIVER_CONFIG_HEADER Header;
            
    //--//

    // The debugger and messaging speak a binary protocol. Keep them off the text port, because
    // that one goes to stdout, see DebuggerPort_Write() in ToppersHRP2_port.cpp.
    {                                               // UINT32      DebuggerPorts[MAX_DEBUGGERS];
        COM_DEBUG,
    },

    {                                               // Mesagging Ports
        COM_DEBUG,
    },

    //--//

    DEBUG_TEXT_PORT,                                // COM_HANDLE  DebugTextPort;
    115200,                                         // UINT32  USART_DefaultBaudRate;
    STDIO,                                          // COM_HANDLE  stdio;

    { 0xC0000000, 64*1024*1024 },                   // HAL_SYSTEM_MEMORY_CONFIG RAM1;
    { 0, 0 },                                       // HAL_SYSTEM_MEMORY_CONFIG FLASH;
};

/***************************************************************************/

// const char HalName[] = HAL_SYSTEM_NAME;

//--//

