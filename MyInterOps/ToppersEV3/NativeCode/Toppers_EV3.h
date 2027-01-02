// The native methods of Toppers.EV3.Native, see ..\ManagedCode\Native.cs

#ifndef _TOPPERS_EV3_H_
#define _TOPPERS_EV3_H_

#include <TinyCLR_Runtime.h>

struct Library_Toppers_EV3_Toppers_EV3_Native
{
    TINYCLR_NATIVE_DECLARE(MotorConfig___STATIC__I4__I4__I4);
    TINYCLR_NATIVE_DECLARE(MotorSetPower___STATIC__I4__I4__I4);
    TINYCLR_NATIVE_DECLARE(MotorGetPower___STATIC__I4__I4);
    TINYCLR_NATIVE_DECLARE(MotorStop___STATIC__I4__I4__I4);
    TINYCLR_NATIVE_DECLARE(MotorRotate___STATIC__I4__I4__I4__I4);
    TINYCLR_NATIVE_DECLARE(MotorIsBusy___STATIC__I4__I4);
    TINYCLR_NATIVE_DECLARE(MotorGetCount___STATIC__I4__I4);
    TINYCLR_NATIVE_DECLARE(MotorResetCount___STATIC__I4__I4);
    TINYCLR_NATIVE_DECLARE(MotorSteer___STATIC__I4__I4__I4__I4__I4);
    TINYCLR_NATIVE_DECLARE(SensorConfig___STATIC__I4__I4__I4);
    TINYCLR_NATIVE_DECLARE(SensorRead___STATIC__I4__I4__I4__I4);
    TINYCLR_NATIVE_DECLARE(TouchIsPressed___STATIC__I4__I4);
    TINYCLR_NATIVE_DECLARE(ButtonIsPressed___STATIC__I4__I4);
    TINYCLR_NATIVE_DECLARE(LcdSetFont___STATIC__I4__I4);
    TINYCLR_NATIVE_DECLARE(LcdDrawString___STATIC__I4__STRING__I4__I4);
    TINYCLR_NATIVE_DECLARE(LcdDrawLine___STATIC__I4__I4__I4__I4__I4);
    TINYCLR_NATIVE_DECLARE(LcdFillRect___STATIC__I4__I4__I4__I4__I4__I4);

    //--//

};

extern const CLR_RT_NativeAssemblyData g_CLR_AssemblyNative_Toppers_EV3;

#endif  //_TOPPERS_EV3_H_
