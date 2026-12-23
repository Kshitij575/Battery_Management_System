/*
 * can_api.h
 *
 *  Created on: Dec 19, 2026
 *      Author: Shri
 */

#ifndef INC_CAN_API_H_
#define INC_CAN_API_H_

#include <stdint.h>

/*The message to send to the other node*/

typedef struct {
	uint32_t Id; 				//to identify our msg we will send to the other node
	uint8_t dlc;				//No of bytes to send (0 to 8)
	uint8_t data[8];			//The actual dataa
} CanMsg_t;

/*
 * the three functions needed for the CAN for our project
 * To initialize the CAN
 * To send Data
 * To receive Data
 */

/*
 *	0  =  OK
 *	1  =  Message ready
 * 	-1 =  Error
 */


int CAN_Init(void);				//to initialize our CAN
int CAN_Send(CanMsg_t *msg);	//to send message from one node to other node
int CAN_Read(CanMsg_t *msg);	//to receive message



#endif /* INC_CAN_API_H_ */
