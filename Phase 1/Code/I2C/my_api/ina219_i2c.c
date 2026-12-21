/*
 * ina219_i2c.c
 *
 *  Created on: Dec 19, 2026
 *      Author: desd
 */

#include "ina219_i2c.h"

extern I2C_HandleTypeDef hi2c1;

void INA219_writeReg(uint8_t reg, uint16_t val){
	uint8_t data[2];
	data[0]=val>>8;			//msb at data[0]
	data[1]=val & 0Xff;     //lsb at data[1]

	HAL_I2C_Mem_Write(&hi2c1, INA219_ADDRESS, reg, 1, data, 2, 100);
}
uint16_t INA219_readReg(uint8_t reg){
	uint8_t data[2]={0};
	uint16_t val;
	HAL_I2C_Mem_Read(&hi2c1, INA219_ADDRESS, reg, 1, data, 2, 100);
	val= data[0]<<8 | data[1];
	return val;
}
void INA219_Init(void){				//this is to initiate

	INA219_writeReg(INA219_CALIB, 4096);
	INA219_writeReg(INA219_CONFIG, 0x399F);

}

float INA219_busVoltage(void){

    uint16_t raw = INA219_readReg(INA219_BUS_V);
    uint16_t bus_volt= ((raw >> 3) * 4) * 0.001f;   //3 lsb bit for status/flag bits,
    										//each remaining bit represent 4mV then converting them into Volt(* 0.001f).
    return bus_volt;           // Volts
}

float INA219_shuntVoltage(void)
{
    uint16_t raw = (int16_t)INA219_readReg(INA219_SHUNT_V);
    uint16_t shunt_volt= raw * 0.01f;	// shunt registor has value in microvolts, converting it into milivolts.

    return shunt_volt;              // mV
}

float INA219_GetCurrent(void)
{
    uint16_t raw = (int16_t)INA219_readReg(INA219_CURRENT);
    uint16_t current= raw * 0.1f; // mA
    return current;
}

float INA219_GetPower(void)
{
    uint16_t raw = INA219_readReg(INA219_POWER);
    uint16_t power= raw * 2.0f;
    return power;                      // mW
}
