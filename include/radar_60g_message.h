#ifndef RADAR_60G_MESSAGE_H
#define RADAR_60G_MESSAGE_H

#include <cstdint>
#include <cstring>
#include "esp_log.h"
#include <iomanip>
#include <string>
#include <string_view>

#define MESSAGE_HEAD1                                0x53
#define MESSAGE_HEAD2                                0x59
#define MESSAGE_TAIL1                                0x54
#define MESSAGE_TAIL2                                0x43

#define SYSTEM_FUNCTION                              0x01
#define SYSTEM_FUNCTION_HEARTBEAT                    0x01
#define SYSTEM_FUNCTION_RESET                        0x02  

#define PRODUCT_INFO                                 0x02
#define PRODUCT_INFO_MODEL                           0xA1
#define PRODUCT_INFO_ID                              0xA2
#define PRODUCT_INFO_HARDWARE                        0xA3
#define PRODUCT_INFO_FIRMWARE                        0xA4

#define OTA_CONTROL                                  0x03
#define OTA_START_UPGRADE                            0x01
#define OTA_UPGRADE_PACKET                           0x02
#define OTA_STOP_UPGRADE                             0x03

#define OTA_STOP_STATUS_COMPLETED                    0x01
#define OTA_STOP_STATUS_NOT_COMPLETED                0x02

#define OTA_PACKET_STATUS_FAILED                     0x00
#define OTA_PACKET_STATUS_RECEIVED                   0x01

#define WORK_CONDITION                               0x05
#define WORK_CONDITION_INITIALIZATION                0x01
#define WORK_CONDITION_FAULT                         0x02
#define WORK_CONDITION_GET_INITIALIZATION            0x81

#define RADAR_INFO                                   0x06
#define RADAR_INFO_SET_ANGLE                         0x01 
#define RADAR_INFO_SET_HEIGHT                        0x02
#define RADAR_INFO_AUTO_HEIGHT                       0x0C
#define RADAR_INFO_GET_ANGLE                         0x81
#define RADAR_INFO_GET_HEIGHT                        0x82

#define RADAR_RANGE                                  0x07
#define RADAR_RANGE_IN_RANGE                         0x07
#define RADAR_RANGE_GET_IN_RANGE                     0x87

#define PRESENCE_MONITOR                             0x80
#define PRESENCE_MONITOR_SET_SWITCH                  0x00
#define PRESENCE_MONITOR_PRESENCE_STATE              0x01
#define PRESENCE_MONITOR_PRESENCE_INFO               0x02
#define PRESENCE_MONITOR_BODY_MOVEMENT               0x03
#define PRESENCE_MONITOR_HUMAN_DIST                  0x04
#define PRESENCE_MONITOR_HUMAN_COORDINATES           0x05
#define PRESENCE_MONITOR_MOVEMENT_SPEED              0x06
#define PRESENCE_MONITOR_GET_SWITCH                  0x80
#define PRESENCE_MONITOR_GET_PRESENCE_STATE          0x81

#define BREATH_MONITOR                               0x81
#define BREATH_MONITOR_SET_SWITCH                    0x00
#define BREATH_MONITOR_BREATH_STATE                  0x01
#define BREATH_MONITOR_BREATH_RATE                   0x02
#define BREATH_MONITOR_WAVEFORM                      0x05
#define BREATH_MONITOR_SET_LOW_THRESHOLD             0x0B
#define BREATH_MONITOR_SET_WAVEFORM_SWITCH           0x0C
#define BREATH_MONITOR_GET_SWITCH                    0x80
#define BREATH_MONITOR_GET_BREATH_STATE              0x81
#define BREATH_MONITOR_GET_BREATH_RATE               0x82
#define BREATH_MONITOR_GET_WAVEFORM                  0x85
#define BREATH_MONITOR_GET_LOW_THRESHOLD             0x8B
#define BREATH_MONITOR_GET_WAVEFORM_SWITCH           0x8C

#define FALL_MONITOR                                 0x83
#define FALL_MONITOR_SET_SWITCH                      0x00
#define FALL_MONITOR_FALL_STATE                      0x01    
#define FALL_MONITOR_FALL_CONFIDENCE                 0x02
#define FALL_MONITOR_FALL_LOCATION                   0x03
#define FALL_MONITOR_PRESENCE                        0x05
#define FALL_MONITOR_SET_PRESENCE_DURATION           0x0A
#define FALL_MONITOR_SET_RESIDENCE_SWITCH            0x0B
#define FALL_MONITOR_SET_FALL_TIME                   0x0C
#define FALL_MONITOR_SET_FALL_SENSITIVITY            0x0D
#define FALL_MONITOR_SET_HEIGHT_BREAKING             0x11
#define FALL_MONITOR_SET_HEIGHT_PROPORTION_SWITCH    0x15
#define FALL_MONITOR_GET_SWITCH                      0x80
#define FALL_MONITOR_GET_FALL_STATE                  0x81
#define FALL_MONITOR_GET_FALL_CONFIDENCE             0x82
#define FALL_MONITOR_GET_FALL_LOCATION               0x83
#define FALL_MONITOR_GET_PRESENCE                    0x85
#define FALL_MONITOR_GET_PRESENCE_DURATION           0x8A
#define FALL_MONITOR_GET_RESIDENCE_SWITCH            0x8B
#define FALL_MONITOR_GET_FALL_TIME                   0x8C
#define FALL_MONITOR_GET_FALL_SENSITIVITY            0x8D
#define FALL_MONITOR_GET_AUTO_HEIGHT                 0x90
#define FALL_MONITOR_GET_HEIGHT_BREAKING             0x91
#define FALL_MONITOR_GET_HEIGHT_PROPORTION_SWITCH    0x95

