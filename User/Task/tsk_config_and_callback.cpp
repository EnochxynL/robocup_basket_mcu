
/**
 * @file tsk_config_and_callback.cpp
 * @author yssickjgd (yssickjgd@mail.ustc.edu.cn)
 * @brief 临时任务调度测试用函数, 后续用来存放个人定义的回调函数以及若干任务
 * @version 0.1
 * @date 2023-08-29 0.1 23赛季定稿
 *
 * @copyright USTC-RoboWalker (c) 2022
 *
 */

/**
 * @brief 注意, 每个类的对象分为专属对象Specialized, 同类可复用对象Reusable以及通用对象Generic
 *
 * 专属对象:
 * 单对单来独打独
 * 比如交互类的底盘对象, 只需要交互对象调用且全局只有一个, 这样看来, 底盘就是交互类的专属对象
 * 这种对象直接封装在上层类里面, 初始化在上层类里面, 调用在上层类里面
 *
 * 同类可复用对象:
 * 各调各的
 * 比如电机的对象, 底盘可以调用, 云台可以调用, 而两者调用的是不同的对象, 这种就是同类可复用对象
 * 电机的pid对象也算同类可复用对象, 它们都在底盘类里初始化
 * 这种对象直接封装在上层类里面, 初始化在最近的一个上层专属对象的类里面, 调用在上层类里面
 *
 * 通用对象:
 * 多个调用同一个
 * 比如裁判系统对象, 底盘类要调用它做功率控制, 发射机构要调用它做出膛速度与射击频率的控制, 因此裁判系统是通用对象.
 * 这种对象以指针形式进行指定, 初始化在包含所有调用它的上层的类里面, 调用在上层类里面
 *
 */

/**
 * @brief TIM开头的默认任务均1ms, 特殊任务需额外标记时间
 *
 */

/* Includes ------------------------------------------------------------------*/

#include "tsk_config_and_callback.h"
#include "dvc_serialplot.h"
#include "crt_booster.h" // 添加摩擦轮发射机构头文件
#include"stepper.h"

/* Private macros ------------------------------------------------------------*/

/* Private types -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
#define DIR_Pin GPIO_PIN_1
#define DIR_GPIO_Port GPIOA
#define EN_Pin GPIO_PIN_2
#define EN_GPIO_Port GPIOA

StepperMotor motor; // ?? motor ????

void TaskABP_stepper()
{
    Stepper_TIM_PeriodElapsedHandler(&motor, &htim2);
}


bool init_finished = 0;
Class_Chariot chariot;
Class_Serialplot serialplot;    
static char Variable_Assignment_List[][SERIALPLOT_RX_VARIABLE_ASSIGNMENT_MAX_LENGTH] = {
    // 电机调PID
    "vx",
    "vy",
    "w",
    "mo",
    "angle",
    "bu"
};

/* Private function declarations ---------------------------------------------*/

/* Function prototypes -------------------------------------------------------*/

/**
 * @brief CAN1回调函数
 *
 * @param CAN_RxMessage CAN1收到的消息
 */
void Device_CAN1_Callback(Struct_CAN_Rx_Buffer *CAN_RxMessage)
{

    switch (CAN_RxMessage->Header.StdId)
    {
    case (0x201):
    {
        chariot.Chassis.Motor_Wheel[0].CAN_RxCpltCallback(CAN_RxMessage->Data);
    }
    break;
    case (0x202):
    {
        chariot.Chassis.Motor_Wheel[1].CAN_RxCpltCallback(CAN_RxMessage->Data);
    }
    break;
    case (0x203):
    {
        chariot.Chassis.Motor_Wheel[2].CAN_RxCpltCallback(CAN_RxMessage->Data);
    }
    break;
    case (0x204):
    {
        chariot.Chassis.Motor_Wheel[3].CAN_RxCpltCallback(CAN_RxMessage->Data);
    }
    break;
    }
}
/**
 * @brief CAN2回调函数
 *
 * @param CAN_RxMessage CAN2收到的消息
 */
void Device_CAN2_Callback(Struct_CAN_Rx_Buffer *CAN_RxMessage)
{
    switch (CAN_RxMessage->Header.StdId)
    {
    case (0x201):
    {
        chariot.Booster.Motor_Friction[0].CAN_RxCpltCallback(CAN_RxMessage->Data); // 左摩擦轮反馈
    }
    break;
    case (0x202):
    {
        chariot.Booster.Motor_Friction[1].CAN_RxCpltCallback(CAN_RxMessage->Data); // 右摩擦轮反馈
    }
    break;
    case (0x203):
    {
        chariot.Fetchers.Motor_Fetcher.CAN_RxCpltCallback(CAN_RxMessage->Data); // 捡球机构反馈
    }
    break;
    }
}

/**
 * @brief UART2串口绘图回调函数
 *
 * @param Buffer UART2收到的消息
 * @param Length 长度
 */
