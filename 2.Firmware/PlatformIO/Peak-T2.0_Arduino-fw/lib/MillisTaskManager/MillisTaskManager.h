/*
 * MIT License
 * Copyright (c) 2018-2020 _VIFEXTech
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the follo18wing conditions:
 * 
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
 
/**
  ******************************************************************************
  * @file    MillisTaskManager.h
  * @author  _VIFEXTech
  * @version v2.1
  * @date    2020-7-23
  * @brief   Ultra-lightweight cooperative time-sliced task scheduler. A drop-in replacement for the old millis() polling style, with no dependency on the Arduino API.
  * @Upgrade 2018.7.26  v1.0 Initial version.
  * @Upgrade 2018.10.9  v1.1 Changed the task-state flag type to bool.
  * @Upgrade 2018.11.17 v1.2 Moved the typedefs inside the class.
  * @Upgrade 2018.11.18 v1.3 Fixed a 50-day numeric-overflow bug that stalled tasks.
  * @Upgrade 2018.12.17 v1.4 Renamed TaskCtrl to TaskStateCtrl, added an interface to change the task interval, and added TaskFind for traversing the list.
  * @Upgrade 2019.2.5   v1.5 Added a destructor to free memory.
  * @Upgrade 2019.3.4   v1.6 Replaced FuncPos with an ID, added TaskFind(void_TaskFunction_t Function).
  * @Upgrade 2019.3.21  v1.7 Added priority support: priority is the task ID; lower numbers are higher priority.
  * @Upgrade 2019.4.24  v1.8 Added GetCPU_Useage() to read CPU usage.
  * @Upgrade 2019.5.8   v1.9 Added conflict checking in TaskRegister.
  * @Upgrade 2019.9.3   v2.0 Added TimeCost task-execution-cost tracking.
  * @Upgrade 2020.7.23  v2.1 Switched to a singly linked list for tasks, added GetTickElaps to handle uint32 overflow, and added timing-error recording.
  ******************************************************************************
  * @attention
  * A millisecond-resolution system clock must be provided, and Running() must be called periodically.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MILLISTASKMANAGER_H
#define __MILLISTASKMANAGER_H

#define MTM_USE_CPU_USAGE 0

#include <stdint.h>

class MillisTaskManager
{
public:
    typedef void(*TaskFunction_t)(void);// task callback
    struct Task
    {
        bool State;                // task state
        TaskFunction_t Function;   // task function pointer
        uint32_t Time;             // task period
        uint32_t TimePrev;         // last trigger timestamp
        uint32_t TimeCost;         // task execution cost (us)
        uint32_t TimeError;        // timing error
        struct Task* Next;         // next node
    };
    typedef struct Task Task_t;// task typedef

    MillisTaskManager(bool priorityEnable = false);
    ~MillisTaskManager();

    Task_t* Register(TaskFunction_t func, uint32_t timeMs, bool state = true);
    Task_t* Find(TaskFunction_t func);
    Task_t* GetPrev(Task_t* task);
    bool Logout(TaskFunction_t func);
    bool SetState(TaskFunction_t func, bool state);
    bool SetIntervalTime(TaskFunction_t func, uint32_t timeMs);
    uint32_t GetTimeCost(TaskFunction_t func);
    uint32_t GetTickElaps(uint32_t nowTick, uint32_t prevTick);
#if (MTM_USE_CPU_USAGE == 1)
    float GetCPU_Usage();
#endif
    void Running(uint32_t tick);

private:
    Task_t* Head;        // task list head
    Task_t* Tail;        // task list tail
    bool PriorityEnable; // priority enabled flag
};

#endif