#define SLEEP_MONITOR                                0x84
#define SLEEP_MONITOR_SET_SWITCH                     0x00
#define SLEEP_MONITOR_BED_STATUS                     0x01
#define SLEEP_MONITOR_SLEEP_STATE                    0x02
#define SLEEP_MONITOR_AWAKE_DURATION                 0x03
#define SLEEP_MONITOR_LIGHT_SLEEP_DURATION           0x04
#define SLEEP_MONITOR_DEEP_SLEEP_DURATION            0x05
#define SLEEP_MONITOR_SLEEP_SCORE                    0x06
#define SLEEP_MONITOR_SLEEP_SUMMARY                  0x0C
#define SLEEP_MONITOR_SLEEP_STATISTICS               0x0D
#define SLEEP_MONITOR_SLEEP_ANOMALY                  0x0E
#define SLEEP_MONITOR_SLEEP_QUALITY                  0x10
#define SLEEP_MONITOR_STRUGGLE_STATE                 0x11
#define SLEEP_MONITOR_NO_PERSON_TIMER                0x12
#define SLEEP_MONITOR_SET_STRUGGLE_SWITCH            0x13
#define SLEEP_MONITOR_SET_NO_PERSON_SWITCH           0x14
#define SLEEP_MONITOR_SET_NO_PERSON_TIMEOUT          0x15
#define SLEEP_MONITOR_SET_SLEEP_END_TIMEOUT          0x16
#define SLEEP_MONITOR_SET_STRUGGLE_SENSITIVITY       0x1A
#define SLEEP_MONITOR_GET_SWITCH                     0x80
#define SLEEP_MONITOR_GET_BED_STATUS                 0x81
#define SLEEP_MONITOR_GET_SLEEP_STATE                0x82
#define SLEEP_MONITOR_GET_AWAKE_DURATION             0x83
#define SLEEP_MONITOR_GET_LIGHT_SLEEP_DURATION       0x84
#define SLEEP_MONITOR_GET_DEEP_SLEEP_DURATION        0x85
#define SLEEP_MONITOR_GET_SLEEP_SCORE                0x86
#define SLEEP_MONITOR_GET_SLEEP_SUMMARY              0x8D
#define SLEEP_MONITOR_GET_SLEEP_ANOMALY              0x8E
#define SLEEP_MONITOR_GET_SLEEP_STATISTICS           0x8F
#define SLEEP_MONITOR_GET_SLEEP_QUALITY              0x90
#define SLEEP_MONITOR_GET_STRUGGLE_STATE             0x91
#define SLEEP_MONITOR_GET_NO_PERSON_TIMER            0x92
#define SLEEP_MONITOR_GET_STRUGGLE_SWITCH            0x93
#define SLEEP_MONITOR_GET_NO_PERSON_SWITCH           0x94
#define SLEEP_MONITOR_GET_NO_PERSON_TIMEOUT          0x95
#define SLEEP_MONITOR_GET_SLEEP_END_TIMEOUT          0x96
#define SLEEP_MONITOR_GET_STRUGGLE_SENSITIVITY       0x9A

#define HEART_MONITOR                                0x85
#define HEART_MONITOR_SET_SWITCH                     0x00
#define HEART_MONITOR_HEART_RATE                     0x02
#define HEART_MONITOR_HEART_RATE_WAVEFORM            0x05
#define HEART_MONITOR_SET_HEART_RATE_WAVEFORM_SWITCH 0x0A
#define HEART_MONITOR_GET_SWITCH                     0x80
#define HEART_MONITOR_GET_HEART_RATE                 0x82
#define HEART_MONITOR_GET_HEART_RATE_WAVEFORM        0x85
#define HEART_MONITOR_GET_HEART_RATE_WAVEFORM_SWITCH 0x8A

enum class SleepState : uint8_t {
    DeepSleep = 0,
    LightSleep = 1,
    Awake = 2,
    None = 3,
};

enum class BreathState : uint8_t {
    Normal = 1,
    High = 2,
    Low = 3,
    None = 4,
};

enum class SleepAnomaly : uint8_t {
    SleepDurationLessThan4Hours = 0,
    SleepDurationGreaterThan12Hours = 1,
    LongTermAbnormalNoPersonDetected = 2,
    None = 3,
};

enum class PresenceState : uint8_t {
    Away = 0,
    Static = 1,
    Movement = 2,
};

enum class StruggleState : uint8_t {
    None = 0,
    Normal = 1,
    Struggle = 2,
};

enum class StruggleSensitivity : uint8_t {
    Low = 0,
    Normal = 1,
    High = 2,
};

enum class BedStatus : uint8_t {
    OutOfBed = 0,
    InBed = 1,
    None = 2,
};


class Radar60GMessage {
public:
    Radar60GMessage();
    Radar60GMessage(const Radar60GMessage &other);
    Radar60GMessage(Radar60GMessage &&other) noexcept;
    Radar60GMessage(uint8_t* data, int length);
    Radar60GMessage(uint8_t control, uint8_t command, size_t length);
    Radar60GMessage(uint8_t control, uint8_t command, uint8_t* data, size_t length);
    Radar60GMessage(const uint8_t* header, const uint8_t* data, size_t length, const uint8_t* checksum, const uint8_t* trailer);
    ~Radar60GMessage();

    Radar60GMessage& operator=(const Radar60GMessage &other);
    Radar60GMessage& operator=(Radar60GMessage &&other) noexcept;

    bool isValidFrame() const;
    void calculateChecksum();

