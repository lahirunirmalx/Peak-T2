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
#include "MillisTaskManager.h"

#ifndef NULL
#   define NULL 0
#endif

#define TASK_NEW(task) do{task = new Task_t;}while(0)
#define TASK_DEL(task) do{delete task;}while(0)

/**
  * @brief  Initialize the task list
  * @param  priorityEnable: whether priority is enabled
  * @retval None
  */
MillisTaskManager::MillisTaskManager(bool priorityEnable)
{
    PriorityEnable = priorityEnable;
    Head = NULL;
    Tail = NULL;
}

/**
  * @brief  Scheduler destructor; frees the task list memory
  * @param  None
  * @retval None
  */
MillisTaskManager::~MillisTaskManager()
{
    /*Move to the list head*/
    Task_t* now = Head;
    while(true)
    {
        /*Is the current node empty?*/
        if(now == NULL)
            break;

        /*Cache the current node for deletion*/
        Task_t* now_del = now;

        /*Move to the next node*/
        now = now->Next;

        /*Delete the cached node*/
        TASK_DEL(now_del);
    }
}

/**
  * @brief  Register a task with a given interval
  * @param  func: task function pointer
  * @param  timeMs: task period in milliseconds
  * @param  state: task enabled state
  * @retval Task node address
  */
MillisTaskManager::Task_t* MillisTaskManager::Register(TaskFunction_t func, uint32_t timeMs, bool state)
{
    /*Look up the function*/
    Task_t* task = Find(func);

    /*Already registered*/
    if(task != NULL)
    {
        /*Update the info*/
        task->Time = timeMs;
        task->State = state;
        return task;
    }

    /*Allocate memory for the new task*/
    TASK_NEW(task);

    /*Allocation success?*/
    if(task == NULL)
    {
        return NULL;
    }

    task->Function = func;        // task callback
    task->Time = timeMs;          // task period
    task->State = state;          // task state
    task->TimePrev = 0;           // previous trigger time
    task->TimeCost = 0;           // execution cost
    task->TimeError = 0;          // timing error
    task->Next = NULL;            // next node

    /*If the task list is empty*/
    if(Head == NULL)
    {
        /*Use the current task as the list head*/
        Head = task;
    }
    else
    {
        /*Append the task to the tail of the list*/
        Tail->Next = task;
    }

    /*Set the current task as the new list tail*/
    Tail = task;
    return task;
}

/**
  * @brief  Find a task and return its node
  * @param  func: task function pointer
  * @retval Task node address
  */
MillisTaskManager::Task_t* MillisTaskManager::Find(TaskFunction_t func)
{
    Task_t* now = Head;
    Task_t* task = NULL;
    while(true)
    {
        if(now == NULL)// is the current node empty?
            break;

        if(now->Function == func)// function-pointer match?
        {
            task = now;
            break;
        }

        now = now->Next;// move to the next node
    }
    return task;
}

/**
  * @brief  Get the node preceding the given one
  * @param  task: current task node
  * @retval Previous task node address
  */
MillisTaskManager::Task_t* MillisTaskManager::GetPrev(Task_t* task)
{
    Task_t* now = Head;    // current node
    Task_t* prev = NULL;   // previous node
    Task_t* retval = NULL; // node to return

    /*Walk the list*/
    while(true)
    {
        /*If the current node is empty*/
        if(now == NULL)
        {
            /*End of traversal*/
            break;
        }

        /*If the current node matches the search target*/
        if(now == task)
        {
            /*Capture the previous node and return*/
            retval = prev;
            break;
        }

        /*Remember the current node as the previous one*/
        prev = now;

        /*Advance to the next node*/
        now = now->Next;
    }
    return retval;
}

/**
* @brief  Deregister a task (use with care, not thread-safe)
  * @param  func: task function pointer
  * @retval true: success; false: failure
  */
