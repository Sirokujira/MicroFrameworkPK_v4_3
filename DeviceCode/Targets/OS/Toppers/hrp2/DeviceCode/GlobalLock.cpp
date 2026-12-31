////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Copyright (c) Microsoft Corporation.  All rights reserved.
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "tinyhal.h"
   
////////////////////////////////////////////////////////////////////////////////////////////////////

#include "uItron4API.h"

// The interrupt mask is emulated, see uItron4API.c.

#define ENABLE_STATE 0

SmartPtr_IRQ::SmartPtr_IRQ(void* context)
{
    m_context = context;
    Disable();
}

SmartPtr_IRQ::~SmartPtr_IRQ()
{
    Restore();
}

BOOL SmartPtr_IRQ::WasDisabled()
{
    return (m_state != ENABLE_STATE);
}

void SmartPtr_IRQ::Acquire()
{
    if(m_state != ENABLE_STATE)
    {
        Disable();
    }
}

void SmartPtr_IRQ::Release()
{
    if(m_state == ENABLE_STATE)
    {
        m_state = !uItron4_InterruptsAreEnabled();
        uItron4_InterruptEnable();
    }
}

void SmartPtr_IRQ::Probe()
{
    if(m_state == ENABLE_STATE)
    {
        uItron4_InterruptEnable();
        uItron4_InterruptDisable();
    }
}

BOOL SmartPtr_IRQ::GetState(void* context)
{
    return uItron4_InterruptsAreEnabled();
}

BOOL SmartPtr_IRQ::ForceDisabled(void* context)
{
    BOOL enabled = uItron4_InterruptsAreEnabled();

    uItron4_InterruptDisable();

    return enabled;
}

BOOL SmartPtr_IRQ::ForceEnabled(void* context)
{
    BOOL enabled = uItron4_InterruptsAreEnabled();

    uItron4_InterruptEnable();

    return enabled;
}

void SmartPtr_IRQ::Disable()
{
    m_state = !uItron4_InterruptsAreEnabled();
    uItron4_InterruptDisable();
}

void SmartPtr_IRQ::Restore()
{
    if(m_state == ENABLE_STATE)
    {
        uItron4_InterruptEnable();
    }
}
