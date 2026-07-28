#include "radar_60g_message.h"

uint8_t validControlBytes[] = {
    SYSTEM_FUNCTION,
    PRODUCT_INFO, 
    OTA_CONTROL,
    RADAR_INFO, 
    RADAR_RANGE,
    PRESENCE_MONITOR,
    BREATH_MONITOR,
    FALL_MONITOR,
    SLEEP_MONITOR,
    HEART_MONITOR,
};
uint8_t validCommandSystemBytes[] = {
    SYSTEM_FUNCTION_HEARTBEAT, 
    SYSTEM_FUNCTION_RESET,
};
uint8_t validCommandProductBytes[] = {
    PRODUCT_INFO_MODEL,
    PRODUCT_INFO_ID,
    PRODUCT_INFO_HARDWARE,
    PRODUCT_INFO_FIRMWARE,
};
uint8_t validCommandWorkBytes[] = {
    WORK_CONDITION_INITIALIZATION,
    WORK_CONDITION_FAULT,
    WORK_CONDITION_GET_INITIALIZATION,
};
uint8_t validCommandOtaBytes[] = {
    OTA_START_UPGRADE,
    OTA_UPGRADE_PACKET,
    OTA_STOP_UPGRADE,
};
uint8_t validCommandRadarBytes[] = {
    RADAR_INFO_SET_ANGLE,
    RADAR_INFO_SET_HEIGHT,
    RADAR_INFO_AUTO_HEIGHT,
    RADAR_INFO_GET_ANGLE,
    RADAR_INFO_GET_HEIGHT,
};
uint8_t validCommandRadarRangeBytes[] = {
    RADAR_RANGE_IN_RANGE,
    RADAR_RANGE_GET_IN_RANGE,
};
uint8_t validCommandPresenceBytes[] = {
    PRESENCE_MONITOR_SET_SWITCH,
    PRESENCE_MONITOR_PRESENCE_STATE,
    PRESENCE_MONITOR_PRESENCE_INFO,
    PRESENCE_MONITOR_BODY_MOVEMENT,
    PRESENCE_MONITOR_HUMAN_DIST,
    PRESENCE_MONITOR_HUMAN_COORDINATES,
    PRESENCE_MONITOR_MOVEMENT_SPEED,
    0x10, // PRESENCE_MONITOR_UNKNOWN, placeholder for unknown command
};
uint8_t validCommandFallBytes[] = {
    FALL_MONITOR_SET_SWITCH,
    FALL_MONITOR_FALL_STATE,
    FALL_MONITOR_FALL_CONFIDENCE,
    FALL_MONITOR_FALL_LOCATION,
    FALL_MONITOR_PRESENCE,
    FALL_MONITOR_SET_PRESENCE_DURATION,
    FALL_MONITOR_SET_RESIDENCE_SWITCH,
    FALL_MONITOR_SET_FALL_TIME,
    FALL_MONITOR_SET_FALL_SENSITIVITY,
    FALL_MONITOR_SET_HEIGHT_BREAKING,
    FALL_MONITOR_SET_HEIGHT_PROPORTION_SWITCH,
    FALL_MONITOR_GET_SWITCH,
    FALL_MONITOR_GET_FALL_STATE,
    FALL_MONITOR_GET_FALL_CONFIDENCE,
    FALL_MONITOR_GET_FALL_LOCATION,
    FALL_MONITOR_GET_PRESENCE,
    FALL_MONITOR_GET_PRESENCE_DURATION,
    FALL_MONITOR_GET_RESIDENCE_SWITCH,
    FALL_MONITOR_GET_FALL_TIME,
    FALL_MONITOR_GET_FALL_SENSITIVITY,
    FALL_MONITOR_GET_AUTO_HEIGHT,
    FALL_MONITOR_GET_HEIGHT_BREAKING,
    FALL_MONITOR_GET_HEIGHT_PROPORTION_SWITCH,
    0x19, // FALL_MONITOR_UNKNOWN, placeholder for unknown command
};

