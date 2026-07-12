/*
 * motor.h
 *
 *  Created on: Jul 12, 2026
 *      Author: Akam Khinda
 */

#ifndef INC_MOTOR_H_
#define INC_MOTOR_H_

#include "stm32f4xx_hal.h"

#define PWM_ARR 8399

	typedef struct {
		TIM_HandleTypeDef *htim;
		uint32_t           channel;
		GPIO_TypeDef      *ph_port;
		uint16_t           ph_pin;
		GPIO_TypeDef      *sleep_port;
		uint16_t           sleep_pin;
	} MotorDriver;

	void Motor_Init (MotorDriver *m);
	void Motor_Drive(MotorDriver *m, uint8_t forward, uint32_t pct);
	void Motor_Stop (MotorDriver *m);

#endif /* INC_MOTOR_H_ */
