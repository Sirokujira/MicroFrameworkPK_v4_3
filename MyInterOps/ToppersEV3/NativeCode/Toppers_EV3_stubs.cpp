// tinyclr.axf is linked without the TOPPERS kernel and the EV3 devices. The linker uses
// these definitions only there. The functions that hrp2 uses are in
// DeviceCode\Targets\OS\Toppers\hrp2\DeviceCode\ToppersHRP2_ev3.c.

#include "uItron4API.h"

__attribute__((weak)) int uItron4_EV3_MotorConfig(int, int) { return -1; }
__attribute__((weak)) int uItron4_EV3_MotorSetPower(int, int) { return -1; }
__attribute__((weak)) int uItron4_EV3_MotorGetPower(int) { return -1; }
__attribute__((weak)) int uItron4_EV3_MotorStop(int, int) { return -1; }
__attribute__((weak)) int uItron4_EV3_MotorRotate(int, int, int) { return -1; }
__attribute__((weak)) int uItron4_EV3_MotorIsBusy(int) { return -1; }
__attribute__((weak)) int uItron4_EV3_MotorGetCount(int) { return -1; }
__attribute__((weak)) int uItron4_EV3_MotorResetCount(int) { return -1; }
__attribute__((weak)) int uItron4_EV3_MotorSteer(int, int, int, int) { return -1; }
__attribute__((weak)) void uItron4_EV3_StopMotors(void) { }
__attribute__((weak)) int uItron4_EV3_SensorConfig(int, int) { return -1; }
__attribute__((weak)) int uItron4_EV3_SensorRead(int, int, int) { return -1; }
__attribute__((weak)) int uItron4_EV3_TouchIsPressed(int) { return -1; }
__attribute__((weak)) int uItron4_EV3_ButtonIsPressed(int) { return -1; }
__attribute__((weak)) int uItron4_EV3_LcdSetFont(int) { return -1; }
__attribute__((weak)) int uItron4_EV3_LcdDrawString(const char *, int, int) { return -1; }
__attribute__((weak)) int uItron4_EV3_LcdDrawLine(int, int, int, int) { return -1; }
__attribute__((weak)) int uItron4_EV3_LcdFillRect(int, int, int, int, int) { return -1; }
