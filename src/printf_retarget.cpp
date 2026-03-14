/**
 * printf_retarget.cpp
 *
 * Forwards printf/fputs (stdout/stderr) to the PlatformIO serial monitor
 * by using the Arduino Serial object. That way baud rate and UART config
 * always match the framework (no bit corruption from clock/baud mismatch).
 *
 * On Nucleo F446RE, Serial is USART2 (ST-Link VCP). No changes to main.c
 * required; the first printf triggers Serial.begin().
 */

#include <Arduino.h>
#include <stdbool.h>

static bool s_serial_begun = false;

static void ensure_serial(void) {
  if (s_serial_begun) return;
  Serial.begin(115200);
  /* Give the UART time to stabilize before first byte */
  delay(10);
  s_serial_begun = true;
}

extern "C" int _write(int fd, char *ptr, int len) {
  if (fd != 1 && fd != 2)
    return -1;

  ensure_serial();

  if (len <= 0) return len;

  size_t n = Serial.write((const uint8_t *)ptr, (size_t)len);
  return (n == (size_t)len) ? len : -1;
}
