#ifndef CRT_FETCHERS_H
#define CRT_FETCHERS_H

#include "dvc_djimotor.h"

class Class_Fetchers {
public:
    // 只需要一个电机，角度环控制
    Class_DJI_Motor_C620 Motor_Fetcher;

    void Init();
    void Set_Target_Angle(float angle);
    float Get_Target_Angle();
    float Get_Now_Angle();
    void TIM_Calculate_PeriodElapsedCallback();

protected:
    float Target_Angle = 0.0f;
    void Angle_Resolution();
};

#endif // CRT_FETCHERS_H

/************************ COPYRIGHT(C) USTC-ROBOWALKER **************************/
