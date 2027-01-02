using System;
using System.Threading;

namespace Toppers.EV3
{
    public enum SensorPort
    {
        Port1 = 0,
        Port2 = 1,
        Port3 = 2,
        Port4 = 3,
    }

    public enum SensorColor
    {
        None = 0,
        Black = 1,
        Blue = 2,
        Green = 3,
        Yellow = 4,
        Red = 5,
        White = 6,
        Brown = 7,
    }

    public abstract class Sensor
    {
        internal const int TypeUltrasonic = 1;
        internal const int TypeGyro = 2;
        internal const int TypeTouch = 3;
        internal const int TypeColor = 4;

        // a sensor needs some seconds after it has been connected
        private const int TimeoutMilliseconds = 5000;

        internal readonly int m_port;

        internal Sensor(SensorPort port, int type)
        {
            if (port < SensorPort.Port1 || port > SensorPort.Port4) throw new ArgumentOutOfRangeException("port");

            m_port = (int)port;
            Native.Check(Native.SensorConfig(m_port, type));
        }

        // Returns "size" bytes as a signed number. Other threads keep running
        // while it waits for the sensor.
        internal int Read(int mode, int size)
        {
            lock (this) // the sensor has one mode at a time
            {
                DateTime start = DateTime.UtcNow;

                while (true)
                {
                    int value = Native.SensorRead(m_port, mode, size);

                    if (value != Native.NotReady) return value;

                    if ((DateTime.UtcNow - start).Ticks >= TimeoutMilliseconds * TimeSpan.TicksPerMillisecond)
                    {
                        throw new InvalidOperationException("No sensor on port " + (m_port + 1).ToString());
                    }

                    Thread.Sleep(5);
                }
            }
        }
    }

    public class TouchSensor : Sensor
    {
        public TouchSensor(SensorPort port) : base(port, TypeTouch)
        {
        }

        /// <summary>False as well when there is no sensor.</summary>
        public bool IsPressed
        {
            get { return Native.TouchIsPressed(m_port) != 0; }
        }
    }

    /// <summary>
    /// The properties of this and the following sensors throw an InvalidOperationException
    /// when the sensor does not answer for 5 seconds.
    /// </summary>
    public class ColorSensor : Sensor
    {
        public ColorSensor(SensorPort port) : base(port, TypeColor)
        {
        }

        public SensorColor Color
        {
            get
            {
                int value = Read(2, 1);

                return (value < 0 || value > (int)SensorColor.Brown) ? SensorColor.None : (SensorColor)value;
            }
        }

        /// <summary>Reflected light, 0 to 100.</summary>
        public int Reflect
        {
            get { return Read(0, 1); }
        }

        /// <summary>Ambient light, 0 to 100.</summary>
        public int Ambient
        {
            get { return Read(1, 1); }
        }
    }

    public class GyroSensor : Sensor
    {
        public GyroSensor(SensorPort port) : base(port, TypeGyro)
        {
        }

        /// <summary>The angle in degrees.</summary>
        public int Angle
        {
            get { return Read(0, 2); }
        }

        /// <summary>The angular speed in degrees per second.</summary>
        public int Rate
        {
            get { return Read(1, 2); }
        }

        /// <summary>Sets the angle to 0. The sensor must not move.</summary>
        public void Reset()
        {
            Read(4, 0);
        }
    }

    public class UltrasonicSensor : Sensor
    {
        public UltrasonicSensor(SensorPort port) : base(port, TypeUltrasonic)
        {
        }

        /// <summary>The distance in centimeters.</summary>
        public int Distance
        {
            get { return Read(0, 2) / 10; }
        }

        /// <summary>True when another ultrasonic sensor is heard.</summary>
        public bool Listen()
        {
            return Read(2, 1) != 0;
        }
    }
}