    uint8_t getControl() const {
        return control;
    }
    uint8_t getCommand() const {
        return command;
    }
    uint8_t* getData() const {
        return data;
    }
    int getLength() const {
        return length + 9;
    }
    size_t getDataLength() const {
        return length;
    }
    uint8_t getChecksum() const {
        return checksum;
    }
    uint8_t* createMessageData() const;
    std::string toString() const;
    bool deleteData;
protected:
    static int16_t decodeSigned(uint16_t signedValue) {
        const bool isNegative = (signedValue & 0x8000U) != 0;
        const int16_t magnitude = static_cast<int16_t>(signedValue & 0x7FFFU);
        return isNegative ? -magnitude : magnitude;
    }

private:
    uint8_t control;
    uint8_t command;
    uint8_t* data;
    size_t length;
    uint8_t checksum;
    bool validBoundry;

    bool isValidChecksum() const;

};

class InfoRadar60GMessage : public Radar60GMessage {
public:
    static constexpr std::string_view TYPE_MODEL    = "model";
    static constexpr std::string_view TYPE_ID       = "id";
    static constexpr std::string_view TYPE_HARDWARE = "hardware";
    static constexpr std::string_view TYPE_FIRMWARE = "firmware";
    static constexpr std::string_view TYPE_UNKNOWN  = "unknown";

    InfoRadar60GMessage(const uint8_t command) : Radar60GMessage(PRODUCT_INFO, command, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }
    InfoRadar60GMessage(uint8_t* data, const int length) : Radar60GMessage(data, length) {}
    InfoRadar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) : Radar60GMessage(control, command, data, length) {}
    InfoRadar60GMessage(const uint8_t* header, const uint8_t* data, const size_t length, const uint8_t* checksum, const uint8_t* trailer) : Radar60GMessage(header, data, length, checksum, trailer) {}

    std::string getValue() {
        return std::string(reinterpret_cast<char*>(getData()), getDataLength());
    }

    std::string_view getType() const {
        switch (getCommand()) {
            case PRODUCT_INFO_MODEL:    return TYPE_MODEL;
            case PRODUCT_INFO_ID:       return TYPE_ID;
            case PRODUCT_INFO_HARDWARE: return TYPE_HARDWARE;
            case PRODUCT_INFO_FIRMWARE: return TYPE_FIRMWARE;
        }
        return TYPE_UNKNOWN;
    }
};

class PresenceRadar60GMessage : public Radar60GMessage {
public:
    PresenceRadar60GMessage() : Radar60GMessage(PRESENCE_MONITOR, PRESENCE_MONITOR_GET_PRESENCE_STATE, 1) {
        getData()[0] = 0x0F;
        calculateChecksum();
    }
    bool hasPresence() const {
        return getData()[0] & 0x01;
    }
};

class PresenceInfoRadar60GMessage : public Radar60GMessage {
public:
    PresenceState getPresenceState() const {
        return static_cast<PresenceState>(getData()[0]);
    }

    bool hasPresence() const {
        return getData()[0] & 0x03;
    }

    bool hasMovement() const {
        return getData()[0] & 0x02;
    }
};

class MovementRadar60GMessage : public Radar60GMessage {
public:
    int getMovement() const {
        return getData()[0];
    }
};

class ScoreRadar60GMessage : public Radar60GMessage {
public:
    int getScore() const {
        return getData()[0];
    }
};

class BoolRadar60GMessage : public Radar60GMessage {
public:
    BoolRadar60GMessage(uint8_t control, uint8_t command) : Radar60GMessage(control, command, 1) {
        getData()[0] = 0x0F;
        calculateChecksum();
    }

    BoolRadar60GMessage(uint8_t control, uint8_t command, bool value) : Radar60GMessage(control, command, 1) {
        getData()[0] = value ? 0x01 : 0x00;
        calculateChecksum();
    }

    bool getValue() const {
        return getData()[0];
    }
};

#if CONFIG_RADAR_SENSOR_PROFILE_FALL

class FallRadar60GMessage  : public BoolRadar60GMessage {
public:
    bool hasFall() const {
        return getValue();
    }
};

#endif

class OtaStartRadar60GMessage : public Radar60GMessage {
public:
    static constexpr size_t VERSION_FIELD_SIZE = 15;

    OtaStartRadar60GMessage(const uint32_t firmwarePackageSize, const std::string& firmwareVersion)
        : Radar60GMessage(OTA_CONTROL, OTA_START_UPGRADE, 4 + VERSION_FIELD_SIZE) {
        getData()[0] = (firmwarePackageSize >> 24) & 0xFF;
        getData()[1] = (firmwarePackageSize >> 16) & 0xFF;
        getData()[2] = (firmwarePackageSize >> 8) & 0xFF;
        getData()[3] = firmwarePackageSize & 0xFF;

        memset(getData() + 4, 0x00, VERSION_FIELD_SIZE);
        size_t copyLen = firmwareVersion.size();
        if (copyLen > VERSION_FIELD_SIZE) {
            copyLen = VERSION_FIELD_SIZE;
        }
        memcpy(getData() + 4, firmwareVersion.data(), copyLen);
        calculateChecksum();
    }

    OtaStartRadar60GMessage(uint8_t* data, const int length) : Radar60GMessage(data, length) {}
    OtaStartRadar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) : Radar60GMessage(control, command, data, length) {}
    OtaStartRadar60GMessage(const uint8_t* header, const uint8_t* data, const size_t length, const uint8_t* checksum, const uint8_t* trailer) : Radar60GMessage(header, data, length, checksum, trailer) {}

    uint32_t getTransmissionPacketSize() const {
        if (getDataLength() < 4) {
            return 0;
        }
        return (static_cast<uint32_t>(getData()[0]) << 24) |
               (static_cast<uint32_t>(getData()[1]) << 16) |
               (static_cast<uint32_t>(getData()[2]) << 8) |
                static_cast<uint32_t>(getData()[3]);
    }
};

