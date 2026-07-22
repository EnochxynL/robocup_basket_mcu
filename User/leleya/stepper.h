/* stepper.h */
#ifndef __STEPPER_H
#define __STEPPER_H
#define ABS(x) ((x) < 0 ? -(x) : (x))


#include "main.h"
#include "tim.h"

typedef struct {
  GPIO_TypeDef* dir_port;
  uint16_t dir_pin;
  GPIO_TypeDef* en_port;
  uint16_t en_pin;
  TIM_HandleTypeDef* timer;
  uint32_t channel;
  volatile uint32_t step_count;
  volatile uint32_t total_steps;
  int32_t home_offset;       // ??:?????
  int32_t absolute_position; // ??:??????
} StepperMotor;

void Stepper_Init(StepperMotor* m, 
                 GPIO_TypeDef* dir_port, uint16_t dir_pin,
                 GPIO_TypeDef* en_port, uint16_t en_pin,
                 TIM_HandleTypeDef* timer, uint32_t channel);

void Stepper_Move_Speed(StepperMotor* m, uint32_t steps, uint8_t direction, uint32_t speed_hz);
uint8_t Stepper_IsBusy(StepperMotor* m);
void Stepper_TIM_PeriodElapsedHandler(StepperMotor* m, TIM_HandleTypeDef *htim);

// ????
void Stepper_SetHome(StepperMotor* m); // ?????????
void Stepper_MoveTo(StepperMotor* m, int32_t location, uint32_t speed_hz); // ???????

#endif

