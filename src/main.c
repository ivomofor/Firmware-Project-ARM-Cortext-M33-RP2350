
#include <stdbool.h>
#include <stdio.h>

#include "pico/stdlib.h"

#include "FreeRTOS.h"
#include "task.h"

#define LED_GPIO 15U
#define LED_TASK_STACK_SIZE 512U
#define LED_TASK_PRIORITY 1U

static void led_task(void *parameters)
{
    (void) parameters;

    bool led_state = false;

    while (true)
    {
        led_state = !led_state;

        gpio_put(LED_GPIO, led_state);

        printf("LED: %s\n", led_state ? "ON" : "OFF");
        fflush(stdout);

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

int main(void)
{
    stdio_init_all();

    gpio_init(LED_GPIO);
    gpio_set_dir(LED_GPIO, GPIO_OUT);
    gpio_put(LED_GPIO, false);

    sleep_ms(2000);

    printf("\nPico 2 W Final Firmware\n");
    printf("Initializing FreeRTOS...\n");
    fflush(stdout);

    BaseType_t result = xTaskCreate(
        led_task,
        "LED",
        LED_TASK_STACK_SIZE,
        NULL,
        LED_TASK_PRIORITY,
        NULL
    );

    if (result != pdPASS)
    {
        printf("ERROR: Failed to create LED task.\n");
        fflush(stdout);

        while (true)
        {
            sleep_ms(1000);
        }
    }

    printf("Starting FreeRTOS scheduler...\n");
    fflush(stdout);

    vTaskStartScheduler();

    printf("ERROR: FreeRTOS scheduler returned.\n");
    fflush(stdout);

    while (true)
    {
        tight_loop_contents();
    }
}


/*-----------------------------------------------------------
 * FreeRTOS stack overflow error hook
 *-----------------------------------------------------------*/

void vApplicationStackOverflowHook(
    TaskHandle_t task_handle,
    char *task_name)
{
    (void) task_handle;

    printf("\nERROR: Stack overflow detected in task: %s\n",
           task_name);
    fflush(stdout);

    taskDISABLE_INTERRUPTS();

    while (true)
    {
        tight_loop_contents();
    }
}
