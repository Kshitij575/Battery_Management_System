/*
 * can_api.c
 *
 *  Created on: Dec 19, 2026
 *      Author: Shri
 */

#include "can_api.h"		//our CAN_API header file
#include "main.h"			//it provides us the HAL Library Access
#include <string.h>			//For the memcpy

extern CAN_HandleTypeDef hcan2;

static volatile uint8_t rx_ready = 0;		/*Acts like FLAG
 	 	 	 	 	 	 	 	 	 	 	*0 = empty / no new message
 	 	 	 	 	 	 	 	 	 	 	*1 = a message is waiting in @ CAN_API_Read()
 	 	 	 	 	 	 	 	 	 	 	*/

static CanMsg_t			rx_box;				//Box that holds the recent CAN message


/*
 * To configure the receive filter (open the gate for the incoming message)
 * To start the CAN peripheral 	   (put it on the BUS)
 * TO enable the RX interrupt 	   (wake up call when a frame arrives)
 */
int CAN_Init(void)
{
	CAN_FilterTypeDef filter = {0};								//configure a CAN filter and initializes its elements with 0

	filter.FilterBank			= 14;							//To picks a filter bank (0-27)
	filter.FilterMode			= CAN_FILTERMODE_IDMASK;		//Filter Mode
	filter.FilterScale			= CAN_FILTERSCALE_32BIT;		//Filter Scale
	filter.FilterIdHigh			= 0x0000;						//the target Id to compare upper bits
	filter.FilterIdLow			= 0x0000;						//the target Id to compare lower bits
	filter.FilterMaskIdHigh		= 0x0000;						//mask bits for upper bits (0 = don't care)
	filter.FilterMaskIdLow		= 0x0000;						//mask bits for the lower bits
	filter.FilterFIFOAssignment = CAN_RX_FIFO0;					//to choose which to use FIFO
	filter.FilterActivation     = ENABLE;						//to turn on the filter
	filter.SlaveStartFilterBank = 14;							//the 28 banks (CAN1 = Master(0-13) , CAN2 = Slave(14-27))

	if(HAL_CAN_ConfigFilter(&hcan2, &filter) != HAL_OK)			//for our filter rules
	{
		return -1;
	}
	if(HAL_CAN_Start(&hcan2) != HAL_OK)							//to start the CAN
	{
		return -1;
	}
	if(HAL_CAN_ActivateNotification(&hcan2, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK) //Enables the interrupt
	{
		return -1;
	}

	return 0;													//success
}

/*
 *To send the data
 *@param *msg
 *you can configure your data how to send
 */
int CAN_Send(CanMsg_t *msg)
{
	if(msg == NULL || msg->dlc >8)								//to check the msg is valid or not
	{
		return -1;
	}

	CAN_TxHeaderTypeDef tx_header = {0};						//using HAL CAN to initialize the tx_header
	uint32_t tx_mailbox = 0;									//to configure which mailbox

	tx_header.StdId					= msg->Id & 0x7FF;			//to match standard CAN Id
	tx_header.IDE					= CAN_ID_STD;				//configure standard identifier or extended identifier
	tx_header.RTR					= CAN_RTR_DATA;				//configure data frame or RTR frame
	tx_header.DLC					= msg->dlc;					//how many bytes to transmit
	tx_header.TransmitGlobalTime	= DISABLE;					//turns off the time triggered timestamp insertion

	if(HAL_CAN_GetTxMailboxesFreeLevel(&hcan2) == 0)			//to check the mailbox is available or not
	{
		return -1;
	}
	if(HAL_CAN_AddTxMessage(&hcan2, &tx_header, msg->data, &tx_mailbox) != HAL_OK)		//loads the tx_header and msg->data into an open mailbox
	{																					//and request the transmission
		return -1;
	}

	return 0;
}


/*
 * To read the msg
 * @param *msg
 */
int CAN_Read(CanMsg_t *msg)
{
	if(msg == NULL || !rx_ready)								//to check the message and the flag
	{
		return 0;												//no message received
	}

	*msg = rx_box;												//copying the CanMsg_t from the private buffer into the callers rx variable
	rx_ready = 0;												//clears so that same frame won't be read twice

	return 1;													//got the message
}

/*
 * for callback
 */
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)	//interrupt when receive fifo0
{
	if(hcan != &hcan2)											//to check the CAN we are using
	{
		return;
	}

	CAN_RxHeaderTypeDef rx_header;								//it holds the metadata from the incoming frame
	uint8_t temp_data[8];										//temporary data to receive 8 payload bytes

	if(HAL_CAN_GetRxMessage(&hcan2, CAN_RX_FIFO0, &rx_header, temp_data) == HAL_OK)		//pops one frame out of the hardware FIFO 0 mailbox
	{
		rx_box.Id 	= rx_header.StdId;							//transfer StdId DLC and rx_header.DLC bytes
		rx_box.dlc 	= rx_header.DLC;							//of payload into our private staging struct
		memcpy(rx_box.data, temp_data, rx_header.DLC);			//to copy the data
		rx_ready = 1;											//that a fresh frame is waiting
	}

}




