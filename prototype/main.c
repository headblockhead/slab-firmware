#include "edbus.h"
#include "pico/stdlib.h"
#include <stdio.h>

edbus_message_t m = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0xAAAAAAAA, 0x00010000,
};

void interchange_edbus_message_handler(const uint32_t data[static 7]) {}

void interchange_edbus_event_handler(edbus_event_t event) {
  switch (event) {
  case EDBUS_EVENT_RX_RECV:
    break;
  case EDBUS_EVENT_RX_BAD_CRC:
    gpio_put(PICO_DEFAULT_LED_PIN, 1);
    gpio_put(9, 0);
    break;
  case EDBUS_EVENT_TX_ARBITRATION_LOSS_RETRY:
    gpio_put(PICO_DEFAULT_LED_PIN, 1);
    gpio_put(10, 0);
    break;
  case EDBUS_EVENT_TX_DONE:
    gpio_put(PICO_DEFAULT_LED_PIN, 0);
    break;
  }

  gpio_put(9, 1);
  gpio_put(10, 1);
}

int main() {
  stdio_init_all();

  gpio_init(PICO_DEFAULT_LED_PIN);
  gpio_set_dir(PICO_DEFAULT_LED_PIN, true);
  gpio_init(9);
  gpio_set_dir(9, true);
  gpio_init(10);
  gpio_set_dir(10, true);

  edbus_config_t c = edbus_get_default_config(
      6, 7, interchange_edbus_message_handler, interchange_edbus_event_handler);
  edbus_init(&c);

  while (true) {
    edbus_insert_crc_send_blocking(m);

    tight_loop_contents();
  }
}
