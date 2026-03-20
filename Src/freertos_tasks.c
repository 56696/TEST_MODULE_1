/* FreeRTOS tasks: LED blink on PC13 (500ms) and USB host processing task */

#include "FreeRTOS.h"
#include "task.h"
#include "gpio.h"

/* USB host process function provided by generated code */
extern void MX_USB_HOST_Process(void);

static void LedTask(void *pvParameters)
{
    (void) pvParameters;
    for (;;)
    {
        HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

static void UsbTask(void *pvParameters)
{
    (void) pvParameters;
    for (;;)
    {
        MX_USB_HOST_Process();
        vTaskDelay(pdMS_TO_TICKS(1));
    }
}

/*
 * Startup task: create application tasks inside a critical section,
 * then delete itself. This follows the common pattern used in many
 * FreeRTOS examples to ensure task creation is atomic at startup.
 */
static void StartupTask(void *pvParameters)
{
    (void) pvParameters;

    taskENTER_CRITICAL();
    xTaskCreate(LedTask, "LED", 128, NULL, tskIDLE_PRIORITY + 1, NULL);
    xTaskCreate(UsbTask, "USB", 256, NULL, tskIDLE_PRIORITY + 2, NULL);
    taskEXIT_CRITICAL();

    /* Delete self - startup complete. */
    vTaskDelete(NULL);
}

/* Create the startup task which will create the real application tasks. */
void CreateAppTasks(void)
{
    xTaskCreate(StartupTask, "START", 256, NULL, tskIDLE_PRIORITY + 3, NULL);
}