u_int8_t validCommandSleepBytes[] = {
    SLEEP_MONITOR_SET_SWITCH,
    SLEEP_MONITOR_BED_STATUS,
    SLEEP_MONITOR_SLEEP_STATE,
    SLEEP_MONITOR_AWAKE_DURATION,
    SLEEP_MONITOR_LIGHT_SLEEP_DURATION,
    SLEEP_MONITOR_DEEP_SLEEP_DURATION,
    SLEEP_MONITOR_SLEEP_SCORE,
    SLEEP_MONITOR_SLEEP_SUMMARY,
    SLEEP_MONITOR_SLEEP_STATISTICS,
    SLEEP_MONITOR_SLEEP_ANOMALY,
    SLEEP_MONITOR_SLEEP_QUALITY,
    SLEEP_MONITOR_STRUGGLE_STATE,
    SLEEP_MONITOR_NO_PERSON_TIMER,
    SLEEP_MONITOR_SET_STRUGGLE_SWITCH,
    SLEEP_MONITOR_SET_NO_PERSON_SWITCH,
    SLEEP_MONITOR_SET_NO_PERSON_TIMEOUT,
    SLEEP_MONITOR_SET_SLEEP_END_TIMEOUT,
    SLEEP_MONITOR_SET_STRUGGLE_SENSITIVITY,
    SLEEP_MONITOR_GET_SWITCH,
    SLEEP_MONITOR_GET_BED_STATUS,
    SLEEP_MONITOR_GET_SLEEP_STATE,
    SLEEP_MONITOR_GET_AWAKE_DURATION,
    SLEEP_MONITOR_GET_LIGHT_SLEEP_DURATION,
    SLEEP_MONITOR_GET_DEEP_SLEEP_DURATION,
    SLEEP_MONITOR_GET_SLEEP_SCORE,
    SLEEP_MONITOR_GET_SLEEP_SUMMARY,
    SLEEP_MONITOR_GET_SLEEP_ANOMALY,
    SLEEP_MONITOR_GET_SLEEP_STATISTICS,
    SLEEP_MONITOR_GET_SLEEP_QUALITY,
    SLEEP_MONITOR_GET_STRUGGLE_STATE,
    SLEEP_MONITOR_GET_NO_PERSON_TIMER,
    SLEEP_MONITOR_GET_STRUGGLE_SWITCH,
    SLEEP_MONITOR_GET_NO_PERSON_SWITCH,
    SLEEP_MONITOR_GET_NO_PERSON_TIMEOUT,
    SLEEP_MONITOR_GET_SLEEP_END_TIMEOUT,
    SLEEP_MONITOR_GET_STRUGGLE_SENSITIVITY,
};

u_int8_t validCommandHeartBytes[] = {
    HEART_MONITOR_SET_SWITCH,
    HEART_MONITOR_HEART_RATE,
    HEART_MONITOR_HEART_RATE_WAVEFORM,
    HEART_MONITOR_SET_HEART_RATE_WAVEFORM_SWITCH,
    HEART_MONITOR_GET_SWITCH,
    HEART_MONITOR_GET_HEART_RATE,
    HEART_MONITOR_GET_HEART_RATE_WAVEFORM,
    HEART_MONITOR_GET_HEART_RATE_WAVEFORM_SWITCH,
};

u_int8_t validCommandBreathBytes[] = {
    BREATH_MONITOR_SET_SWITCH,
    BREATH_MONITOR_BREATH_STATE,
    BREATH_MONITOR_BREATH_RATE,
    BREATH_MONITOR_WAVEFORM,
    BREATH_MONITOR_SET_LOW_THRESHOLD,
    BREATH_MONITOR_SET_WAVEFORM_SWITCH,
    BREATH_MONITOR_GET_SWITCH,
    BREATH_MONITOR_GET_BREATH_STATE,
    BREATH_MONITOR_GET_BREATH_RATE,
    BREATH_MONITOR_GET_WAVEFORM,
    BREATH_MONITOR_GET_LOW_THRESHOLD,
    BREATH_MONITOR_GET_WAVEFORM_SWITCH,
};

static const char *TAG = "radar_60g_message";

Radar60GMessage::Radar60GMessage()
        : deleteData(false),
            control(0),
            command(0),
            data(nullptr),
            length(0),
            checksum(0),
            validBoundry(false)
{
}

Radar60GMessage::Radar60GMessage(const Radar60GMessage &other)
        : deleteData(false),
          control(other.control),
          command(other.command),
          data(nullptr),
          length(other.length),
          checksum(other.checksum),
          validBoundry(other.validBoundry)
{
    if (other.data != nullptr && other.length > 0) {
        data = static_cast<uint8_t*>(malloc(other.length));
        if (data != nullptr) {
            memcpy(data, other.data, other.length);
            deleteData = true;
        } else {
            ESP_LOGE(TAG, "Failed to allocate %zu bytes while copying message", other.length);
            length = 0;
            validBoundry = false;
        }
    }
}

