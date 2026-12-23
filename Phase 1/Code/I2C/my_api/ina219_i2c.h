/*
 * ina219_i2c.h
 *
 *  Created on: Dec 19, 2026
 *      Author: desd
 */

#ifndef INC_INA219_I2C_H_
#define INC_INA219_I2C_H_

#include "stm32f4xx_hal.h"

#define INA219_ADDRESS  0x40

#define INA219_CONFIG   0x00
#define INA219_SHUNT_V  0x01
#define INA219_BUS_V    0x02
#define INA219_POWER    0x03
#define INA219_CURRENT  0x04
#define INA219_CALIB    0x05

void INA219_writeReg( uint8_t reg, uint16_t val);
uint16_t INA219_readReg(uint8_t reg);
void INA219_Init(void);
float INA219_shuntVoltage(void);
float INA219_GetCurrent(void);
float INA219_GetPower(void);


#endif /* INC_INA219_I2C_H_ */
