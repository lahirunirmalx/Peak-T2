/**
  ******************************************************************************
  * @file    ButtonEvent.h
  * @author  FASTSHIFT
  * @version V1.6.0
  * @date    2018-12-23
  * @brief   Non-blocking button-event driver library. Supports short-press, long-press, release and state-change events.
  * @Upgrade 2019.6.18  Added double-click and single-shot long-press events.
  * @Upgrade 2019.8.26  Added GetClicked, GetPressed, GetLongPressed non-event-mode support.
  * @Upgrade 2019.12.4  Redesigned the event callback so that all events use a single EventAttach.
                        Added Click, LongPressed and LongPressRepeat events.
  * @Upgrade 2020.6.12  Merged ButtonEvent_Type into the ButtonEvent class.
  * @Upgrade 2021.3.22  Added EVENT_SHORT_CLICKED and EVENT_PRESSING.
                        Cleaned up naming and removed unnecessary flag bits.
                        EventMonitor() parameter now uses bool; removed the unified NoPressState.
  * @Upgrade 2021.5.12  Added EventType.inc, a cleaner way to auto-generate the enum + string list.
                        FuncCallBack_t -> FuncCallback_t.
  ******************************************************************************
  * @attention
  * A millisecond-resolution system clock must be provided; the user must define GET_TICK() in ButtonEvent.cpp.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __BUTTON_EVENT_H
#define __BUTTON_EVENT_H

#include <stdint.h>

class ButtonEvent
{
private:
    typedef void(*FuncCallback_t)(ButtonEvent* btn, int event);

public:
    typedef enum
    {
#       define EVENT_DEF(evt) evt
#       include "EventType.inc"
#       undef EVENT_DEF
        _EVENT_LAST
    } Event_t;

public:
    bool IsPressed;
    bool IsClicked;
    bool IsLongPressed;

public:
    ButtonEvent(
        uint16_t longPressTime = 500,
        uint16_t longPressTimeRepeat = 200,
        uint16_t doubleClickTime = 200
    );
    void EventAttach(FuncCallback_t function);
    void EventMonitor(bool isPress);

    const char* GetEventString(uint16_t event)
    {
        const char* eventStr[_EVENT_LAST] =
        {
#         define EVENT_DEF(evt) #evt
#         include "EventType.inc"
#         undef EVENT_DEF
        };

        return (event < _EVENT_LAST) ? eventStr[event] : "EVENT_NOT_FOUND";
    }

    inline uint16_t GetClickCnt()
    {
        uint16_t cnt = priv.clickCnt + 1;
        priv.clickCnt = 0;
        return cnt;
    }

    inline bool GetClicked()
    {
        bool n = IsClicked;
        IsClicked = false;
        return n;
    }

    inline bool GetPressed()
    {
        bool n = IsPressed;
        IsPressed = false;
        return n;
    }

    inline bool GetLongPressed()
    {
        bool n = IsLongPressed;
        IsLongPressed = false;
        return n;
    }

    operator uint8_t()
    {
        return priv.nowState;
    };


private:
    typedef enum
    {
        STATE_NO_PRESS,
        STATE_PRESS,
        STATE_LONG_PRESS
    } State_t;

private:
    struct
    {
        State_t nowState;
        uint16_t longPressTimeCfg;
        uint16_t longPressRepeatTimeCfg;
        uint16_t doubleClickTimeCfg;
        uint32_t lastLongPressTime;
        uint32_t lastPressTime;
        uint32_t lastClickTime;
        uint16_t clickCnt;
        bool isLongPressed;
        FuncCallback_t eventCallback;
    } priv;

private:
    uint32_t GetTickElaps(uint32_t prevTick);
};

#endif
