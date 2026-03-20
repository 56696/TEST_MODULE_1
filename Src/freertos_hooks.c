/* Simple FreeRTOS application hook implementations to satisfy linker.
 * Placeholders: adapt behavior as needed for your application. */

#include "FreeRTOS.h"
#include "task.h"

/* Called from each tick when configUSE_TICK_HOOK is set to 1. */
void vApplicationTickHook( void )
{
    /* Optional: user code executed every RTOS tick. */
}

/* Called if a stack overflow is detected when configCHECK_FOR_STACK_OVERFLOW is
 * set to 1 or 2. */
void vApplicationStackOverflowHook( TaskHandle_t xTask, char *pcTaskName )
{
    ( void ) xTask;
    ( void ) pcTaskName;

    taskDISABLE_INTERRUPTS();
    for( ;; )
    {
        /* Stay here to aid debugging. */
    }
}

/* Called when a call to pvPortMalloc() fails (if configUSE_MALLOC_FAILED_HOOK is 1). */
void vApplicationMallocFailedHook( void )
{
    taskDISABLE_INTERRUPTS();
    for( ;; )
    {
        /* Stay here to aid debugging. */
    }
}

/* Called on each iteration of the idle task if configUSE_IDLE_HOOK is 1. */
void vApplicationIdleHook( void )
{
    /* Optional: place low-priority background processing here. */
}
