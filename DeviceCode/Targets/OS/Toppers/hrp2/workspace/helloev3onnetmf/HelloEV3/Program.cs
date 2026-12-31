using System;
using System.Threading;
using Microsoft.SPOT;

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
            Debug.Print("Bye!");

            // returning from Main ends the runtime and goes back to the menu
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
