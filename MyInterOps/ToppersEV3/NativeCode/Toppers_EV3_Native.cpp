#include "Toppers_EV3.h"
#include "uItron4API.h"

HRESULT Library_Toppers_EV3_Toppers_EV3_Native::MotorConfig___STATIC__I4__I4__I4( CLR_RT_StackFrame& stack )
{
    TINYCLR_HEADER();

    stack.SetResult_I4( uItron4_EV3_MotorConfig( stack.Arg0().NumericByRef().s4, stack.Arg1().NumericByRef().s4 ) );

    TINYCLR_NOCLEANUP_NOLABEL();
}

HRESULT Library_Toppers_EV3_Toppers_EV3_Native::MotorSetPower___STATIC__I4__I4__I4( CLR_RT_StackFrame& stack )
{
    TINYCLR_HEADER();

    stack.SetResult_I4( uItron4_EV3_MotorSetPower( stack.Arg0().NumericByRef().s4, stack.Arg1().NumericByRef().s4 ) );

    TINYCLR_NOCLEANUP_NOLABEL();
}

HRESULT Library_Toppers_EV3_Toppers_EV3_Native::MotorGetPower___STATIC__I4__I4( CLR_RT_StackFrame& stack )
{
    TINYCLR_HEADER();

    stack.SetResult_I4( uItron4_EV3_MotorGetPower( stack.Arg0().NumericByRef().s4 ) );

    TINYCLR_NOCLEANUP_NOLABEL();
}

HRESULT Library_Toppers_EV3_Toppers_EV3_Native::MotorStop___STATIC__I4__I4__I4( CLR_RT_StackFrame& stack )
{
    TINYCLR_HEADER();

    stack.SetResult_I4( uItron4_EV3_MotorStop( stack.Arg0().NumericByRef().s4, stack.Arg1().NumericByRef().s4 ) );

    TINYCLR_NOCLEANUP_NOLABEL();
}

HRESULT Library_Toppers_EV3_Toppers_EV3_Native::MotorRotate___STATIC__I4__I4__I4__I4( CLR_RT_StackFrame& stack )
{
    TINYCLR_HEADER();

    stack.SetResult_I4( uItron4_EV3_MotorRotate( stack.Arg0().NumericByRef().s4, stack.Arg1().NumericByRef().s4, stack.Arg2().NumericByRef().s4 ) );

    TINYCLR_NOCLEANUP_NOLABEL();
}

HRESULT Library_Toppers_EV3_Toppers_EV3_Native::MotorIsBusy___STATIC__I4__I4( CLR_RT_StackFrame& stack )
{
    TINYCLR_HEADER();

    stack.SetResult_I4( uItron4_EV3_MotorIsBusy( stack.Arg0().NumericByRef().s4 ) );

    TINYCLR_NOCLEANUP_NOLABEL();
}

HRESULT Library_Toppers_EV3_Toppers_EV3_Native::MotorGetCount___STATIC__I4__I4( CLR_RT_StackFrame& stack )
{
    TINYCLR_HEADER();

    stack.SetResult_I4( uItron4_EV3_MotorGetCount( stack.Arg0().NumericByRef().s4 ) );

    TINYCLR_NOCLEANUP_NOLABEL();
}

HRESULT Library_Toppers_EV3_Toppers_EV3_Native::MotorResetCount___STATIC__I4__I4( CLR_RT_StackFrame& stack )
{
    TINYCLR_HEADER();

    stack.SetResult_I4( uItron4_EV3_MotorResetCount( stack.Arg0().NumericByRef().s4 ) );

    TINYCLR_NOCLEANUP_NOLABEL();
}

HRESULT Library_Toppers_EV3_Toppers_EV3_Native::MotorSteer___STATIC__I4__I4__I4__I4__I4( CLR_RT_StackFrame& stack )
{
    TINYCLR_HEADER();

    stack.SetResult_I4( uItron4_EV3_MotorSteer( stack.Arg0().NumericByRef().s4, stack.Arg1().NumericByRef().s4, stack.Arg2().NumericByRef().s4, stack.Arg3().NumericByRef().s4 ) );

    TINYCLR_NOCLEANUP_NOLABEL();
}

