#ifndef CRT_BOOSTER_H
#define CRT_BOOSTER_H

#include "dvc_djimotor.h"

class Class_Booster {
public:
    // 两个摩擦轮电机
    Class_DJI_Motor_C620 Motor_Friction[2];

    void Init();
    void Set_Target_Omega(float omega_left, float omega_right);
    float Get_Target_Omega_Left();
    float Get_Target_Omega_Right();
    float Get_Now_Omega_Left();
    float Get_Now_Omega_Right();
    void TIM_Calculate_PeriodElapsedCallback();

protected:
    float Target_Omega[2] = {0.0f, 0.0f};
    void Speed_Resolution();
};

#endif // CRT_BOOSTER_H

/************************ COPYRIGHT(C) USTC-ROBOWALKER **************************/
