#include "crt_booster.h"
#include <math.h>

// 摩擦轮参数
//const float BOOSTER_WHEEL_RADIUS = 0.0772f; // 轮子半径 (m)

void Class_Booster::Init()
{
    // 两个摩擦轮电机初始化（CAN1）
    Motor_Friction[0].Init(&hcan2, DJI_Motor_ID_0x201); // 左摩擦轮（CAN2 1号）
    Motor_Friction[1].Init(&hcan2, DJI_Motor_ID_0x202); // 右摩擦轮（CAN2 2号）
    // PID参数可根据实际需求调整
    for (int i = 0; i < 2; i++) {
        Motor_Friction[i].PID_Omega.Init(1000.0f, 5000.0f, 0.01f, 0.0f, Motor_Friction[i].Get_Output_Max() * 2, Motor_Friction[i].Get_Output_Max() * 2);
    }
}

void Class_Booster::Set_Target_Omega(float omega_left, float omega_right)
{
    Target_Omega[0] = omega_left;
    Target_Omega[1] = omega_right;
    Motor_Friction[0].Set_Target_Omega(omega_left);
    Motor_Friction[1].Set_Target_Omega(omega_right);
}

float Class_Booster::Get_Target_Omega_Left() { return Target_Omega[0]; }
float Class_Booster::Get_Target_Omega_Right() { return Target_Omega[1]; }
float Class_Booster::Get_Now_Omega_Left() { return Motor_Friction[0].Get_Now_Omega(); }
float Class_Booster::Get_Now_Omega_Right() { return Motor_Friction[1].Get_Now_Omega(); }

void Class_Booster::Speed_Resolution()
{
    // 直接用目标角速度
    float omega_left = Target_Omega[0];
    float omega_right = Target_Omega[1];
    Motor_Friction[0].Set_Target_Omega(omega_left);
    Motor_Friction[1].Set_Target_Omega(omega_right);

}

void Class_Booster::TIM_Calculate_PeriodElapsedCallback()
{
    // 速度解算
    Speed_Resolution();
    // 两个摩擦轮电机PID
    for (int i = 0; i < 2; i++) {
        Motor_Friction[i].TIM_PID_PeriodElapsedCallback();
    }
}
/************************ COPYRIGHT(C) USTC-ROBOWALKER **************************/