HRESULT Library_Toppers_EV3_Toppers_EV3_Native::SensorConfig___STATIC__I4__I4__I4( CLR_RT_StackFrame& stack )
{
    TINYCLR_HEADER();

    stack.SetResult_I4( uItron4_EV3_SensorConfig( stack.Arg0().NumericByRef().s4, stack.Arg1().NumericByRef().s4 ) );

    TINYCLR_NOCLEANUP_NOLABEL();
}

HRESULT Library_Toppers_EV3_Toppers_EV3_Native::SensorRead___STATIC__I4__I4__I4__I4( CLR_RT_StackFrame& stack )
{
    TINYCLR_HEADER();

    stack.SetResult_I4( uItron4_EV3_SensorRead( stack.Arg0().NumericByRef().s4, stack.Arg1().NumericByRef().s4, stack.Arg2().NumericByRef().s4 ) );

    TINYCLR_NOCLEANUP_NOLABEL();
}

HRESULT Library_Toppers_EV3_Toppers_EV3_Native::TouchIsPressed___STATIC__I4__I4( CLR_RT_StackFrame& stack )
{
    TINYCLR_HEADER();

    stack.SetResult_I4( uItron4_EV3_TouchIsPressed( stack.Arg0().NumericByRef().s4 ) );

    TINYCLR_NOCLEANUP_NOLABEL();
}

HRESULT Library_Toppers_EV3_Toppers_EV3_Native::ButtonIsPressed___STATIC__I4__I4( CLR_RT_StackFrame& stack )
{
    TINYCLR_HEADER();

    stack.SetResult_I4( uItron4_EV3_ButtonIsPressed( stack.Arg0().NumericByRef().s4 ) );

    TINYCLR_NOCLEANUP_NOLABEL();
}

HRESULT Library_Toppers_EV3_Toppers_EV3_Native::LcdSetFont___STATIC__I4__I4( CLR_RT_StackFrame& stack )
{
    TINYCLR_HEADER();

    stack.SetResult_I4( uItron4_EV3_LcdSetFont( stack.Arg0().NumericByRef().s4 ) );

    TINYCLR_NOCLEANUP_NOLABEL();
}

HRESULT Library_Toppers_EV3_Toppers_EV3_Native::LcdDrawString___STATIC__I4__STRING__I4__I4( CLR_RT_StackFrame& stack )
{
    TINYCLR_HEADER();

    LPCSTR text = stack.Arg0().RecoverString(); FAULT_ON_NULL(text);

    stack.SetResult_I4( uItron4_EV3_LcdDrawString( text, stack.Arg1().NumericByRef().s4, stack.Arg2().NumericByRef().s4 ) );

    TINYCLR_NOCLEANUP();
}

HRESULT Library_Toppers_EV3_Toppers_EV3_Native::LcdDrawLine___STATIC__I4__I4__I4__I4__I4( CLR_RT_StackFrame& stack )
{
    TINYCLR_HEADER();

    stack.SetResult_I4( uItron4_EV3_LcdDrawLine( stack.Arg0().NumericByRef().s4, stack.Arg1().NumericByRef().s4, stack.Arg2().NumericByRef().s4, stack.Arg3().NumericByRef().s4 ) );

    TINYCLR_NOCLEANUP_NOLABEL();
}

HRESULT Library_Toppers_EV3_Toppers_EV3_Native::LcdFillRect___STATIC__I4__I4__I4__I4__I4__I4( CLR_RT_StackFrame& stack )
{
    TINYCLR_HEADER();

    stack.SetResult_I4( uItron4_EV3_LcdFillRect( stack.Arg0().NumericByRef().s4, stack.Arg1().NumericByRef().s4, stack.Arg2().NumericByRef().s4, stack.Arg3().NumericByRef().s4, stack.Arg4().NumericByRef().s4 ) );

    TINYCLR_NOCLEANUP_NOLABEL();
}