class OtaPacketRadar60GMessage : public Radar60GMessage {
public:
    OtaPacketRadar60GMessage(const uint32_t packetOffset, const uint8_t* packetData, const size_t packetLength)
        : Radar60GMessage(OTA_CONTROL, OTA_UPGRADE_PACKET, 4 + packetLength) {
        getData()[0] = (packetOffset >> 24) & 0xFF;
        getData()[1] = (packetOffset >> 16) & 0xFF;
        getData()[2] = (packetOffset >> 8) & 0xFF;
        getData()[3] = packetOffset & 0xFF;
        if (packetLength > 0 && packetData != nullptr) {
            memcpy(getData() + 4, packetData, packetLength);
        }
        calculateChecksum();
    }

    OtaPacketRadar60GMessage(uint8_t* data, const int length) : Radar60GMessage(data, length) {}
    OtaPacketRadar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) : Radar60GMessage(control, command, data, length) {}
    OtaPacketRadar60GMessage(const uint8_t* header, const uint8_t* data, const size_t length, const uint8_t* checksum, const uint8_t* trailer) : Radar60GMessage(header, data, length, checksum, trailer) {}

    uint32_t getOffset() const {
        if (getDataLength() < 4) {
            return 0;
        }
        return (static_cast<uint32_t>(getData()[0]) << 24) |
               (static_cast<uint32_t>(getData()[1]) << 16) |
               (static_cast<uint32_t>(getData()[2]) << 8) |
                static_cast<uint32_t>(getData()[3]);
    }

    bool isPacketReceived() const {
        return getDataLength() > 0 && getData()[0] == OTA_PACKET_STATUS_RECEIVED;
    }
};

class OtaStopRadar60GMessage : public Radar60GMessage {
public:
    OtaStopRadar60GMessage(uint8_t stopStatus = OTA_STOP_STATUS_COMPLETED)
        : Radar60GMessage(OTA_CONTROL, OTA_STOP_UPGRADE, 1) {
        getData()[0] = stopStatus;
        calculateChecksum();
    }

    OtaStopRadar60GMessage(uint8_t* data, const int length) : Radar60GMessage(data, length) {}
    OtaStopRadar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) : Radar60GMessage(control, command, data, length) {}
    OtaStopRadar60GMessage(const uint8_t* header, const uint8_t* data, const size_t length, const uint8_t* checksum, const uint8_t* trailer) : Radar60GMessage(header, data, length, checksum, trailer) {}

    bool isStopAck() const {
        return getDataLength() > 0 && getData()[0] == OTA_STOP_STATUS_COMPLETED;
    }
};

#if CONFIG_RADAR_SENSOR_PROFILE_FALL

class FallSensitivityRadar60GMessage : public Radar60GMessage {
public:
    FallSensitivityRadar60GMessage() : Radar60GMessage(FALL_MONITOR, FALL_MONITOR_GET_FALL_SENSITIVITY, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }
    FallSensitivityRadar60GMessage(uint8_t sensitivity) : Radar60GMessage(FALL_MONITOR, FALL_MONITOR_SET_FALL_SENSITIVITY, 1) {
        getData()[0] = sensitivity;
        calculateChecksum();
    }
    FallSensitivityRadar60GMessage(uint8_t* data, const int length) : Radar60GMessage(data, length) {}
    FallSensitivityRadar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) : Radar60GMessage(control, command, data, length) {}
    FallSensitivityRadar60GMessage(const uint8_t* header, const uint8_t* data, const size_t length, const uint8_t* checksum, const uint8_t* trailer) : Radar60GMessage(header, data, length, checksum, trailer) {}
    int getFallSensitivity() const {
        int sensitivity = 0;
        for(int i=0; i < getDataLength(); i++)
        {
            sensitivity = sensitivity << 8 | getData()[i];    
        }
        return sensitivity;
    }
};

#endif

class TimeRadar60GMessage : public Radar60GMessage {
public:
    TimeRadar60GMessage(const uint8_t control, const uint8_t command) : Radar60GMessage(control, command, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }
    TimeRadar60GMessage(const uint8_t control, const uint8_t command, int duration) : Radar60GMessage(control, command, 4) {
        getData()[0] = (duration >> 24) & 0xFF;
        getData()[1] = (duration >> 16) & 0xFF;
        getData()[2] = (duration >> 8) & 0xFF;
        getData()[3] = duration & 0xFF;
        calculateChecksum();
    }
    TimeRadar60GMessage(uint8_t* data, const int length) : Radar60GMessage(data, length) {}
    TimeRadar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) : Radar60GMessage(control, command, data, length) {}
    TimeRadar60GMessage(const uint8_t* header, const uint8_t* data, const size_t length, const uint8_t* checksum, const uint8_t* trailer) : Radar60GMessage(header, data, length, checksum, trailer) {}
    int getDuration() const {
        int duration = 0;
        for(int i=0; i < getDataLength(); i++)
        {
            duration = duration << 8 | getData()[i];
        }
        return duration;
    }
};

#if CONFIG_RADAR_SENSOR_PROFILE_FALL