bool MillisTaskManager::Logout(TaskFunction_t func)
{
    Task_t* task = Find(func);
    if(task == NULL)
        return false;

    Task_t* prev = GetPrev(task); // previous node
    Task_t* next = task->Next;    // next node

    /*If the removed node is at the head*/
    if(prev == NULL && next != NULL)
    {
        /*Use the next node as the new head*/
        Head = next;
    }
    /*If the removed node is at the tail*/
    else if(prev != NULL && next == NULL)
    {
        /*Use the previous node as the new tail*/
        prev->Next = NULL;
    }
    /*If the removed node is in the middle*/
    else if(prev != NULL && next != NULL)
    {
        /*Link the previous node to the next node*/
        prev->Next = next;
    }

    /*Delete the current node*/
    TASK_DEL(task);

    return true;
}

/**
  * @brief  Control a task's state
  * @param  func: task function pointer
  * @param  state: task state
  * @retval true: success; false: failure
  */
bool MillisTaskManager::SetState(TaskFunction_t func, bool state)
{
    Task_t* task = Find(func);
    if(task == NULL)
        return false;

    task->State = state;
    return true;
}

/**
  * @brief  Set a task's execution period
  * @param  func: task function pointer
  * @param  timeMs: task execution period
  * @retval true: success; false: failure
  */
bool MillisTaskManager::SetIntervalTime(TaskFunction_t func, uint32_t timeMs)
{
    Task_t* task = Find(func);
    if(task == NULL)
        return false;

    task->Time = timeMs;
    return true;
}

#if (MTM_USE_CPU_USAGE == 1)
#include "Arduino.h"                // needed for micros()
static uint32_t UserFuncLoopUs = 0; // accumulated time
/**
  * @brief  Get CPU usage
  * @param  None
  * @retval CPU usage, 0~100%
  */
float MillisTaskManager::GetCPU_Usage()
{
    static uint32_t MtmStartUs;
    float usage = (float)UserFuncLoopUs / (micros() - MtmStartUs) * 100.0f;

    if(usage > 100.0f)
        usage = 100.0f;

    MtmStartUs = micros();
    UserFuncLoopUs = 0;
    return usage;
}
#endif

/**
  * @brief  Compute elapsed time
  * @param  nowTick: current tick
  * @param  prevTick: previous tick
  * @retval Elapsed time
  */
uint32_t MillisTaskManager::GetTickElaps(uint32_t nowTick, uint32_t prevTick)
{
    uint32_t actTime = nowTick;

    if(actTime >= prevTick)
    {
        prevTick = actTime - prevTick;
    }
    else
    {
        prevTick = /*UINT32_MAX*/0xFFFFFFFF - prevTick + 1;
        prevTick += actTime;
    }

    return prevTick;
}

/**
  * @brief  Get the cost of a single task execution (us)
  * @param  func: task function pointer
  * @retval Single-execution cost in microseconds
  */
uint32_t MillisTaskManager::GetTimeCost(TaskFunction_t func)
{
    Task_t* task = Find(func);
    if(task == NULL)
        return 0;

    return task->TimeCost;
}

/**
  * @brief  Scheduler core
  * @param  tick: millisecond-resolution system clock
  * @retval None
  */
void MillisTaskManager::Running(uint32_t tick)
{
    Task_t* now = Head;
    while(true)
    {
        /*Is the current node empty?*/
        if(now == NULL)
        {
            /*End of traversal*/
            break;
        }

        if(now->Function != NULL && now->State)
        {
            uint32_t elapsTime = GetTickElaps(tick, now->TimePrev);
            if(elapsTime >= now->Time)
            {
                /*Compute timing error; larger error means worse real-time behavior*/
                now->TimeError = elapsTime - now->Time;

                /*Record the timestamp*/
                now->TimePrev = tick;

#if (MTM_USE_CPU_USAGE == 1)
                /*Record start time*/
                uint32_t start = micros();

                /*Run the task*/
                now->Function();

                /*Measure run time*/
                uint32_t timeCost = micros() - start;

                /*Save run time*/
                now->TimeCost = timeCost;

                /*Accumulate total time*/
                UserFuncLoopUs += timeCost;
#else
                now->Function();
#endif

                /*Check whether priority mode is enabled*/
                if(PriorityEnable)
                {
                    /*End of traversal*/
                    break;
                }
            }
        }

        /*Move to the next node*/
        now = now->Next;
    }
}
