using System;
using System.Threading;
using Microsoft.SPOT;
using Toppers.EV3;

namespace HelloEV3
{
    public class Program
    {
        private static int s_ticks;

        public static void Main()
        {
            Debug.Print("Hello, EV3!");

            // a timer and a thread run next to the main thread
            Timer timer = new Timer(new TimerCallback(OnTimer), null, 100, 100);
            Thread worker = new Thread(new ThreadStart(Work));
            worker.Start();

            for (int i = 1; i <= 5; i++)
            {
                Debug.Print("main " + i.ToString());
                Thread.Sleep(500);
            }

            worker.Join();
            timer.Dispose();

            try
            {
                throw new InvalidOperationException("test");
            }
            catch (InvalidOperationException e)
            {
                Debug.Print("caught: " + e.Message);
            }

            Debug.Print("timer ticks: " + s_ticks.ToString());

            RunMotorWithTouchSensor();

            Debug.Print("Bye!");

            // returning from Main ends the runtime and goes back to the menu
        }

        // Touch sensor on port 1, large motor on port A. Works without them as well.
        private static void RunMotorWithTouchSensor()
        {
            TouchSensor touch = new TouchSensor(SensorPort.Port1);
            Motor motor = new Motor(MotorPort.A, MotorType.Large);
            bool running = false;

            Lcd.Clear();
            Lcd.SetFont(LcdFont.Medium);
            Lcd.DrawString("Touch: run A", 0, 0);
            Lcd.DrawString("Back: end", 0, 20);

            while (!Buttons.IsPressed(Button.Back))
            {
                bool pressed = touch.IsPressed;

                if (pressed != running)
                {
                    running = pressed;

                    if (running) motor.Power = 50;
                    else motor.Stop(true);
                }

                Lcd.DrawString("Count: " + motor.Count.ToString() + "     ", 0, 50);
                Thread.Sleep(50);
            }

            motor.Stop(false);
        }

        private static void Work()
        {
            for (int i = 1; i <= 3; i++)
            {
                Debug.Print("worker " + i.ToString());
                Thread.Sleep(700);
            }
        }

        private static void OnTimer(object state)
        {
            s_ticks++;
        }
    }
}