class FallTimeRadar60GMessage : public TimeRadar60GMessage {
public:
    FallTimeRadar60GMessage() : TimeRadar60GMessage(FALL_MONITOR, FALL_MONITOR_GET_FALL_TIME) {}
    FallTimeRadar60GMessage(int duration) : TimeRadar60GMessage(FALL_MONITOR, FALL_MONITOR_SET_FALL_TIME, duration) {}
    FallTimeRadar60GMessage(uint8_t* data, const int length) : TimeRadar60GMessage(data, length) {}
    FallTimeRadar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) : TimeRadar60GMessage(control, command, data, length) {}
    FallTimeRadar60GMessage(const uint8_t* header, const uint8_t* data, const size_t length, const uint8_t* checksum, const uint8_t* trailer) : TimeRadar60GMessage(header, data, length, checksum, trailer) {}

    int getFallDuration() const {
        return getDuration();
    }
};

#endif

#if CONFIG_RADAR_SENSOR_PROFILE_SLEEP

class AwakeDurationRadar60GMessage : public TimeRadar60GMessage {
public:
    AwakeDurationRadar60GMessage() : TimeRadar60GMessage(SLEEP_MONITOR, SLEEP_MONITOR_GET_AWAKE_DURATION) {}

    int getAwakeDuration() const {
        return getDuration();
    }
};

class LightSleepDurationRadar60GMessage : public TimeRadar60GMessage {
public:
    LightSleepDurationRadar60GMessage() : TimeRadar60GMessage(SLEEP_MONITOR, SLEEP_MONITOR_GET_LIGHT_SLEEP_DURATION) {}

    int getLightSleepDuration() const {
        return getDuration();
    }
};

class DeepSleepDurationRadar60GMessage : public TimeRadar60GMessage {
public:
    DeepSleepDurationRadar60GMessage() : TimeRadar60GMessage(SLEEP_MONITOR, SLEEP_MONITOR_GET_DEEP_SLEEP_DURATION) {}

    int getDeepSleepDuration() const {
        return getDuration();
    }
};

class BedStatusRadar60GMessage : public Radar60GMessage {
public:
    BedStatusRadar60GMessage() : Radar60GMessage(SLEEP_MONITOR, SLEEP_MONITOR_GET_BED_STATUS, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }

    BedStatus getBedStatus() const {
        return static_cast<BedStatus>(getData()[0]);
    }

    std::string_view getBedStatusString() const {
        switch (getBedStatus()) {
            case BedStatus::InBed: return "in_bed";
            case BedStatus::OutOfBed: return "out_of_bed";
            case BedStatus::None: return "none";
            default: return "unknown";
        }
    }
};

class StruggleStateRadar60GMessage : public Radar60GMessage {
public:
    StruggleStateRadar60GMessage() : Radar60GMessage(SLEEP_MONITOR, SLEEP_MONITOR_GET_STRUGGLE_STATE, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }

    StruggleState getStruggleState() const {
        return static_cast<StruggleState>(getData()[0]);
    }

    std::string_view getStruggleStateString() const {
        switch (getStruggleState()) {
            case StruggleState::None: return "none";
            case StruggleState::Normal: return "normal";
            case StruggleState::Struggle: return "struggle";
            default: return "unknown";
        }
    }
};

class StruggleSensitivityRadar60GMessage : public Radar60GMessage {
public:
    StruggleSensitivityRadar60GMessage() : Radar60GMessage(SLEEP_MONITOR, SLEEP_MONITOR_GET_STRUGGLE_SENSITIVITY, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }
    StruggleSensitivityRadar60GMessage(StruggleSensitivity sensitivity) : Radar60GMessage(SLEEP_MONITOR, SLEEP_MONITOR_SET_STRUGGLE_SENSITIVITY, 1) {
        getData()[0] = static_cast<uint8_t>(sensitivity);
        calculateChecksum();
    }
    StruggleSensitivity getStruggleSensitivity() const {
        return static_cast<StruggleSensitivity>(getData()[0]);
    }
    std::string_view getStruggleSensitivityString() const {
        switch (getStruggleSensitivity()) {
            case StruggleSensitivity::Low: return "low";
            case StruggleSensitivity::Normal: return "normal";
            case StruggleSensitivity::High: return "high";
            default: return "unknown";
        }
    }
};

#endif

class CoordinatesRadar60GMessage : public Radar60GMessage {
public:
    CoordinatesRadar60GMessage(uint8_t* data, const int length) : Radar60GMessage(data, length) {}
    CoordinatesRadar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) : Radar60GMessage(control, command, data, length) {}
    CoordinatesRadar60GMessage(const uint8_t* header, const uint8_t* data, const size_t length, const uint8_t* checksum, const uint8_t* trailer) : Radar60GMessage(header, data, length, checksum, trailer) {}

    int16_t getX() const {
        if (getDataLength() != 6) {
            return 0;
        }

        return decodeSigned((getData()[0] << 8) | getData()[1]);
    }

    int16_t getY() const {
        if (getDataLength() != 6) {
            return 0;
        }
        return decodeSigned((getData()[2] << 8) | getData()[3]);
    }

    int16_t getZ() const {
        if (getDataLength() != 6) {
            return 0;
        }
        return decodeSigned((getData()[4] << 8) | getData()[5]);
    }
};

class RateRadar60GMessage : public Radar60GMessage {
public:
    RateRadar60GMessage(uint8_t* data, const int length) : Radar60GMessage(data, length) {}
    RateRadar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) : Radar60GMessage(control, command, data, length) {}
    RateRadar60GMessage(const uint8_t* header, const uint8_t* data, const size_t length, const uint8_t* checksum, const uint8_t* trailer) : Radar60GMessage(header, data, length, checksum, trailer) {}

    int getRate() const {
        int rate = 0;
        for(int i=0; i < getDataLength(); i++)
        {
            rate = rate << 8 | getData()[i];    
        }
        return rate;
    }
};

