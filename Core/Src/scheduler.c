#include "scheduler.h"
#include "stm32f1xx_hal.h"
#include <stddef.h>

static sTask SCH_tasks_G[SCH_MAX_TASKS];
static uint32_t SCH_count = 0u;
static uint32_t SCH_next_id = 1u;

static void SCH_Insert_Locked(sTask task, uint32_t delay)
{
    uint32_t index = 0u;
    uint32_t remaining = delay;

    while (index < SCH_count && remaining >= SCH_tasks_G[index].Delay) {
        remaining -= SCH_tasks_G[index].Delay;
        index++;
    }

    for (uint32_t i = SCH_count; i > index; i--) {
        SCH_tasks_G[i] = SCH_tasks_G[i - 1u];
    }

    task.Delay = remaining;
    task.RunMe = (remaining == 0u && index == 0u) ? 1u : 0u;
    SCH_tasks_G[index] = task;
    SCH_count++;

    if (index + 1u < SCH_count) {
        SCH_tasks_G[index + 1u].Delay -= remaining;
    }
}

static sTask SCH_Remove_At_Locked(uint32_t index)
{
    sTask removed = SCH_tasks_G[index];
    if (index + 1u < SCH_count) {
        SCH_tasks_G[index + 1u].Delay += removed.Delay;
    }
    for (uint32_t i = index; i + 1u < SCH_count; i++) {
        SCH_tasks_G[i] = SCH_tasks_G[i + 1u];
    }
    SCH_count--;
    SCH_tasks_G[SCH_count] = (sTask){0};
    if (SCH_count > 0u && SCH_tasks_G[0].Delay == 0u) {
        SCH_tasks_G[0].RunMe = 1u;
    }
    return removed;
}

void SCH_Init(void)
{
    uint32_t saved = __get_PRIMASK();
    __disable_irq();
    SCH_count = 0u;
    SCH_next_id = 1u;
    for (uint32_t i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_tasks_G[i] = (sTask){0};
    }
    __set_PRIMASK(saved);
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD)
{
    if (pFunc == NULL) return NO_TASK_ID;

    uint32_t saved = __get_PRIMASK();
    __disable_irq();
    if (SCH_count >= SCH_MAX_TASKS || SCH_next_id == NO_TASK_ID) {
        __set_PRIMASK(saved);
        return NO_TASK_ID;
    }
    sTask new_task = {pFunc, 0u, PERIOD, 0u, SCH_next_id++};
    SCH_Insert_Locked(new_task, DELAY);
    __set_PRIMASK(saved);
    return new_task.TaskID;
}

uint8_t SCH_Delete_Task(uint32_t taskID)
{
    if (taskID == NO_TASK_ID) return 0u;
    uint32_t saved = __get_PRIMASK();
    __disable_irq();
    for (uint32_t i = 0; i < SCH_count; i++) {
        if (SCH_tasks_G[i].TaskID == taskID) {
            (void)SCH_Remove_At_Locked(i);
            __set_PRIMASK(saved);
            return 1u;
        }
    }
    __set_PRIMASK(saved);
    return 0u;
}

void SCH_Update(void)
{
    if (SCH_count == 0u) return;
    if (SCH_tasks_G[0].Delay > 0u) SCH_tasks_G[0].Delay--;
    if (SCH_tasks_G[0].Delay == 0u) SCH_tasks_G[0].RunMe = 1u;
}

void SCH_Dispatch_Tasks(void)
{
    for (;;) {
        uint32_t saved = __get_PRIMASK();
        __disable_irq();
        if (SCH_count == 0u || SCH_tasks_G[0].RunMe == 0u) {
            __set_PRIMASK(saved);
            return;
        }
        sTask running = SCH_Remove_At_Locked(0u);
        __set_PRIMASK(saved);

        running.pTask();

        if (running.Period > 0u) {
            saved = __get_PRIMASK();
            __disable_irq();
            if (SCH_count < SCH_MAX_TASKS) {
                SCH_Insert_Locked(running, running.Period);
            }
            __set_PRIMASK(saved);
        }
    }
}

uint32_t SCH_Get_Task_Count(void)
{
    uint32_t saved = __get_PRIMASK();
    __disable_irq();
    uint32_t value = SCH_count;
    __set_PRIMASK(saved);
    return value;
}