Radar60GMessage::Radar60GMessage(Radar60GMessage &&other) noexcept
        : deleteData(other.deleteData),
          control(other.control),
          command(other.command),
          data(other.data),
          length(other.length),
          checksum(other.checksum),
          validBoundry(other.validBoundry)
{
    other.deleteData = false;
    other.data = nullptr;
    other.length = 0;
    other.checksum = 0;
    other.validBoundry = false;
}

Radar60GMessage::Radar60GMessage(uint8_t* data, const int length) 
{
    // Validate minimum frame size: 2(header) + 2(ctrl/cmd) + 2(len_field) + 1(checksum) + 2(trailer) = 9 bytes minimum
    if (length < 9) {
        ESP_LOGW("radar_60g_message", "Invalid frame size: %d bytes (minimum 9)", length);
        validBoundry = false;
        this->length = 0;
        this->data = nullptr;
        this->deleteData = false;
        return;
    }
    
    // Extract message data
    validBoundry = (data[0] == MESSAGE_HEAD1 && 
        data[1] == MESSAGE_HEAD2 &&
        data[length-2] == MESSAGE_TAIL1 &&
        data[length-1] == MESSAGE_TAIL2);
    control = data[2];
    command = data[3];
    this->length = ((size_t)data[4] << 8) | data[5];
    checksum = data[6 + this->length];
    this->data = (uint8_t*)malloc(this->length);
    deleteData = true;
    if (this->data) {
        memcpy(this->data, data + 6, this->length);
    } else {
        ESP_LOGE("radar_60g_message", "Failed to allocate %zu bytes for message payload", this->length);
        validBoundry = false;
    }
}

Radar60GMessage::Radar60GMessage(const uint8_t control, const uint8_t command, const size_t length) :
    control(control),
    command(command),
    length(length)
{
    this->validBoundry = true;
    this->data = (uint8_t*)calloc(length, sizeof(uint8_t));
    this->calculateChecksum();
    this->deleteData = true;
}

Radar60GMessage::Radar60GMessage(const uint8_t control, const uint8_t command, uint8_t* data, const size_t length) :
    control(control),
    command(command),
    data(data),
    length(length)
{
    this->validBoundry = true;
    this->calculateChecksum();
    this->deleteData = false;
}

Radar60GMessage::Radar60GMessage(const uint8_t* header, const uint8_t* data, size_t length, const uint8_t* checksum, const uint8_t* trailer) 
{
    // Validate header and trailer
    this->validBoundry = (header[0] == MESSAGE_HEAD1 && 
        header[1] == MESSAGE_HEAD2 &&
        trailer[0] == MESSAGE_TAIL1 &&
        trailer[1] == MESSAGE_TAIL2);

    // Extract message data
    this->control = header[2];
    this->command = header[3];
    this->length = ((size_t)header[4] << 8) | header[5];
    this->data = (uint8_t*)malloc(this->length);
    memcpy(this->data, data, this->length);
    this->checksum = checksum[0];
    this->deleteData = true;
}

Radar60GMessage::~Radar60GMessage() {
    if (this->deleteData)
    {
        free(data);
        //delete[] this->data;
    }
}

Radar60GMessage& Radar60GMessage::operator=(const Radar60GMessage &other)
{
    if (this == &other) {
        return *this;
    }

    if (deleteData && data != nullptr) {
        free(data);
    }

    control = other.control;
    command = other.command;
    length = other.length;
    checksum = other.checksum;
    validBoundry = other.validBoundry;
    data = nullptr;
    deleteData = false;

    if (other.data != nullptr && other.length > 0) {
        data = static_cast<uint8_t*>(malloc(other.length));
        if (data != nullptr) {
            memcpy(data, other.data, other.length);
            deleteData = true;
        } else {
            ESP_LOGE(TAG, "Failed to allocate %zu bytes while assigning message", other.length);
            length = 0;
            validBoundry = false;
        }
    }

    return *this;
}

Radar60GMessage& Radar60GMessage::operator=(Radar60GMessage &&other) noexcept
{
    if (this == &other) {
        return *this;
    }

    if (deleteData && data != nullptr) {
        free(data);
    }

    deleteData = other.deleteData;
    control = other.control;
    command = other.command;
    data = other.data;
    length = other.length;
    checksum = other.checksum;
    validBoundry = other.validBoundry;

    other.deleteData = false;
    other.data = nullptr;
    other.length = 0;
    other.checksum = 0;
    other.validBoundry = false;

    return *this;
}