class DistanceRadar60GMessage : public Radar60GMessage {
public:
    DistanceRadar60GMessage() : DistanceRadar60GMessage(RADAR_INFO, RADAR_INFO_GET_HEIGHT) {}
    DistanceRadar60GMessage(const uint8_t control, const uint8_t command) : Radar60GMessage(control, command, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }
    DistanceRadar60GMessage(int distance) : DistanceRadar60GMessage(distance, RADAR_INFO, RADAR_INFO_SET_HEIGHT) {}
    DistanceRadar60GMessage(const int distance, const uint8_t control, const uint8_t command) : Radar60GMessage(control, command, 2) {
        getData()[0] = (distance >> 8) & 0xFF;
        getData()[1] = distance & 0xFF;
        calculateChecksum();
    }
    DistanceRadar60GMessage(uint8_t* data, const int length) : Radar60GMessage(data, length) {}
    DistanceRadar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) : Radar60GMessage(control, command, data, length) {}
    DistanceRadar60GMessage(const uint8_t* header, const uint8_t* data, const size_t length, const uint8_t* checksum, const uint8_t* trailer) : Radar60GMessage(header, data, length, checksum, trailer) {}

    int getDistance() const {
        int distance = 0;
        for(int i=0; i < getDataLength(); i++)
        {
            distance = distance << 8 | getData()[i];    
        }
        return distance;
    }
};

class QueryRadar60GMessage : public Radar60GMessage {
public:
    QueryRadar60GMessage(const uint8_t control, const uint8_t command) : Radar60GMessage(control, command, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }
};

#if CONFIG_RADAR_SENSOR_PROFILE_FALL

class HeightRadar60GMessage : public Radar60GMessage {
public:
    HeightRadar60GMessage() : HeightRadar60GMessage(RADAR_INFO, RADAR_INFO_GET_HEIGHT) {}
    HeightRadar60GMessage(const uint8_t control, const uint8_t command) : Radar60GMessage(control, command, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }
    HeightRadar60GMessage(int height) : HeightRadar60GMessage(height, RADAR_INFO, RADAR_INFO_SET_HEIGHT) {}
    HeightRadar60GMessage(const int height, const uint8_t control, const uint8_t command) : Radar60GMessage(control, command, 2) {
        getData()[0] = (height >> 8) & 0xFF;
        getData()[1] = height & 0xFF;
        calculateChecksum();
    }
    HeightRadar60GMessage(uint8_t* data, const int length) : Radar60GMessage(data, length) {}
    HeightRadar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) : Radar60GMessage(control, command, data, length) {}
    HeightRadar60GMessage(const uint8_t* header, const uint8_t* data, const size_t length, const uint8_t* checksum, const uint8_t* trailer) : Radar60GMessage(header, data, length, checksum, trailer) {}
    int getHeight() const {
        int height = 0;
        for(int i=0; i < getDataLength(); i++)
        {
            height = height << 8 | getData()[i];    
        }
        return height;
    }
};

class AutoHeightRadar60GMessage : public HeightRadar60GMessage {
public:
    AutoHeightRadar60GMessage() : HeightRadar60GMessage(FALL_MONITOR, FALL_MONITOR_GET_AUTO_HEIGHT) {}
    AutoHeightRadar60GMessage(uint8_t* data, const int length) : HeightRadar60GMessage(data, length) {}
    AutoHeightRadar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) : HeightRadar60GMessage(control, command, data, length) {}
    AutoHeightRadar60GMessage(const uint8_t* header, const uint8_t* data, size_t length, const uint8_t* checksum, const uint8_t* trailer) : HeightRadar60GMessage(header, data, length, checksum, trailer) {}
};

class HeightBreakingRadar60GMessage : public HeightRadar60GMessage {
public:
    HeightBreakingRadar60GMessage() : HeightRadar60GMessage(FALL_MONITOR, FALL_MONITOR_GET_HEIGHT_BREAKING) {}
    HeightBreakingRadar60GMessage(const int height) : HeightRadar60GMessage(height, FALL_MONITOR, FALL_MONITOR_SET_HEIGHT_BREAKING) {}
    HeightBreakingRadar60GMessage(uint8_t* data, const int length) : HeightRadar60GMessage(data, length) {}
    HeightBreakingRadar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) : HeightRadar60GMessage(control, command, data, length) {}
    HeightBreakingRadar60GMessage(const uint8_t* header, const uint8_t* data, const size_t length, const uint8_t* checksum, const uint8_t* trailer) : HeightRadar60GMessage(header, data, length, checksum, trailer) {}
};

#endif

class SwitchRadar60GMessage : public Radar60GMessage {
public:
    SwitchRadar60GMessage(uint8_t control, uint8_t command) : Radar60GMessage(control, command, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }
    SwitchRadar60GMessage(uint8_t control, uint8_t command, bool on) : Radar60GMessage(control, command, 1) {
        getData()[0] = on ? 0x01 : 0x00;
        calculateChecksum();
    }
    SwitchRadar60GMessage(uint8_t* data, int length) : Radar60GMessage(data, length) {}
    SwitchRadar60GMessage(uint8_t control, uint8_t command, uint8_t* data, size_t length) : Radar60GMessage(control, command, data, length) {}
    SwitchRadar60GMessage(const uint8_t* header, const uint8_t* data, size_t length, const uint8_t* checksum, const uint8_t* trailer) : Radar60GMessage(header, data, length, checksum, trailer) {}

    bool isOn() const {
        return getData()[0] & 0x01;
    }
};

#if CONFIG_RADAR_SENSOR_PROFILE_SLEEP

