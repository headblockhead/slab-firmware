#include "edbus.h"
#include "pico/stdlib.h"
#include <stdio.h>

edbus_message_t m = {
    0x0F00F000, 0x0000AAAA, 0x00099410, 0x00001231,
    0xABCDEF99, 0x000FF000, 0x00000000,
};

void interchange_edbus_message_handler(const uint32_t data[static 7]) {}

void interchange_edbus_event_handler(edbus_event_t event) {
  switch (event) {
  case EDBUS_EVENT_RX_RECV:
    gpio_put(PICO_DEFAULT_LED_PIN, 0);
    break;
  case EDBUS_EVENT_RX_BAD_CRC:
    gpio_put(PICO_DEFAULT_LED_PIN, 1);
    break;
  case EDBUS_EVENT_TX_ARBITRATION_LOSS_RETRY:
    break;
  case EDBUS_EVENT_TX_DONE:
    break;
  }
}

int main() {
  stdio_init_all();

  gpio_init(PICO_DEFAULT_LED_PIN);
  gpio_set_dir(PICO_DEFAULT_LED_PIN, true);

  edbus_config_t c = edbus_get_default_config(
      6, 7, interchange_edbus_message_handler, interchange_edbus_event_handler);
  edbus_config_set_clkdiv(&c, 1);
  edbus_init(&c);

  gpio_set_drive_strength(6, GPIO_DRIVE_STRENGTH_12MA);
  gpio_set_drive_strength(7, GPIO_DRIVE_STRENGTH_12MA);
  gpio_set_slew_rate(6, GPIO_SLEW_RATE_FAST);
  gpio_set_slew_rate(7, GPIO_SLEW_RATE_FAST);

  while (true) {
    edbus_insert_crc_send_blocking(m);

    tight_loop_contents();
  }
}
