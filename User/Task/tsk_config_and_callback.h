/**
 * @file tsk_config_and_callback.h
 * @author yssickjgd (yssickjgd@mail.ustc.edu.cn)
 * @brief
 * @version 0.1
 * @date 2023-08-29 0.1 23��������
 *
 * @copyright USTC-RoboWalker (c) 2022
 *
 */


#ifndef TSK_CONFIG_AND_CALLBACK_H
#define TSK_CONFIG_AND_CALLBACK_H

/* Includes ------------------------------------------------------------------*/

#include "drv_bsp-boarda.h"
#include "drv_tim.h"
#include "crt_chassis.h"
#include "crt_booster.h"
#include "crt_fetchers.h"
#include "crt_ops.h"

/* Exported macros -----------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

/**
 * @brief 战车总控制类
 *
 */
class Class_Chariot
{
public:
    //四轮全向轮底盘
    Class_Omni_Chassis Chassis;
    //摩擦轮发射机构
    Class_Booster Booster;
    //捡球机构
    Class_Fetchers Fetchers;

    void Init();
    void TIM_Calculate_PeriodElapsedCallback();
protected:
};

/* Exported function declarations --------------------------------------------*/

void Task_Init();
void Task_Loop();

#endif

/************************ COPYRIGHT(C) USTC-ROBOWALKER **************************/
