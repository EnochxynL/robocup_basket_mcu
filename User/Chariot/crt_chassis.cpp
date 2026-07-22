/**
 * @file crt_chassis.cpp
 * @author yssickjgd (yssickjgd@mail.ustc.edu.cn)
 * @brief 四轮全向轮底盘电控
 * @version 0.1
 * @date 2023-08-29 0.1 23赛季定稿
 *
 * @copyright USTC-RoboWalker (c) 2022
 *
 */

/**
 * @brief 轮组编号（仰视图，第一象限为0号轮，逆时针）
 *   1   0
 *   
 *   2   3
 * 左前为0，左后为1，右后为2，右前为3
 */

/* Includes ------------------------------------------------------------------*/

#include "crt_chassis.h"
#include <math.h>

/* Private macros ------------------------------------------------------------*/

/* Private types -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function declarations ---------------------------------------------*/

/* Function prototypes -------------------------------------------------------*/

/**
 * @brief 底盘初始化
 *
 * @param __Velocity_X_Max X轴最大速度
 * @param __Velocity_Y_Max Y轴最大速度
 * @param __Omega_Max 最大角速度
 */
void Class_Omni_Chassis::Init(float __Velocity_X_Max, float __Velocity_Y_Max, float __Omega_Max)
{
    Velocity_X_Max = __Velocity_X_Max;
    Velocity_Y_Max = __Velocity_Y_Max;
    Omega_Max = __Omega_Max;

    //电机PID批量初始化（增大输出最大值和比例参数）
    for (int i = 0; i < 4; i++)
    {

        Motor_Wheel[i].PID_Omega.Init(1000.0f, 5000.0f, 0.01f, 0.0f, Motor_Wheel[i].Get_Output_Max() * 2, Motor_Wheel[i].Get_Output_Max() * 2);
    }

    //轮向电机
    Motor_Wheel[0].Init(&hcan1, DJI_Motor_ID_0x201);
    Motor_Wheel[1].Init(&hcan1, DJI_Motor_ID_0x202);
    Motor_Wheel[2].Init(&hcan1, DJI_Motor_ID_0x203);
    Motor_Wheel[3].Init(&hcan1, DJI_Motor_ID_0x204);
}

/**
 * @brief 速度解算
 *
 */
void Class_Omni_Chassis::Speed_Resolution()
{
    switch (Chassis_Control_Type)
    {
    case (Chassis_Control_Type_DISABLE):
    {
        //底盘失能
        for (int i = 0; i < 4; i++)
        {
            Motor_Wheel[i].Set_DJI_Motor_Control_Method(DJI_Motor_Control_Method_OPENLOOP);
            Motor_Wheel[i].PID_Omega.Set_Integral_Error(0.0f);
            Motor_Wheel[i].Set_Target_Omega(0.0f);
        }
    }
    break;
    case (Chassis_Control_Type_ABSOLUTE):
    {
        //全向轮模型
        for (int i = 0; i < 4; i++)
        {
            Motor_Wheel[i].Set_DJI_Motor_Control_Method(DJI_Motor_Control_Method_OMEGA);
        }

        //全向轮模型限速
        if (Velocity_X_Max != 0)
        {
            Math_Constrain(&Target_Velocity_X, -Velocity_X_Max, Velocity_X_Max);
        }
        if (Velocity_Y_Max != 0)
        {
            Math_Constrain(&Target_Velocity_Y, -Velocity_Y_Max, Velocity_Y_Max);
        }
        if (Omega_Max != 0)
        {
            Math_Constrain(&Target_Omega, -Omega_Max, Omega_Max);
        }

        //全向轮运动学参数
        const float wheel_radius = WHEEL_RADIUS; // 轮子半径 (m)
        const float chassis_radius = CHASSIS_RADIUS; // 底盘中心到轮子的距离 (m)
        const float sqrt2_inv = 0.7071067812f; // 1/sqrt(2) = cos(45°) = sin(45°)
        
        // 直接使用目标速度，去掉斜坡函数
        float vx = Target_Velocity_X;
        float vy = Target_Velocity_Y;
        float omega = -Target_Omega;
        
        // 四轮全向轮运动学分解
        // 轮子0 (右前): 135°方向  
        Target_Wheel_Omega[0] = (vx + vy + omega * chassis_radius) * sqrt2_inv / wheel_radius;
        
        // 轮子1 (左前): 45°方向
        Target_Wheel_Omega[1] = (-vx + vy + omega * chassis_radius) * sqrt2_inv / wheel_radius;
        
        // 轮子2 (左后): 315°方向
        Target_Wheel_Omega[2] = (-vx - vy + omega * chassis_radius) * sqrt2_inv / wheel_radius;
        // 轮子3 (右后): 225°方向
        Target_Wheel_Omega[3] = (vx - vy + omega * chassis_radius) * sqrt2_inv / wheel_radius;
       

        //设置电机目标转速
        for(int i = 0; i < 4; i++) {
            Motor_Wheel[i].Set_Target_Omega(Target_Wheel_Omega[i]);
        }

    }
    break;
    }
}

/**++
 *
 */
void Class_Omni_Chassis::TIM_Calculate_PeriodElapsedCallback()
{
    //速度解算
    Speed_Resolution();

    //各个电机具体PID
    for (int i = 0; i < 4; i++)
    {
        Motor_Wheel[i].TIM_PID_PeriodElapsedCallback();
    }
}

/************************ COPYRIGHT(C) USTC-ROBOWALKER **************************/