void Radar60GMessage::calculateChecksum() {
    // Calculate checksum
    uint8_t* messageData = new uint8_t[6 + length];
    messageData[0] = MESSAGE_HEAD1;
    messageData[1] = MESSAGE_HEAD2;
    messageData[2] = control;
    messageData[3] = command;
    messageData[4] = (length >> 8) & 0xFF;
    messageData[5] = length & 0xFF;
    memcpy(messageData + 6, data, length);
    this->checksum = 0;
    for (size_t i = 0; i < length + 6; i++) 
    {
        this->checksum += messageData[i];
    }
    delete[] messageData;
}

bool Radar60GMessage::isValidFrame() const {
    if (!this->validBoundry)
    {
        ESP_LOGD(TAG, "Invalid Boundry.");
        return false;
    }
    uint8_t* validCommands = (uint8_t*)0;   
    size_t arraySize = 0;
    switch(control)
    {
        case SYSTEM_FUNCTION:
            validCommands = validCommandSystemBytes;
            arraySize = sizeof(validCommandSystemBytes);
            break;
        case PRODUCT_INFO:
            validCommands = validCommandProductBytes;
            arraySize = sizeof(validCommandProductBytes);
            break;
        case WORK_CONDITION:
            validCommands = validCommandWorkBytes;
            arraySize = sizeof(validCommandWorkBytes);
            break;
        case OTA_CONTROL:
            validCommands = validCommandOtaBytes;
            arraySize = sizeof(validCommandOtaBytes);
            break;
        case RADAR_INFO:
            validCommands = validCommandRadarBytes; 
            arraySize = sizeof(validCommandRadarBytes);
            break;
        case RADAR_RANGE:
            validCommands = validCommandRadarRangeBytes; 
            arraySize = sizeof(validCommandRadarRangeBytes);
            break;
        case PRESENCE_MONITOR:
            validCommands = validCommandPresenceBytes;
            arraySize = sizeof(validCommandPresenceBytes);
            break;
        case BREATH_MONITOR:
            validCommands = validCommandBreathBytes;
            arraySize = sizeof(validCommandBreathBytes);
            break;
        case FALL_MONITOR:  
            validCommands = validCommandFallBytes;
            arraySize = sizeof(validCommandFallBytes);
            break;   
        case SLEEP_MONITOR:
            validCommands = validCommandSleepBytes;
            arraySize = sizeof(validCommandSleepBytes);
            break;
        case HEART_MONITOR:
            validCommands = validCommandHeartBytes;
            arraySize = sizeof(validCommandHeartBytes);
            break;
    }
    if (validCommands == (uint8_t*)0) 
    {
        ESP_LOGD(TAG, "Invalid control.");
        return false;
    }

    for(int i = 0; i < arraySize; i++)
    {
        if(validCommands[i] == command)
        {
            return this->isValidChecksum();
        }
    }
    ESP_LOGD(TAG, "Invalid command.");
    return false;
}

bool Radar60GMessage::isValidChecksum() const 
{
    uint8_t calculatedChecksum = MESSAGE_HEAD1 + MESSAGE_HEAD2 + this->control + this->command + (uint8_t)((this->length >> 8) & 0xFF) + (uint8_t)(this->length & 0xFF);
    for (int i = 0; i < length; i++) {
        calculatedChecksum += this->data[i];
    }
    ESP_LOGD(TAG, "Calculated: %02X, Provided: %02X.", calculatedChecksum, this->checksum);
    return calculatedChecksum == this->checksum;
}

uint8_t* Radar60GMessage::createMessageData() const 
{
    uint8_t* messageData = new uint8_t[9 + length];
    messageData[0] = MESSAGE_HEAD1;
    messageData[1] = MESSAGE_HEAD2;
    messageData[2] = control;
    messageData[3] = command;
    messageData[4] = (length >> 8) & 0xFF;
    messageData[5] = length & 0xFF;
    memcpy(messageData + 6, data, length);
    messageData[length + 6] = checksum;
    messageData[length + 7] = MESSAGE_TAIL1;
    messageData[length + 8] = MESSAGE_TAIL2;
    return messageData;
}

std::string Radar60GMessage::toString() const 
{
    std::stringstream ss;
    ss << "Control: " << std::hex << std::setfill('0') << std::setw(2) << static_cast<int>(control) << ", ";
    ss << "Command: " << std::hex << std::setfill('0') << std::setw(2) << static_cast<int>(command) << ", ";
    ss << "Length: " << std::dec << length << ", ";
    ss << "Checksum: " << std::hex << std::setfill('0') << std::setw(2) << static_cast<int>(checksum) << std::endl;
    ss << "Data: ";
    for (size_t i = 0; i < length; i++) {
        ss << std::hex << std::setfill('0') << std::setw(2) << static_cast<int>(data[i]) << " ";
    }
    return ss.str();
}
