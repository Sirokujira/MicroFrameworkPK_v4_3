using System;
using System.Threading;
using Microsoft.SPOT;
using Toppers.EV3;
namespace EV3Test {
public class Program {
    delegate void Act();
    static int s_bg;
    static bool s_stop;
    static void Bg() { while (!s_stop) { s_bg++; Thread.Sleep(20); } }
    static void P(string n, object v) { Debug.Print("T " + n + "=" + v.ToString()); }
    static void X(string n, Act a) { try { a(); Debug.Print("T " + n + "=none"); } catch (Exception e) { Debug.Print("T " + n + "=" + e.GetType().Name + ":" + e.Message); } }
    static Motor a, b;
    static ColorSensor c; static GyroSensor g; static UltrasonicSensor u; static ColorSensor gone;
    public static void Main() {
        a = new Motor(MotorPort.A, MotorType.Large); b = new Motor(MotorPort.D, MotorType.Medium);
        a.Power = -70; P("power", a.Power); P("count", a.Count); a.Stop(true); b.Stop(false);
        a.ResetCount(); P("count0", a.Count);
        a.Rotate(-360, 30); P("busy", a.IsBusy); P("wait", a.WaitForRotation(3000)); P("busy2", a.IsBusy);
        b.Rotate(90, 100); P("waitlong", b.WaitForRotation(50));
        Motor.Steer(a, b, 40, -25);
        X("p101", new Act(Bad1)); X("rot0", new Act(Bad2)); X("port", new Act(Bad3)); X("steer", new Act(Bad4)); X("same", new Act(Bad5));
        TouchSensor t = new TouchSensor(SensorPort.Port1); P("touch", t.IsPressed); P("touch", t.IsPressed);
        c = new ColorSensor(SensorPort.Port2); g = new GyroSensor(SensorPort.Port3); u = new UltrasonicSensor(SensorPort.Port4);
        P("color", c.Color); P("colorn", (int)c.Color); P("reflect", c.Reflect); P("ambient", c.Ambient);
        P("angle", g.Angle); P("rate", g.Rate); g.Reset(); P("angle", g.Angle);
        P("dist", u.Distance); P("listen", u.Listen());
        Thread th = new Thread(new ThreadStart(Bg)); th.Start();
        gone = new ColorSensor(SensorPort.Port1);
        DateTime s = DateTime.UtcNow; X("gone", new Act(Bad6)); long ms = (DateTime.UtcNow - s).Ticks / 10000; P("gonems", ms >= 5000 && ms < 5500); P("bgran", s_bg > 100); s_stop = true; th.Join();
        P("btn", Buttons.IsPressed(Button.Enter)); P("btnl", Buttons.IsPressed(Button.Left)); X("btnbad", new Act(Bad7));
        Lcd.Clear(); Lcd.SetFont(LcdFont.Medium); Lcd.DrawString("Hi", 3, 4); Lcd.DrawLine(1, 2, 177, 127); Lcd.FillRect(10, 20, 30, 40, true);
        X("rect", new Act(Bad8)); X("null", new Act(Bad9)); X("line", new Act(Bad10));
        int n = 0; for (int i = 0; i < 20000; i++) n += a.Count; P("loop", n); Lcd.DrawString(new string('x', 300), 0, 0);
        a.Power = 20;
        Debug.Print("T end=1");
    }
    static void Bad1() { a.Power = 101; } static void Bad2() { a.Rotate(5, 0); } static void Bad3() { new Motor((MotorPort)4, MotorType.Large); }
    static void Bad4() { Motor.Steer(a, null, 1, 1); } static void Bad5() { Motor.Steer(a, a, 1, 1); } static void Bad6() { int x = gone.Reflect; }
    static void Bad7() { Buttons.IsPressed((Button)6); } static void Bad8() { Lcd.FillRect(100, 0, 79, 1, true); } static void Bad9() { Lcd.DrawString(null, 0, 0); } static void Bad10() { Lcd.DrawLine(0, 0, 178, 0); }
}}
