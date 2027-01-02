using System;
using System.Runtime.CompilerServices;

namespace Toppers.EV3
{
    // Implemented in ..\NativeCode. After changing a method here, update the
    // table and the checksum in Toppers_EV3.cpp from the stubs that the build
    // writes to BuildOutput\public\Release\Client\stubs: the runtime refuses
    // to start when they do not match.
    //
    // A negative result is a TOPPERS error code.
    internal static class Native
    {
        internal const int NotReady = int.MinValue;

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal static extern int MotorConfig(int port, int type);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal static extern int MotorSetPower(int port, int power);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal static extern int MotorGetPower(int port);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal static extern int MotorStop(int port, int brake);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal static extern int MotorRotate(int port, int degrees, int speed);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal static extern int MotorIsBusy(int port);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal static extern int MotorGetCount(int port);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal static extern int MotorResetCount(int port);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal static extern int MotorSteer(int left, int right, int power, int turnRatio);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal static extern int SensorConfig(int port, int type);

        // Switches the sensor to the mode and returns its value, or NotReady
        // while there is none yet. Never waits.
        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal static extern int SensorRead(int port, int mode, int size);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal static extern int TouchIsPressed(int port);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal static extern int ButtonIsPressed(int button);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal static extern int LcdSetFont(int font);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal static extern int LcdDrawString(string text, int x, int y);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal static extern int LcdDrawLine(int x0, int y0, int x1, int y1);

        [MethodImplAttribute(MethodImplOptions.InternalCall)]
        internal static extern int LcdFillRect(int x, int y, int width, int height, int color);

        internal static void Check(int result)
        {
            if (result < 0) throw new InvalidOperationException("EV3 error " + result.ToString());
        }
    }
}
