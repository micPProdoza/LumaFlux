#include "microphoneController.h"
#include <algorithm>
#include <limits>

bool MicrophoneController::begin() {
    i2s_config_t config = {};

    config.mode = static_cast<i2s_mode_t>(
        I2S_MODE_MASTER | I2S_MODE_RX
    );

    config.sample_rate = sampleRate;
    config.bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT;
    config.channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT;
    config.communication_format = I2S_COMM_FORMAT_STAND_I2S;

    config.dma_desc_num = 4;
    config.dma_frame_num = 320;

    i2s_pin_config_t pins = {};

    pins.mck_io_num = I2S_PIN_NO_CHANGE;
    pins.bck_io_num = 26;
    pins.ws_io_num = 27;
    pins.data_in_num = 32;
    pins.data_out_num = I2S_PIN_NO_CHANGE;

    if (i2s_driver_install(
        I2S_NUM_0, &config, 0, nullptr
    ) != ESP_OK) {
        return false;
    }

    if (i2s_set_pin(I2S_NUM_0, &pins) != ESP_OK) {
        i2s_driver_uninstall(I2S_NUM_0);
        return false;
    }

    return true;
}

bool MicrophoneController::update() {
    size_t bytesRead = 0;

    esp_err_t result = i2s_read(
        I2S_NUM_0,
        buffer,
        sizeof(buffer),
        &bytesRead,
        pdMS_TO_TICKS(25)
    );

    if (result != ESP_OK || bytesRead != sizeof(buffer)) {
        return false;
    }

    int32_t leftMin = std::numeric_limits<int32_t>::max();
    int32_t leftMax = std::numeric_limits<int32_t>::min();

    int32_t rightMin = leftMin;
    int32_t rightMax = leftMax;

    for (int i = 0; i < bufferSize; i += 2) {
        int32_t left = buffer[i] >> 8;
        int32_t right = buffer[i + 1] >> 8;

        leftMin = std::min(leftMin, left);
        leftMax = std::max(leftMax, left);

        rightMin = std::min(rightMin, right);
        rightMax = std::max(rightMax, right);
    }

    leftAmplitude = leftMax - leftMin;
    rightAmplitude = rightMax - rightMin;

    return true;
}

uint32_t MicrophoneController::getLeftAmplitude() const {
    return leftAmplitude;
}

uint32_t MicrophoneController::getRightAmplitude() const {
    return rightAmplitude;
}

uint32_t MicrophoneController::getAmplitude() const {
    return std::max(leftAmplitude, rightAmplitude);
}