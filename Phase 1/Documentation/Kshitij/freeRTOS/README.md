# FreeRTOS

These are my personal notes from learning **FreeRTOS**. I am documenting the concepts, APIs and examples as I learn them.

## Topics Covered

- RTOS Fundamentals
- Context Switching
- Busy Waiting
- ISR vs RTOS Approach
- FreeRTOS and CMSIS-RTOS
- Task Creation
- Task Priority Management
- Task States
- Blocking State
- Task Delay APIs
- Idle Task and Idle Hook
- Tick Hook
- Queues
- Blocking on Queue Reads and Writes
- Queue APIs
- Queue Sets

---

## 1. RTOS Fundamentals

RTOS stands for **Real-Time Operating System**. It is an operating system designed to execute tasks within a specific time limit. In an RTOS not only the output but also the time taken to produce that output is important.

Unlike a general-purpose operating system an RTOS focuses on predictable timing and responding to events within a given deadline. It is commonly used in embedded systems where different tasks need to run at the right time.

### Types of Real-Time Operating Systems

1. Hard Real-Time Operating System

In a Hard RTOS, every task must be completed within its specified deadline. Missing even a single deadline can lead to system failure or dangerous situations.

Examples:
- Airbag control systems in cars.
- Aircraft control systems.
- Medical equipment such as pacemakers.

2. Soft Real-Time Operating System

In a Soft RTOS, meeting deadlines is important, but missing a deadline does not cause complete system failure. It may affect performance or user experience.

Examples:
- Video streaming.
- Audio and video playback.
- Online gaming.

### Examples of RTOS

- FreeRTOS
- Zephyr RTOS
- ThreadX

### Context Switching

Context switching is the process of saving the execution state of the currently running task and restoring the execution state of another task.

Since a processor such as ARM Cortex-M has a single CPU core, multiple tasks share the processor.

During context switching:

1. The execution state of the currently running task is saved on its stack.
2. The scheduler selects the next task to execute.
3. The execution state of the next task is restored from its stack.
4. Execution continues from where the selected task was previously paused.

This allows multiple tasks to share the CPU.

### Busy Waiting

In busy waiting, the processor continuously checks the status of an event or peripheral.

For example, if multiple sensors are connected, the processor repeatedly checks whether each sensor is ready to provide data. If a sensor is not ready, the processor keeps checking its status. This consumes CPU time even when no event has occurred.

![Busy Waiting Diagram](Images/BusyWait.png)

---

## 2. ISR vs RTOS Approach

### Interrupt Service Routine (ISR)

An ISR is executed when an interrupt occurs. Instead of continuously checking a peripheral the processor responds when the hardware generates an interrupt. ISRs should be kept short and should perform only necessary time-critical operations.

### RTOS Task-Based Approach

In an RTOS, different operations can be divided into separate tasks.

For example:

| Task | Responsibility |
|---|---|
| Task 1 | Take Action |
| Task 2 | Check LiDAR Status |
| Task 3 | Check Radar Status |
| Task 4 | Check Camera Status |

The scheduler manages the execution of these tasks according to their priorities and states.

![ISR Task Diagram](Images/ISR.png)

![RTOS Task Diagram](Images/RTOS.png)

---

## 3. FreeRTOS and CMSIS-RTOS

FreeRTOS is a real-time kernel used in embedded systems.

CMSIS-RTOS is a standard API interface provided by ARM for working with RTOS kernels.

- **FreeRTOS:** A real-time kernel used to manage tasks and other RTOS resources.
- **CMSIS-RTOS:** Provides a standardized interface so that application code can use a common set of RTOS APIs.

CMSIS-RTOS can be used as an abstraction layer on top of FreeRTOS. They are related but are not the same thing.

---

## 4. Task Creation

In FreeRTOS, a task is an independent function that performs a particular operation.

`xTaskCreate()` API is used to create a task.

### Syntax

```c
BaseType_t xTaskCreate(
    TaskFunction_t pvTaskCode,
    const char * const pcName,
    configSTACK_DEPTH_TYPE usStackDepth,
    void *pvParameters,
    UBaseType_t uxPriority,
    TaskHandle_t *pxCreatedTask
);
```

### Parameters

- `pvTaskCode`: Address of the task function that will execute.
- `pcName`: Assigns a string name to the task.
- `usStackDepth`: Defines the stack size allocated to the task.
- `pvParameters`: Allows us to pass parameters to the task function.
- `uxPriority`: Defines the priority of the task.
- `pxCreatedTask`: Stores the handle of the created task. It can be used later to manage that task.

### Task Function

A task function looks like this:

```c
void vBlueLed(void *pvParameters)
{
    while(1)
    {
        printf("Blue LED is running\n");
    }
}
```

### Example

