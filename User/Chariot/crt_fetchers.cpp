#include "crt_fetchers.h"

void Class_Fetchers::Init()
{
	// 捡球机构电机初始化（CAN2，ID: 0x203，角度环）
	Motor_Fetcher.Init(&hcan2, DJI_Motor_ID_0x203, DJI_Motor_Control_Method_ANGLE);
	Motor_Fetcher.PID_Angle.Init(20.0f, 10.0f, 0.5f, 0.0f, Motor_Fetcher.Get_Output_Max() * 2, Motor_Fetcher.Get_Output_Max() * 2);
	Motor_Fetcher.PID_Omega.Init(20.0f, 10.0f, 0.5f, 0.0f, Motor_Fetcher.Get_Output_Max() * 2, Motor_Fetcher.Get_Output_Max() * 2);
}

void Class_Fetchers::Set_Target_Angle(float angle)
{
	Target_Angle = angle;
	Motor_Fetcher.Set_Target_Angle(angle);
}

float Class_Fetchers::Get_Target_Angle() { return Target_Angle; }
float Class_Fetchers::Get_Now_Angle() { return Motor_Fetcher.Get_Now_Angle(); }

void Class_Fetchers::Angle_Resolution()
{
	// 直接用目标角度
	Motor_Fetcher.Set_Target_Angle(Target_Angle);
}

void Class_Fetchers::TIM_Calculate_PeriodElapsedCallback()
{

	// 角度解算
	Angle_Resolution();
	// 电机PID 
	Motor_Fetcher.TIM_PID_PeriodElapsedCallback();
}

