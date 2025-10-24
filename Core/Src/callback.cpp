#include "M3508_Motor.h"
#include "can.h"
#include "main.h"
#include "stm32f4xx.h"
#include "usart.h"
extern TIM_HandleTypeDef htim6;
extern CAN_TxHeaderTypeDef tx_header;
extern CAN_RxHeaderTypeDef rx_header;
uint8_t stop = 1;
uint8_t rx_data[8] = { 0 };
uint8_t tx_data[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
uint8_t stop_tx_data[8] = { 0 };
float target_angle_test = 40.0f;
float target_speed_test = 0.0f;
PID spid(0.06f, 0, 0.6f, 0, 8, 0.1f);
PID ppid(70.0f, 2, 60, 8, 10000, 0.1f);
M3508_Motor motor(19.2f, spid, ppid, 0, 0);

extern "C" void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim) {
    if (htim == &htim6) {
        if (stop == 0) {
            motor.handle();
            HAL_CAN_AddTxMessage(&hcan1, &tx_header, tx_data, CAN_FilterFIFO0);
        } else if (stop == 1) {
            HAL_CAN_AddTxMessage(&hcan1, &tx_header, stop_tx_data, CAN_FilterFIFO0);
        }
    }
}
extern "C" void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef* hcan) {
    if (hcan == &hcan1) {
        HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &rx_header, rx_data);
        if (rx_header.StdId == 0x206) {
            motor.canRxMsgCallback(rx_data);
            //motor.SetSpeed(0.0f, motor.FeedforwardIntensityCalc(motor.curr_angle()));
            motor.SetPosition(target_angle_test, target_speed_test, motor.FeedforwardIntensityCalc(motor.curr_angle()));
        }
    }
}
extern "C" void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
    if (GPIO_Pin == button_Pin) {
        stop = (stop + 1) % 2;
        HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);
        motor.reset_i();
    }
}