class SleepSwitchRadar60GMessage : public SwitchRadar60GMessage {
public:
    SleepSwitchRadar60GMessage() : SwitchRadar60GMessage(SLEEP_MONITOR, SLEEP_MONITOR_GET_SWITCH) {}
    SleepSwitchRadar60GMessage(bool on) : SwitchRadar60GMessage(SLEEP_MONITOR, SLEEP_MONITOR_SET_SWITCH, on) {}
};

class SleepStruggleSwitchRadar60GMessage : public SwitchRadar60GMessage {
public:
    SleepStruggleSwitchRadar60GMessage() : SwitchRadar60GMessage(SLEEP_MONITOR, SLEEP_MONITOR_GET_STRUGGLE_SWITCH) {}
    SleepStruggleSwitchRadar60GMessage(bool on) : SwitchRadar60GMessage(SLEEP_MONITOR, SLEEP_MONITOR_SET_STRUGGLE_SWITCH, on) {}
};

class BreathStatusRadar60GMessage : public Radar60GMessage {
public:
    BreathStatusRadar60GMessage() : Radar60GMessage(BREATH_MONITOR, BREATH_MONITOR_GET_BREATH_STATE, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }

    BreathState getBreathState() const {
        return static_cast<BreathState>(getData()[0]);
    }

    std::string_view getBreathStateString() const {
        switch (getBreathState()) {
            case BreathState::Normal: return "normal";
            case BreathState::High: return "high";
            case BreathState::Low: return "low";
            case BreathState::None: return "none";
            default: return "unknown";
        }
    }
};

class SleepStatusRadar60GMessage : public Radar60GMessage {
public:
    SleepStatusRadar60GMessage() : Radar60GMessage(SLEEP_MONITOR, SLEEP_MONITOR_GET_SLEEP_STATE, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }
    
    SleepState getSleepState() const {
        return static_cast<SleepState>(getData()[0]);
    }

    std::string_view getSleepStateString() const {
        switch (getSleepState()) {
            case SleepState::DeepSleep: return "deep_sleep";
            case SleepState::LightSleep: return "light_sleep";
            case SleepState::Awake: return "awake";
            case SleepState::None: return "none";
            default: return "unknown";
        }
    }
};

class SleepAnomalyRadar60GMessage : public Radar60GMessage {
public:
    SleepAnomalyRadar60GMessage() : Radar60GMessage(SLEEP_MONITOR, SLEEP_MONITOR_GET_SLEEP_ANOMALY, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }
    
    SleepAnomaly getAnomaly() const {
        return static_cast<SleepAnomaly>(getData()[0]);
    }

    std::string_view getAnomalyString() const {
        switch (getAnomaly()) {
            case SleepAnomaly::SleepDurationLessThan4Hours: return "sleep_duration_less_than_4_hours";
            case SleepAnomaly::SleepDurationGreaterThan12Hours: return "sleep_duration_greater_than_12_hours";
            case SleepAnomaly::LongTermAbnormalNoPersonDetected: return "long_term_abnormal_no_person_detected";
            case SleepAnomaly::None: return "none";
            default: return "unknown";
        }
    }
};

class SleepSummaryRadar60GMessage : public Radar60GMessage {
public:
    SleepSummaryRadar60GMessage() : Radar60GMessage(SLEEP_MONITOR, SLEEP_MONITOR_GET_SLEEP_SUMMARY, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }
    
    bool hasPresence() const {
        return getData()[0];
    }

    SleepState getSleepState() const {
        if(getDataLength() < 8) {
            return SleepState::None;
        }
        return static_cast<SleepState>(getData()[1]);
    }

    std::string_view getSleepStateString() const {
        switch (getSleepState()) {
            case SleepState::DeepSleep: return "deep_sleep";
            case SleepState::LightSleep: return "light_sleep";
            case SleepState::Awake: return "awake";
            case SleepState::None: return "none";
            default: return "unknown";
        }
    }

    int getAvarageBreathRate() const {
        if(getDataLength() < 8) {
            return 0;
        }
        return getData()[2];
    }

    int getAvarageHeartRate() const {
        if(getDataLength() < 8) {
            return 0;
        }
        return getData()[3];
    }

    int getTurnOverCount() const {
        if(getDataLength() < 8) {
            return 0;
        }
        return getData()[4];
    }

    int getLargeMovementRatio() const {
        if(getDataLength() < 8) {
            return 0;
        }
        return getData()[5];
    }

    int getSmallMovementRatio() const {
        if(getDataLength() < 8) {
            return 0;
        }
        return getData()[6];
    }

    int getApneaCount() const {
        if(getDataLength() < 8) {
            return 0;
        }
        return getData()[7];
    }
};

class SleepStatisticsRadar60GMessage : public Radar60GMessage {
public:
    SleepStatisticsRadar60GMessage() : Radar60GMessage(SLEEP_MONITOR, SLEEP_MONITOR_GET_SLEEP_STATISTICS, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }
    
    int getSleepScore() const {
        if(getDataLength() < 12) {
            return 0;
        }
        return getData()[0];
    }

    int getSleepDuration() const {
        if(getDataLength() < 12) {
            return 0;
        }
        return (getData()[1] << 8) | getData()[2];
    }

    int getAwakeRatio() const {
        if(getDataLength() < 12) {
            return 0;
        }
        return getData()[3];
    }

    int getLightSleepRatio() const {
        if(getDataLength() < 12) {
            return 0;
        }
        return getData()[4];
    }

    int getDeepSleepRatio() const {
        if(getDataLength() < 12) {
            return 0;
        }
        return getData()[5];
    }

