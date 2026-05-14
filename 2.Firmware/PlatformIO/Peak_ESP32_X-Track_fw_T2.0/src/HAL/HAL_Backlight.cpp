#include "HAL.h"
#include "Port/Display.h"

static uint32_t backlightValue = 0;

/**
  * @brief  Backlight brightness fade, driven by lv_anim
  * @param  obj: unused
  * @param  brightness: brightness value
  * @retval None
  */
static void Backlight_AnimCallback(void * obj, int32_t brightness)
{
    HAL::Backlight_SetValue(brightness);
}

/**
  * @brief  Backlight initialization
  * @param  None
  * @retval None
  */
void HAL::Backlight_Init()
{
    // /*PWM init, 1000 levels, 20KHz frequency*/
    // PWM_Init(CONFIG_SCREEN_BLK_PIN, 1000, 20000);
    // Backlight_SetValue(0);

    /*PWM init, 1024 levels, 5KHz frequency*/
    ledcSetup(0, 5000, 10);
    ledcAttachPin(CONFIG_SCREEN_BLK_PIN, 0);
    ledcWrite(0, 0);
}

/**
  * @brief  Set backlight with fade effect
  * @param  target: target brightness (0~1000 -> 0~100%)
  * @retval None
  */
void HAL::Backlight_SetGradual(uint32_t target, uint16_t time)
{
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)Backlight_AnimCallback);
    lv_anim_set_values(&a, Backlight_GetValue(), target);
    lv_anim_set_time(&a, time);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);

    lv_anim_start(&a);
}

/**
  * @brief  Get backlight brightness
  * @param  None
  * @retval current brightness (0~1000 -> 0~100%)
  */
uint32_t HAL::Backlight_GetValue()
{
    // return Timer_GetCompare(
    //            PIN_MAP[CONFIG_SCREEN_BLK_PIN].TIMx,
    //            PIN_MAP[CONFIG_SCREEN_BLK_PIN].TimerChannel
    //        );

    return backlightValue;
}

/**
  * @brief  Set backlight brightness
  * @param  val: brightness (0~1000 -> 0~100%)
  * @retval None
  */
void HAL::Backlight_SetValue(int32_t val)
{
    // CM_VALUE_LIMIT(val, 0, 1000);
    // analogWrite(CONFIG_SCREEN_BLK_PIN, val);

    val = constrain(val, 0, 1024);
    backlightValue = val;
    val =   backlightValue;
    ledcWrite(0, val);
}

/**
  * @brief  Force backlight on
  * @param  en: backlight enable
  * @retval None
  */
void HAL::Backlight_ForceLit(bool en)
{
    pinMode(CONFIG_SCREEN_BLK_PIN, OUTPUT);
    digitalWrite(CONFIG_SCREEN_BLK_PIN, en);
}
