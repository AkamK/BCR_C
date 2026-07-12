/*
 * motor.c
 *
 *  Created on: Jul 12, 2026
 *      Author: Akam Khinda
 */


#include "motor.h"

#include "motor.h"

//TO USE FIRST CREATE STRUCTURE, INITIALZIE MOTOR, AND THEN DRIVE. MOTOR_STOP STOPS IT
//MotorDriver wheel = {
//    .htim       = &htim3,
//    .channel    = TIM_CHANNEL_4,
//    .arr        = 8399,
//    .ph_port    = GPIOC,
//    .ph_pin     = GPIO_PIN_8,
//    .sleep_port = GPIOC,
//    .sleep_pin  = GPIO_PIN_7,
//};
//
//Motor_Init(&wheel);
//Motor_Drive(&wheel, 1, 50);  /* forward, 50% */

void Motor_Init(MotorDriver *m)
{
    HAL_GPIO_WritePin(m->sleep_port, m->sleep_pin, GPIO_PIN_SET);
    HAL_Delay(2);
    HAL_TIM_PWM_Start(m->htim, m->channel);
}


//forward=1 goes forward, =0 goes back
//pct = percetnage of drive (50 for 50%)
void Motor_Drive(MotorDriver *m, uint8_t forward, uint32_t pct)
{
    HAL_GPIO_WritePin(m->ph_port, m->ph_pin,
                      forward ? GPIO_PIN_SET : GPIO_PIN_RESET);
    __HAL_TIM_SET_COMPARE(m->htim, m->channel,
                          (pct * (PWM_ARR + 1)) / 100);
}

//STOPS THE PWM SIGNAL
void Motor_Stop(MotorDriver *m)
{
    __HAL_TIM_SET_COMPARE(m->htim, m->channel, 0);
}