```c
int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_USART2_UART_Init();

    xTaskCreate(
        vBlueLed,
        "Blue LED",
        100,
        NULL,
        1,
        NULL
    );

    vTaskStartScheduler();

    while(1)
    {
        printf("Hello from STM32\n");
    }
}

void vBlueLed(void *pvParameters)
{
    while(1)
    {
        printf("vBlueLed running\n");
    }
}
```

**Note:** Once `vTaskStartScheduler()` starts successfully, the scheduler takes control and schedules the created tasks. The `while(1)` loop inside `main()` does not execute.

---

## 5. Task Priority Management

Every task in freeRTOS has a priority. The scheduler uses task priorities when selecting which Ready task should execute.

### 1. vTaskPrioritySet()

Used to change the priority of a particular task.

```c
vTaskPrioritySet(taskHandle, priority);
```

Here:
- `taskHandle` is the handle of the task.
- `priority` is the new priority to be assigned.

To change the priority of the currently executing task (task from which we call this function), pass `NULL`:

```c
vTaskPrioritySet(NULL, priority);
```

### 2. uxTaskPriorityGet()

Used to get the priority of a particular task.

```c
uxTaskPriorityGet(taskHandle);
```

Example:

```c
UBaseType_t greenPriority;

greenPriority = uxTaskPriorityGet(greenHandle);
```

This returns the current priority of the task identified by `greenHandle`.

---

## 6. Task Management APIs

### 1. vTaskSuspend()

Suspends a task temporarily.

```c
vTaskSuspend(blueHandle);
```

The suspended task will not execute until it is resumed.

### 2. vTaskResume()

Resumes suspended task.

```c
vTaskResume(blueHandle);
```

The task moves back to the Ready state and can execute according to the scheduler.

### 3. vTaskDelete()

Deletes a task from the system.

```c
vTaskDelete(blueHandle);
```

Passing `NULL` deletes the task that calls the function.

---

## 7. Task States

A task in FreeRTOS can be in different states depending on its execution and the events it is waiting for.

Main task states are:

| State | Description |
|---|---|
| Running | Task is currently executing on the CPU |
| Ready | Task is ready to execute but is waiting for CPU time |
| Blocked | Task is waiting for a particular event or time period |
| Suspended | Task is explicitly suspended and cannot execute until resumed |

### Task State Diagram

![FreeRTOS Task State Diagram](Images/TaskStates.png)

### Understanding Task State Transitions

- **Ready to Running:** Scheduler selects the task for execution.
- **Running to Ready:** Task is preempted or gives up the CPU.
- **Running to Blocked:** Task calls a blocking API.
- **Blocked to Ready:** Event occurs or the waiting time expires.
- **Running to Suspended:** Task is suspended using `vTaskSuspend()`.
- **Suspended to Ready:** Task is resumed using `vTaskResume()`.

### Blocked State

A task can enter the Blocked state for different reasons:

1. **Time-related event:** Task waits for a specified amount of time.
2. **Synchronization event:** Task waits for a signal or event from another task or interrupt.

Blocking APIs allow a task to wait without continuously checking for an event.

For example:

```c
vTaskDelay(pdMS_TO_TICKS(100));
```

This puts the calling task into the Blocked state for the specified delay here 100ms.

---

## 8. Task Delay APIs

FreeRTOS provides different APIs for controlling task execution timing.

### 1. vTaskDelay()

Used to delay the execution of the calling task for a specified number of ticks.

```c
vTaskDelay(xTicksToDelay);
```

Example:

```c
vTaskDelay(pdMS_TO_TICKS(100));
```

`pdMS_TO_TICKS()` converts milliseconds into RTOS ticks.

```c
vTaskDelay(pdMS_TO_TICKS(200));
```

Task will remain in the Blocked state for 200ms.

### 2. vTaskDelayUntil()

Used when a task needs to execute periodically at fixed time intervals.

### Syntax

```c
vTaskDelayUntil(&lastWakeTime, period);
```

Example:

```c
TickType_t lastWakeTime = xTaskGetTickCount();

const TickType_t period = pdMS_TO_TICKS(500);

while(1)
{
    // Perform task operation

    vTaskDelayUntil(&lastWakeTime, period);
}
```

Here the task is scheduled to execute at a fixed period of 500ms.

### Difference Between vTaskDelay() and vTaskDelayUntil()

| vTaskDelay() | vTaskDelayUntil() |
|---|---|
| Relative delay | Fixed time delay |
| Starts counting time when the function is called | Uses the previous wake-up time |
| Execution time adds to the interval between task starts | Helps maintain a consistent execution period |

### Example: vTaskDelay()

Suppose a task takes 6ms to execute and 

```c
vTaskDelay(pdMS_TO_TICKS(20));
```

The next execution will start 26ms after the previous start.

### Example: vTaskDelayUntil()

Suppose:
- Required period = 20ms
- Task execution time = 6ms

