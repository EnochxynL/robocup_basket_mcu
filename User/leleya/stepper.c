/* stepper.c */
#include "stepper.h"

void Stepper_Init(StepperMotor* m, 
                 GPIO_TypeDef* dir_port, uint16_t dir_pin,
                 GPIO_TypeDef* en_port, uint16_t en_pin,
                 TIM_HandleTypeDef* timer, uint32_t channel) 
{
  m->dir_port = dir_port;
  m->dir_pin = dir_pin;
  m->en_port = en_port;
  m->en_pin = en_pin;
  m->timer = timer;
  m->channel = channel;
  m->step_count = 0;
  m->total_steps = 0;
  m->home_offset = 0;        // ???????
  m->absolute_position = 0;  // ???????
  
  HAL_GPIO_WritePin(m->en_port, m->en_pin, GPIO_PIN_RESET); // ????
  __HAL_TIM_SET_COMPARE(timer, channel, 1); // ?????
}

void Stepper_Move_Speed(StepperMotor* m, uint32_t steps, uint8_t direction, uint32_t speed_hz) 
{
  HAL_GPIO_WritePin(m->dir_port, m->dir_pin, direction ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(m->en_port, m->en_pin, GPIO_PIN_RESET); // ????

  m->total_steps = steps;
  m->step_count = 0;

  // ???????
  uint32_t timer_clk = HAL_RCC_GetPCLK1Freq();
  uint32_t psc = m->timer->Instance->PSC + 1;
  uint32_t arr = (timer_clk / psc) / speed_hz - 1;
  if(arr < 1) arr = 1;

  HAL_TIM_PWM_Stop(m->timer, m->channel);
  __HAL_TIM_DISABLE_IT(m->timer, TIM_IT_UPDATE);

  __HAL_TIM_SET_AUTORELOAD(m->timer, arr);
  __HAL_TIM_SET_COMPARE(m->timer, m->channel, arr / 2); // 50%???

  __HAL_TIM_ENABLE_IT(m->timer, TIM_IT_UPDATE);
  HAL_TIM_PWM_Start(m->timer, m->channel);
}

uint8_t Stepper_IsBusy(StepperMotor* m) {
  return (m->total_steps != 0);
}

void Stepper_TIM_PeriodElapsedHandler(StepperMotor* m, TIM_HandleTypeDef *htim) 
{
  if (htim == m->timer) {
    if (m->total_steps > 0) {
      m->step_count++;
      
      // ??????(????)
      if(HAL_GPIO_ReadPin(m->dir_port, m->dir_pin) == GPIO_PIN_SET) {
        m->absolute_position++;
      } else {
        m->absolute_position--;
      }
      
      if (m->step_count >= m->total_steps) {
        HAL_TIM_PWM_Stop(m->timer, m->channel);
        __HAL_TIM_DISABLE_IT(m->timer, TIM_IT_UPDATE);
        //HAL_GPIO_WritePin(m->en_port, m->en_pin, GPIO_PIN_SET); // ????
        m->total_steps = 0;
      }
    }
  }
}

// ======= ???? ======= //

// ?????????
void Stepper_SetHome(StepperMotor* m) {
  m->home_offset = m->absolute_position;
}

// ???????
void Stepper_MoveTo(StepperMotor* m, int32_t location, uint32_t speed_hz) {
  // ???????????
  int32_t relative_steps = location - (m->absolute_position - m->home_offset);
    if (relative_steps == 0) return; // 已在目标位置，直接返回
  uint8_t direction = (relative_steps >= 0) ? 1 : 0;
  
  // ????
	
  Stepper_Move_Speed(m, 
                    (uint32_t)ABS(relative_steps), 
                    direction, 
                    speed_hz);
}