void Serialplot_UART2_Callback(uint8_t *Buffer, uint16_t Length)
{
    serialplot.UART_RxCpltCallback(Buffer);

    // 底盘四电机PID_Omega参数调节
    switch (serialplot.Get_Variable_Index())
    {
        case 0:
            chariot.Chassis.Set_Target_Velocity_X(serialplot.Get_Variable_Value());
            break;
        case 1:
            chariot.Chassis.Set_Target_Velocity_Y(serialplot.Get_Variable_Value());
            break;
        case 2:
            chariot.Chassis.Set_Target_Omega(serialplot.Get_Variable_Value());
            break;
        case 3:
            // 摩擦轮目标角速度，两个电机同设
            chariot.Booster.Set_Target_Omega(serialplot.Get_Variable_Value(), serialplot.Get_Variable_Value());
            break;
        case 4:
            // 捡球机构目标角度
            chariot.Fetchers.Set_Target_Angle(serialplot.Get_Variable_Value());
            break;
        case 5:
            // 捡球机构目标角度
            Stepper_MoveTo(&motor, serialplot.Get_Variable_Value(), 4000);
            break;
        // 如需扩展到其它参数，可继续添加 case 5~N
    }




}


/**
 * @brief TIM5任务回调函数
 *
 */
void Task1ms_TIM5_Callback()
{
    // 只保留底盘定时控制

    chariot.TIM_Calculate_PeriodElapsedCallback();
    float fetcher_now_angle = chariot.Fetchers.Get_Now_Angle();
    float fetcher_target_angle = chariot.Fetchers.Get_Target_Angle();
    serialplot.Set_Data(2, &fetcher_now_angle, &fetcher_target_angle);
    serialplot.TIM_Write_PeriodElapsedCallback(); 
    TIM_UART_PeriodElapsedCallback();
    TIM_CAN_PeriodElapsedCallback();
	
	


   // 示例：设置摩擦轮目标角速度（单位 rad/s），可在主控或串口调参中调用
    // chariot.Booster.Set_Target_Omega(150.0f, 120.0f); // 左右摩擦轮分别设为 150/120rad/s
    // 示例：获取当前/目标角速度用于串口绘图
    /*float booster_target_left = chariot.Booster.Get_Target_Omega_Left();
    float booster_now_left = chariot.Booster.Get_Now_Omega_Left();
    float booster_target_right = chariot.Booster.Get_Target_Omega_Right();
    float booster_now_right = chariot.Booster.Get_Now_Omega_Right();
    serialplot.Set_Data(3, &booster_target_left, &booster_now_left);
    serialplot.Set_Data(4, &booster_target_right, &booster_now_right);*/
}

/**
 * @brief 初始化任务
 *
 */
void Task_Init()
{
    // 驱动层初始化
    BSP_Init(BSP_DC24_LU_ON | BSP_DC24_LD_ON | BSP_DC24_RU_ON | BSP_DC24_RD_ON);
    CAN_Init(&hcan1, Device_CAN1_Callback);
    CAN_Init(&hcan2, Device_CAN2_Callback);

    UART_Init(&huart2, Serialplot_UART2_Callback, SERIALPLOT_RX_VARIABLE_ASSIGNMENT_MAX_LENGTH);
    ops_uart6_init(); // 初始化ops串口6并注册数据解析回调
    TIM_Init(&htim5, Task1ms_TIM5_Callback);
		
		TIM_Init(&htim2, TaskABP_stepper); // ???????????

	
    chariot.Init();
    HAL_TIM_Base_Start_IT(&htim5);
    chariot.Chassis.Set_Chassis_Control_Type(Chassis_Control_Type_ABSOLUTE);
    serialplot.Init(&huart2, 6, (char **)Variable_Assignment_List);

    init_finished = 1;
	
	Stepper_Init(&motor, 
               DIR_GPIO_Port, DIR_Pin, 
               EN_GPIO_Port, EN_Pin, 
               &htim2, TIM_CHANNEL_4);
	HAL_Delay(100);
	Stepper_SetHome(&motor);
	
}

/**
 * @brief 前台循环任务
 *
 */
void Task_Loop()
{
    if (init_finished)
    {


    }
}

/**
 * @brief 战车初始化
 *
 */
void Class_Chariot::Init()
{
    Chassis.Init(2.0f, 2.0f, 4.0f);
    Booster.Init(); // 摩擦轮发射机构初始化
    Fetchers.Init(); // 捡球机构初始化
}

/**
 * @brief 战车定时计算回调函数
 *
 */
void Class_Chariot::TIM_Calculate_PeriodElapsedCallback()
{
    Chassis.TIM_Calculate_PeriodElapsedCallback();
    Booster.TIM_Calculate_PeriodElapsedCallback();
    Fetchers.TIM_Calculate_PeriodElapsedCallback();
   

}

/************************ COPYRIGHT(C) USTC-ROBOWALKER **************************/
