#include <unistd.h>
#include <stdint.h>
#include <fcntl.h>
#include "system.h"
#include "altera_avalon_pio_regs.h"
#include "altera_avalon_uart_regs.h"

static void print_string(int fd, const char *str) {
    uint8_t len = 0;
    while (str[len] != '\0') {
        len++;
    }
    write(fd, str, len);
}

int main() {

    int jtag_in_fd  = STDIN_FILENO;
    int jtag_out_fd = STDOUT_FILENO;
    int std_flags   = fcntl(jtag_in_fd, F_GETFL, 0);
    fcntl(jtag_in_fd, F_SETFL, std_flags | O_NONBLOCK);

    // 2. Open Bluetooth UART (fd for both read & write) at 38400 bps, IF bt_fd is valid.
    int bt_fd = open(UART_0_NAME, O_RDWR | O_NONBLOCK);
    if (bt_fd >= 0) {
        IOWR_ALTERA_AVALON_UART_DIVISOR(UART_0_BASE, 1301);
    }

    // 3. Turn all 10 LEDs off when it starts up...
    uint32_t led_state = 0x000;
    IOWR_ALTERA_AVALON_PIO_DATA(PIO_0_BASE, led_state);

    print_string(jtag_out_fd, "------------------ BT / JTAG Ready -------------------\r\n");
    print_string(jtag_out_fd, "Press 0-9 on PC or Phone to toggle LEDR[0..9]\r\n");

    if (bt_fd < 0) {
        print_string(jtag_out_fd, "Error when trying to open /dev/uart_0 (Bluetooth)\r\n");
    }

    char input = 0;

    while (1) {
        usleep(1000); // Sleep 1 ms per loop

        // 1. Check JTAG Terminal (read from jtag_in_fd, write to jtag_out_fd)
        if (read(jtag_in_fd, &input, 1) > 0) {
            write(jtag_out_fd, &input, 1);           // Echo to PC terminal
            if (bt_fd >= 0) write(bt_fd, &input, 1); // Send to Bluetooth phone
            if (input >= '0' && input <= '9') {
                led_state ^= (1U << (input - '0'));
                IOWR_ALTERA_AVALON_PIO_DATA(PIO_0_BASE, led_state);
            }
        }

        // 2. Check Bluetooth UART (read & write with single bt_fd)
        if (bt_fd >= 0 && read(bt_fd, &input, 1) > 0) {
            write(jtag_out_fd, &input, 1); // Mirror to PC terminal
            write(bt_fd, &input, 1);       // Echo back to Bluetooth phone
            if (input >= '0' && input <= '9') {
                led_state ^= (1U << (input - '0'));
                IOWR_ALTERA_AVALON_PIO_DATA(PIO_0_BASE, led_state);
            }
        }
    }

    if (bt_fd >= 0) close(bt_fd);
    return 0;
}