The task will execute for 6ms and then remain blocked for 14ms. Next execution starts at next scheduled 20ms interval. This helps maintain a fixed execution period.

---

## 9. Idle Task

Idle task is automatically created by FreeRTOS when the scheduler starts.

Important points:

- There must always be one task in running state, because of this Idle task automatically moves to running state when there is no task.
- Idle task has the lowest priority.
- It executes when no other Ready task is available to run.

### Idle Hook Function

FreeRTOS allows us to add application-specific functionality to the Idle task using an Idle Hook function. The function is called automatically whenever the Idle task executes.

### Syntax

```c
void vApplicationIdleHook(void)
{
    // Application-specific idle functionality
}
```

To enable the Idle Hook:

```c
#define configUSE_IDLE_HOOK 1
```

Example:

```c
void vApplicationIdleHook(void)
{
    idleTaskProfiler++;
}
```

The Idle Hook should not contain blocking operations and should be kept short.

---

## 10. Tick Hook

The Tick Hook is a function called by the FreeRTOS kernel during each RTOS tick interrupt.

It can be used for small application-specific operations that need to be performed periodically.

### Syntax

```c
void vApplicationTickHook(void)
{
    // Application-specific functionality
}
```

To enable the Tick Hook:

```c
#define configUSE_TICK_HOOK 1
```

Example:

```c
void vApplicationTickHook(void)
{
    tickCounter++;
}
```

**Important:** The Tick Hook executes in the context of the tick interrupt so lengthy operations and blocking APIs should be avoided.

---

## 11. Queues

Queue is a communication mechanism in FreeRTOS used to transfer data between tasks. FreeRTOS queues follow **FIFO(First In, First Out)**.

Queues are useful when one task needs to send data to another task.

### Passing Data by Value

When data is sent to a queue, FreeRTOS copies the item into the queue's internal storage. This is useful when passing small data items.

### Passing Data by Reference

Instead of copying the complete data, we can send a pointer to the data through the queue. This can be useful when transferring large data.

### Blocking on Queue Reads

When a task tries to receive data from an empty queue, it can enter the Blocked state for a specified period. If data becomes available during that period, the task can move back to the Ready state.

### Blocking on Queue Writes

When a task tries to send data to a full queue, it can enter Blocked state and wait for space to become available. Once there is free space, waiting task can become Ready.

---

## 12. Queue APIs

### 1. xQueueCreate()

Creates a queue with a specified number of items and item size.

### Syntax

```c
QueueHandle_t xQueueCreate(
    UBaseType_t uxQueueLength,
    UBaseType_t uxItemSize
);
```

Example:

```c
QueueHandle_t xQueue;

xQueue = xQueueCreate(queueLength, sizeof(uint32_t));
```

Parameters:

- `queueLength` – Maximum number of items the queue can hold.
- `uxItemSize` – Size of each item in bytes.

### 2. xQueueSend()

Sends data to the queue. We generally use this function.

```c
xQueueSend(xQueue, &itemToQueue, blockTime);
```

Parameters:

- `xQueue` – Handle of the queue.
- `itemToQueue` – Address of the data to be sent.
- `blockTime` – Maximum time to wait if the queue is full.

### 3. xQueueSendToFront()

Sends data to the front of a queue.

```c
xQueueSendToFront(xQueue, &itemToQueue, blockTime);
```

### 4. xQueueSendToBack()

Sends data to the back of a queue.

```c
xQueueSendToBack(xQueue, &itemToQueue, blockTime);
```

### 5. xQueueReceive()

Receives data from queue.

```c
xQueueReceive(xQueue, &buffer, blockTime);
```

Parameters:

- `xQueue` – Handle of the queue.
- `buffer` – Address of the variable where received data will be stored.
- `blockTime` – Maximum time to wait if the queue is empty.

---

## 13. Queue Sets

Queue Sets allow a task to wait for activity on multiple queues or semaphores.

Instead of checking each queue separately, a task can wait on a queue set and find out which member has become available.

### 1. xQueueCreateSet()

Creates a queue set.

### Syntax

```c
QueueSetHandle_t xQueueCreateSet(
    const UBaseType_t uxEventQueueLength
);
```

Example:

```c
QueueSetHandle_t xQueueSet;

xQueueSet = xQueueCreateSet(eventQueueLength);
```

`eventQueueLength` specifies the capacity of the queue set.

### 2. xQueueAddToSet()

Adds a queue or semaphore to an existing queue set.

### Syntax

```c
BaseType_t xQueueAddToSet(
    QueueSetMemberHandle_t xQueueOrSemaphore,
    QueueSetHandle_t xQueueSet
);
```

Example:

```c
xQueueAddToSet(queueOrSemaphoreHandle, xQueueSet);
```

Here:

- `queueOrSemaphoreHandle` – Handle of the queue or semaphore that we want to add.
- `xQueueSet` – Handle of the queue set.

---
