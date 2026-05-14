#include "ButtonEvent.h"

#ifdef ARDUINO
#  include "Arduino.h"
#  define GET_TICK() millis()
#endif

#ifndef GET_TICK
#  error "Please define the GET_TICK() function to get the system time "
#endif

#ifndef UINT32_MAX
#  define UINT32_MAX  4294967295u
#endif

/**
  * @brief  Button-event constructor
  * @param  LongPressTimeMs_Set: long-press trigger timeout
  * @param  LongPressTimeRepeatMs_Set: long-press repeat interval
  * @retval None
  */
ButtonEvent::ButtonEvent(
    uint16_t longPressTime,
    uint16_t longPressTimeRepeat,
    uint16_t doubleClickTime
)
{
    memset(&priv, 0, sizeof(priv));

    priv.longPressTimeCfg = longPressTime;
    priv.longPressRepeatTimeCfg = longPressTimeRepeat;
    priv.doubleClickTimeCfg = doubleClickTime;

    priv.lastLongPressTime = priv.lastClickTime = priv.lastPressTime = 0;
    priv.isLongPressed = false;
    priv.nowState = STATE_NO_PRESS;

    priv.eventCallback = NULL;
}

/**
  * @brief  Get elapsed time since the previous tick (uint32 overflow-safe)
  * @param  prevTick: previous timestamp
  * @retval elapsed time
  */
uint32_t ButtonEvent::GetTickElaps(uint32_t prevTick)
{
    uint32_t actTime = GET_TICK();

    if(actTime >= prevTick)
    {
        prevTick = actTime - prevTick;
    }
    else
    {
        prevTick = UINT32_MAX - prevTick + 1;
        prevTick += actTime;
    }

    return prevTick;
}

/**
  * @brief  Bind a button-event callback
  * @param  function: callback function pointer
  * @retval None
  */
void ButtonEvent::EventAttach(FuncCallback_t function)
{
    priv.eventCallback = function;
}

/**
  * @brief  Monitor events; recommended scan period is 10ms
  * @param  nowState: current button state
  * @retval None
  */
void ButtonEvent::EventMonitor(bool isPress)
{
    if(priv.eventCallback == NULL)
    {
        return;
    }

    if (isPress && priv.nowState == STATE_NO_PRESS)
    {
        priv.nowState = STATE_PRESS;

        IsPressed = true;
        priv.lastPressTime = GET_TICK();

        priv.eventCallback(this, EVENT_PRESSED);
        priv.eventCallback(this, EVENT_CHANGED);
    }

    if(priv.nowState == STATE_NO_PRESS)
    {
        return;
    }

    if(isPress)
    {
        priv.eventCallback(this, EVENT_PRESSING);
    }

    if (isPress && GetTickElaps(priv.lastPressTime) >= priv.longPressTimeCfg)
    {
        priv.nowState = STATE_LONG_PRESS;

        if(!priv.isLongPressed)
        {
            priv.eventCallback(this, EVENT_LONG_PRESSED);
            priv.lastLongPressTime = GET_TICK();
            IsLongPressed = priv.isLongPressed = true;
        }
        else if(GetTickElaps(priv.lastLongPressTime) >= priv.longPressRepeatTimeCfg)
        {
            priv.lastLongPressTime = GET_TICK();
            priv.eventCallback(this, EVENT_LONG_PRESSED_REPEAT);
        }
    }
    else if (!isPress)
    {
        priv.nowState = STATE_NO_PRESS;

        if(GetTickElaps(priv.lastClickTime) < priv.doubleClickTimeCfg)
        {
            priv.clickCnt++;
            priv.eventCallback(this, EVENT_DOUBLE_CLICKED);
        }

        if(priv.isLongPressed)
        {
            priv.eventCallback(this, EVENT_LONG_PRESSED_RELEASED);
        }

        priv.isLongPressed = false;
        IsClicked = true;
        priv.lastClickTime = GET_TICK();

        if(GetTickElaps(priv.lastPressTime) < priv.longPressTimeCfg)
        {
            priv.eventCallback(this, EVENT_SHORT_CLICKED);
        }

        priv.eventCallback(this, EVENT_CLICKED);
        priv.eventCallback(this, EVENT_RELEASED);
        priv.eventCallback(this, EVENT_CHANGED);
    }
}

