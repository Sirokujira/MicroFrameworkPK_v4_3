using System;
using System.Threading;

namespace Toppers.EV3
{
    public enum MotorPort
    {
        A = 0,
        B = 1,
        C = 2,
        D = 3,
    }

    public enum MotorType
    {
        Medium = 1,
        Large = 2,
        Unregulated = 3,
    }

    /// <summary>A motor. All motors stop when the program ends.</summary>
    public class Motor
    {
        private readonly int m_port;

        public Motor(MotorPort port, MotorType type)
        {
            if (port < MotorPort.A || port > MotorPort.D) throw new ArgumentOutOfRangeException("port");
            if (type < MotorType.Medium || type > MotorType.Unregulated) throw new ArgumentOutOfRangeException("type");

            m_port = (int)port;
            Native.Check(Native.MotorConfig(m_port, (int)type));
        }

        /// <summary>
        /// Setting it runs the motor until Stop: -100 (full speed backward) to 100 (full speed forward).
        /// Getting it returns the current speed.
        /// </summary>
        public int Power
        {
            get { return Native.MotorGetPower(m_port); }
            set
            {
                CheckPower(value, "value");
                Native.Check(Native.MotorSetPower(m_port, value));
            }
        }

        /// <summary>The position in degrees.</summary>
        public int Count
        {
            get { return Native.MotorGetCount(m_port); }
        }

        /// <summary>True while a rotation started by Rotate is in progress.</summary>
        public bool IsBusy
        {
            get { return Native.MotorIsBusy(m_port) != 0; }
        }

        public void ResetCount()
        {
            Native.Check(Native.MotorResetCount(m_port));
        }

        /// <param name="brake">true to hold the motor, false to let it run out</param>
        public void Stop(bool brake)
        {
            Native.Check(Native.MotorStop(m_port, brake ? 1 : 0));
        }

        /// <summary>Starts to turn the motor by an angle and returns at once.</summary>
        /// <param name="degrees">negative to turn backward</param>
        /// <param name="speed">1 to 100</param>
        public void Rotate(int degrees, int speed)
        {
            if (speed < 1 || speed > 100) throw new ArgumentOutOfRangeException("speed");

            Native.Check(Native.MotorRotate(m_port, degrees, speed));
        }

        /// <summary>
        /// Waits until the rotation has finished. Other threads keep running.
        /// Returns false when it takes longer than the time-out, for example because the motor is blocked.
        /// </summary>
        public bool WaitForRotation(int millisecondsTimeout)
        {
            DateTime start = DateTime.UtcNow;

            while (IsBusy)
            {
                if ((DateTime.UtcNow - start).Ticks >= millisecondsTimeout * TimeSpan.TicksPerMillisecond) return false;
                Thread.Sleep(5);
            }

            return true;
        }

        /// <summary>Runs two motors together until Stop.</summary>
        /// <param name="power">-100 to 100</param>
        /// <param name="turnRatio">-200 to 200, 0 to go straight on</param>
        public static void Steer(Motor left, Motor right, int power, int turnRatio)
        {
            if (left == null) throw new ArgumentNullException("left");
            if (right == null) throw new ArgumentNullException("right");
            if (left.m_port == right.m_port) throw new ArgumentException("right");
            CheckPower(power, "power");
            if (turnRatio < -200 || turnRatio > 200) throw new ArgumentOutOfRangeException("turnRatio");

            Native.Check(Native.MotorSteer(left.m_port, right.m_port, power, turnRatio));
        }

        private static void CheckPower(int power, string name)
        {
            if (power < -100 || power > 100) throw new ArgumentOutOfRangeException(name);
        }
    }
}
