//
// Created by 流苏 on 2025/10/3.
//

#include "../Inc/M3508_Motor.h"
void M3508_Motor::canRxMsgCallback(const uint8_t rx_data[8]) {
    int ecd_angle_origin = rx_data[0] << 8 | rx_data[1];
    ecd_angle_ = static_cast<float>(ecd_angle_origin) * 360.f / 8191.f;
    delta_ecd_angle_ = ecd_angle_ - last_ecd_angle_;
    last_ecd_angle_ = ecd_angle_;
    if (delta_ecd_angle_ > 180.f) {
        delta_ecd_angle_ = 360.f - delta_ecd_angle_;
    } else if (delta_ecd_angle_ < -180.f) {
        delta_ecd_angle_ = 360.f + delta_ecd_angle_;
    }
    delta_angle_ = delta_ecd_angle_ / ratio_;
    angle_ += delta_angle_;
    if (angle_ < 0) {
        angle_ += 360.f;
    } else if (angle_ > 360.f) {
        angle_ -= 360.f;
    }
    int current_origin = (rx_data[4] << 8 | rx_data[5]) & 0x3FFF;
    if ((rx_data[4] & 0x80) != 0) {
        current_origin = current_origin * (-1);
    }
    current_ = static_cast<float>(current_origin) * 20.f / 16384.f;
    temp_ = rx_data[6];
    rotate_speed_ = rx_data[2] << 8 | rx_data[3];
}