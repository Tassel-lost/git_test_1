#include "M3508_Motor.h"
#include "can.h"
#include "main.h"
#include "stm32f4xx.h"
#include "usart.h"
extern TIM_HandleTypeDef htim6;
extern CAN_TxHeaderTypeDef tx_header;
extern CAN_RxHeaderTypeDef rx_header;
uint8_t rx_data[8] = { 0 };
uint8_t tx_data[8] = { 0, 0, 0, 0xC0, 0, 0, 0, 0 };
PID spid(0, 0, 0, 0, 0, 1);
PID ppid(0, 0, 0, 0, 0, 1);
M3508_Motor motor(19.2f, spid, ppid, 0, 0);

extern "C" void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim) {
    if (htim == &htim6) {
        HAL_CAN_AddTxMessage(&hcan1, &tx_header, tx_data, CAN_FilterFIFO0);
    }
}
extern "C" void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef* hcan) {
    if (hcan == &hcan1) {
        HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &rx_header, rx_data);
        if (rx_header.StdId == 0x202) {
            motor.canRxMsgCallback(rx_data);
        }
    }
}
