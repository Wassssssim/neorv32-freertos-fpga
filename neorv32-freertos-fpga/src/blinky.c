#include <string.h>
#include "FreeRTOS.h"
#include "task.h"
#include "neorv32.h"

#define BAUD 19200

void tache_compteur(void *p) {
    uint32_t compteur = 0;
    char c;
    neorv32_uart0_puts("\r\n=== Compteur NEORV32 ===\r\n");
    neorv32_uart0_puts("ESPACE = +1  |  R = reset\r\n\r\n");
    while(1) {
        c = neorv32_uart0_getc(); // attend une touche
        if(c == ' ') {
            compteur++;
            if(compteur > 255) compteur = 0;
        }
        if(c == 'r' || c == 'R') {
            compteur = 0;
        }
        // affiche sur les LEDs
        neorv32_gpio_port_set(compteur);
        // affiche dans Tera Term
        neorv32_uart0_puts("Compteur = ");
        neorv32_uart0_putc('0' + compteur / 100);
        neorv32_uart0_putc('0' + compteur % 100 / 10);
        neorv32_uart0_putc('0' + compteur % 10);
        neorv32_uart0_puts("\r\n");
    }
}

void blinky(void) {
    neorv32_uart0_setup(BAUD, 0);
    xTaskCreate(tache_compteur, "Compteur", configMINIMAL_STACK_SIZE * 2,
                NULL, tskIDLE_PRIORITY + 1, NULL);
    vTaskStartScheduler();
    for(;;);
}
