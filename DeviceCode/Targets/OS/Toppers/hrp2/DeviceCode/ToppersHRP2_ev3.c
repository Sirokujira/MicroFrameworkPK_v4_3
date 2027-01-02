////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The EV3 devices for the managed library Toppers.EV3 (MyInterOps\ToppersEV3)
//
// Nothing in here waits for a device: managed threads only switch between two native calls, so a
// call that waits would stop all of them.
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "ev3api.h"
#include "platform_interface_layer.h"
#include "uItron4API.h"

extern brickinfo_t _global_ev3_brick_info; // ev3api.c

int uItron4_EV3_MotorConfig(int port, int type)
{
	return ev3_motor_config(port, type);
}

int uItron4_EV3_MotorSetPower(int port, int power)
{
	return ev3_motor_set_power(port, power);
}

int uItron4_EV3_MotorGetPower(int port)
{
	return ev3_motor_get_power(port);
}

int uItron4_EV3_MotorStop(int port, int brake)
{
	return ev3_motor_stop(port, brake != 0);
}

int uItron4_EV3_MotorRotate(int port, int degrees, int speed)
{
	return ev3_motor_rotate(port, degrees, speed, false);
}

int uItron4_EV3_MotorIsBusy(int port)
{
	// the flag of the driver is set during a rotation, see ev3_motor_rotate()
	return (*(volatile uint8_t *)_global_ev3_brick_info.motor_ready >> port) & 1;
}

int uItron4_EV3_MotorGetCount(int port)
{
	return ev3_motor_get_counts(port);
}

int uItron4_EV3_MotorResetCount(int port)
{
	return ev3_motor_reset_counts(port);
}

int uItron4_EV3_MotorSteer(int left, int right, int power, int turnRatio)
{
	return ev3_motor_steer(left, right, power, turnRatio);
}

void uItron4_EV3_StopMotors(void)
{
	int port;

	for (port = EV3_PORT_A; port < TNUM_MOTOR_PORT; port++)
	{
		if (ev3_motor_get_type(port) != NONE_MOTOR) ev3_motor_stop(port, false);
	}
}

int uItron4_EV3_SensorConfig(int port, int type)
{
	return ev3_sensor_config(port, type);
}

int uItron4_EV3_SensorRead(int port, int mode, int size)
{
	const uart_data_t *sensor = &_global_ev3_brick_info.uart_sensors[port];
	const volatile int8_t *raw;
	int ercd;

	// does nothing when the sensor is in this mode already, and is ignored
	// while the sensor starts, therefore it is repeated in every call
	ercd = uart_sensor_config(port, mode);
	if (ercd < 0) return ercd;

	if (!(*sensor->status & UART_DATA_READY)) return UITRON4_EV3_NOT_READY;

	raw = sensor->raw[*sensor->actual];

	switch (size)
	{
	case 0:
		return 0;
	case 1:
		return raw[0];
	default:
		return (int16_t)((uint8_t)raw[0] | ((uint8_t)raw[1] << 8));
	}
}

int uItron4_EV3_TouchIsPressed(int port)
{
	return ev3_touch_sensor_is_pressed(port);
}

int uItron4_EV3_ButtonIsPressed(int button)
{
	return ev3_button_is_pressed(button);
}

int uItron4_EV3_LcdSetFont(int font)
{
	return ev3_lcd_set_font(font);
}

int uItron4_EV3_LcdDrawString(const char *text, int x, int y)
{
	return ev3_lcd_draw_string(text, x, y);
}

int uItron4_EV3_LcdDrawLine(int x0, int y0, int x1, int y1)
{
	return ev3_lcd_draw_line(x0, y0, x1, y1);
}

int uItron4_EV3_LcdFillRect(int x, int y, int width, int height, int color)
{
	return ev3_lcd_fill_rect(x, y, width, height, color ? EV3_LCD_BLACK : EV3_LCD_WHITE);
}
