using System;

namespace Toppers.EV3
{
    public enum Button
    {
        Left = 0,
        Right = 1,
        Up = 2,
        Down = 3,
        Enter = 4,
        Back = 5,
    }

    public static class Buttons
    {
        public static bool IsPressed(Button button)
        {
            if (button < Button.Left || button > Button.Back) throw new ArgumentOutOfRangeException("button");

            return Native.ButtonIsPressed((int)button) != 0;
        }
    }

    public enum LcdFont
    {
        Small = 0,  // 6 x 8
        Medium = 1, // 10 x 16
    }

    /// <summary>The display. Debug.Print writes to it as well.</summary>
    public static class Lcd
    {
        public const int Width = 178;
        public const int Height = 128;

        public static void Clear()
        {
            FillRect(0, 0, Width, Height, false);
        }

        public static void SetFont(LcdFont font)
        {
            if (font < LcdFont.Small || font > LcdFont.Medium) throw new ArgumentOutOfRangeException("font");

            Native.Check(Native.LcdSetFont((int)font));
        }

        /// <param name="text">ASCII only, other characters become "?"</param>
        public static void DrawString(string text, int x, int y)
        {
            if (text == null) throw new ArgumentNullException("text");

            Native.Check(Native.LcdDrawString(text, x, y));
        }

        public static void DrawLine(int x0, int y0, int x1, int y1)
        {
            if (!IsInside(x0, y0) || !IsInside(x1, y1)) throw new ArgumentOutOfRangeException();

            Native.Check(Native.LcdDrawLine(x0, y0, x1, y1));
        }

        /// <param name="black">false to clear the rectangle</param>
        public static void FillRect(int x, int y, int width, int height, bool black)
        {
            if (!IsInside(x, y) || width < 0 || height < 0 || width > Width - x || height > Height - y)
            {
                throw new ArgumentOutOfRangeException();
            }

            Native.Check(Native.LcdFillRect(x, y, width, height, black ? 1 : 0));
        }

        private static bool IsInside(int x, int y)
        {
            return x >= 0 && x < Width && y >= 0 && y < Height;
        }
    }
}