    int getOutOfBedDuration() const {
        if(getDataLength() < 12) {
            return 0;
        }
        return getData()[6];
    }

    int getOutOfBedCount() const {
        if(getDataLength() < 12) {
            return 0;
        }
        return getData()[7];
    }

    int getTurnOverCount() const {
        if(getDataLength() < 12) {
            return 0;
        }
        return getData()[8];
    }

    int getAverageBreathRate() const {
        if(getDataLength() < 12) {
            return 0;
        }
        return getData()[9];
    }

    int getAverageHeartRate() const {
        if(getDataLength() < 12) {
            return 0;
        }
        return getData()[10];
    }

    int getApneaCount() const {
        if(getDataLength() < 12) {
            return 0;
        }
        return getData()[11];
    }
};

class SleepQualityRadar60GMessage : public Radar60GMessage {
public:
    SleepQualityRadar60GMessage() : Radar60GMessage(SLEEP_MONITOR, SLEEP_MONITOR_GET_SLEEP_QUALITY, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }
    
    int getSleepQuality() const {
        return getData()[0];
    }
};

#endif

#if CONFIG_RADAR_SENSOR_PROFILE_FALL

class HeightProportionSwitchRadar60GMessage : public SwitchRadar60GMessage {
public:
    HeightProportionSwitchRadar60GMessage() : SwitchRadar60GMessage(FALL_MONITOR, FALL_MONITOR_GET_HEIGHT_PROPORTION_SWITCH) {}
    HeightProportionSwitchRadar60GMessage(bool on) : SwitchRadar60GMessage(FALL_MONITOR, FALL_MONITOR_SET_HEIGHT_PROPORTION_SWITCH, on) {}
};

#endif

#if CONFIG_RADAR_SENSOR_PROFILE_SLEEP

class HeartbeatRadar60GMessage : public Radar60GMessage
{
public:
    HeartbeatRadar60GMessage() : Radar60GMessage(SYSTEM_FUNCTION, SYSTEM_FUNCTION_HEARTBEAT, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }
    HeartbeatRadar60GMessage(uint8_t* data, const int length) : Radar60GMessage(data, length) {}
    HeartbeatRadar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) : Radar60GMessage(control, command, data, length) {}
    HeartbeatRadar60GMessage(const uint8_t* header, const uint8_t* data, const size_t length, const uint8_t* checksum, const uint8_t* trailer) : Radar60GMessage(header, data, length, checksum, trailer) {}
};

#endif

class InitializationRadar60GMessage : public Radar60GMessage
{
public:
    InitializationRadar60GMessage() :  Radar60GMessage(WORK_CONDITION, WORK_CONDITION_GET_INITIALIZATION, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }
    InitializationRadar60GMessage(uint8_t* data, const int length) : Radar60GMessage(data, length) {}
    InitializationRadar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) : Radar60GMessage(control, command, data, length) {}
    InitializationRadar60GMessage(const uint8_t* header, const uint8_t* data, const size_t length, const uint8_t* checksum, const uint8_t* trailer) : Radar60GMessage(header, data, length, checksum, trailer) {}
    bool isInitializationCompleted() const {
        return getData()[0] != 0x02;
    }
};

class ErrorRadar60GMessage : public Radar60GMessage
{
public:
    ErrorRadar60GMessage(uint8_t* data, const int length) : Radar60GMessage(data, length) {}
    ErrorRadar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) : Radar60GMessage(control, command, data, length) {}
    ErrorRadar60GMessage(const uint8_t* header, const uint8_t* data, const size_t length, const uint8_t* checksum, const uint8_t* trailer) : Radar60GMessage(header, data, length, checksum, trailer) {}

    int getErrorCode() const {
        int errorCode = 0;
        for(int i=0; i < getDataLength(); i++)
        {
            errorCode = errorCode << 8 | getData()[i];    
        }
        return errorCode;
    }

    std::string_view getErrorMessage() const {
        int errorCode = getErrorCode();
        switch (errorCode) {
            case 0x00: return "No error";
            case 0x01: return "Radar chip error";
            case 0x02: return "Encryption error";
        }
        return "Unknown error";
    }
};

class AngleRadar60GMessage : public Radar60GMessage
{
public:
    AngleRadar60GMessage() : Radar60GMessage(RADAR_INFO, RADAR_INFO_GET_ANGLE, 1) {
        getData()[0] = 0x0f;
        calculateChecksum();
    }
    AngleRadar60GMessage(int xAngle, int yAngle, int zAngle) : Radar60GMessage(RADAR_INFO, RADAR_INFO_SET_ANGLE, 6) {
        getData()[0] = (xAngle >> 8) & 0xFF;
        getData()[1] = xAngle & 0xFF;
        getData()[2] = (yAngle >> 8) & 0xFF;
        getData()[3] = yAngle & 0xFF;
        getData()[4] = (zAngle >> 8) & 0xFF;
        getData()[5] = zAngle & 0xFF;
        calculateChecksum();
    }
    AngleRadar60GMessage(uint8_t* data, const int length) : Radar60GMessage(data, length) {}
    AngleRadar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) : Radar60GMessage(control, command, data, length) {}
    AngleRadar60GMessage(const uint8_t* header, const uint8_t* data, const size_t length, const uint8_t* checksum, const uint8_t* trailer) : Radar60GMessage(header, data, length, checksum, trailer) {}

    int getXAngle() const {
        return (getData()[0] << 8) | getData()[1];
    }
    int getYAngle() const {
        return (getData()[2] << 8) | getData()[3];
    }
    int getZAngle() const {
        return (getData()[4] << 8) | getData()[5];
    }
};


#endif // RADAR_60G_MESSAGE_H
