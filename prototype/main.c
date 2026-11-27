#include "edbus.pio.h"
#include "hardware/pio.h"
#include "pico/stdlib.h"
#include <stdio.h>

int main() {
  stdio_init_all();
  sleep_ms(5000);

  PIO pio;
  uint sm;
  uint offset;

  bool success = pio_claim_free_sm_and_add_program_for_gpio_range(
      &edbus_program, &pio, &sm, &offset, 3, 1, true);
  hard_assert(success);

  uint32_t mask = (0b0) << 3;
  pio_set_input_sync_bypass_with_mask(pio, mask, mask);

  edbus_program_init(pio, sm, offset);

  uint counter = 3;
  while (counter > 0) {
    if (!pio_sm_is_rx_fifo_empty(pio, sm)) {
      uint32_t data = pio_sm_get(pio, sm);
      printf("got: 0b%032b\n", data);
      counter--;
    }
    tight_loop_contents();
  }
}
