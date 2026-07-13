/* 
 * HapticAPI.h
 *
 * Copyright (c) 2021 Cirque Corp. Restrictions apply. 
 * See: www.cirque.com/sw-license
 */

#ifndef HapticAPI_H_
#define HapticAPI_H_

#pragma pack(1)

#define HAPTIC_API_VERSION 0x01

#if (HAPTIC_FEATURE == 1)
#if HAPTIC_VENDOR_ID == HAPTIC_VENDOR_TAIFANG
    #include "HapticAPI_Taifang.h"
#elif HAPTIC_VENDOR_ID == HAPTIC_VENDOR_NDT
    #include "HapticAPI_NDT.h"
#elif HAPTIC_VENDOR_ID == HAPTIC_VENDOR_BOREAS
    #include "HapticAPI_Boreas.h"
#else
    #error HAPTIC_VENDOR_ID is not set or not recognized
#endif
#endif // (HAPTIC_FEATURE == 1)
/** @brief Enumeration of haptic API message types. */
enum control_command_response
{
    command = 0,
    response = 0x080

};

/** @brief Enumeration of haptic API commands. */
typedef enum
{
    haptic_api_command_reset                                = 0x00,
    haptic_api_command_sleep                                = 0x01,
    haptic_api_command_play                                 = 0x02,
    haptic_api_command_enable_haptic                        = 0x03,
    haptic_api_command_configure_press_force                = 0x04,
    haptic_api_command_configure_feedback_intensity         = 0x05,
    haptic_api_command_configure_press_feedback_waveform    = 0x06,
    haptic_api_command_configure_release_force              = 0x07,
    haptic_api_command_configure_release_feedback_waveform  = 0x09,
    haptic_api_command_read_click_configuration             = 0x0A,
    haptic_api_command_read_firmware_version                = 0x0B,
    haptic_api_command_set_zone_reporting                   = 0x0C,
    haptic_api_command_get_waveform_count                   = 0x0D,
    haptic_api_command_get_events                           = 0x0E,
    haptic_api_command_get_computed_force                   = 0x10,
    haptic_api_command_enable_contact_data                  = 0x13,
    haptic_api_command_contact_data_one_shot                = 0x14,

    haptic_api_command_no_command = 0xff

}haptic_api_commands;

/** @brief Enumeration of haptic API pass through feature. */
enum haptic_api_host_forwarded
{
    haptic_api_pass_data_to_haptic = 0x40,
    haptic_api_get_passthru_response_from_haptic = 0x41,
};

/** @brief Enumeration of haptic API events. */
enum haptic_api_events
{
    haptic_api_event_boot = 0x80,
    haptic_api_event_haptic_ic_error    = 0x81,
    haptic_api_event_click              = 0x82,
    haptic_api_event_touch              = 0x83,
    haptic_api_event_zone_touch         = 0x84,
    haptic_api_event_contact_drag       = 0x85,
};

enum haptic_button_press
{
    haptic_button_central_zone = 0x01,
    haptic_button_left_button = 0x02,
    haptic_button_middle_button = 0x04,
    haptic_button_right_button = 0x08,
};

/**
 * zoneTouch_t.
 *
 * @brief Zonal contact reporting struct used to toggle zones.
 */
struct zoneTouchToggle_t
{
uint8_t padArea         : 1;    /**< pad */
uint8_t rightButton     : 1;    /**< right button */
uint8_t middleButton    : 1;    /**< middle button */
uint8_t leftButton      : 1;    /**< left button */
uint8_t reserved4       : 4;    /**< reserved */
};

/**
 * zoneTouch_t.
 *
 * @brief Contains zonal contacts as required by Lenovo 3HB.
 */

typedef union zoneTouch_t
{
    struct
    {
        uint8_t palmClick       : 1;    /**< palm */
        uint8_t fingerClick     : 1;    /**< finger */
        uint8_t padArea         : 1;    /**< pad */
        uint8_t rightButton     : 1;    /**< right button */
        uint8_t middleButton    : 1;    /**< middle button */
        uint8_t leftButton      : 1;    /**< left button */
        uint8_t configureMode   : 2;    /**< configuration mode */
    };
    uint8_t u8; /**< uint8_t of all values */
} zoneTouch_t;


/**
 * control_field_t.
 *
 * @brief Stores error code and command response bits.
 */
struct control_field_t
{
    uint8_t error_code  : 4;    /**< errors */
    uint8_t reserved    : 3;    /**< reserved*/
    uint8_t cmd_rsp     : 1;    /**< response bit*/
};


/** FeedbackStrength */
typedef enum
{
    FeedbackStrength_low = 0,
    FeedbackStrength_Medium = 2,
    FeedbackStrength_High = 4,
} FeedbackStrength;

/**WaveformTypes */
typedef enum
{
    WaveformType_0 = 0,
    WaveformType_1 = 1,
    WaveformType_2 = 2,
    WaveformType_3 = 3,
    WaveformType_4 = 4,

} WaveformTypes;


/** HapticPayloadHeader*/
typedef struct HapticPayloadHeader
{
    uint8_t version;                    /**< api version*/
    uint8_t sequenceNumber;             /**< sequence number*/
    struct control_field_t control;     /**< control field*/
    uint8_t commandId;                  /**< command id*/
    uint8_t payloadLength_BE[2];        /**< payload length*/
    uint8_t payload[];                  /**< Command or response*/
} HapticPayloadHeader;


/** bitfield for ConfigService command*/
typedef union
{
    struct
    {
        uint8_t deepclick : 1;  /**< deep click*/
        uint8_t _reserved : 7;  /**< reserved*/
    };
    uint8_t composite;      /**< composite  */
} ConfigServiceBitfield;


/** @brief Enumeration of haptic level states. */
typedef enum
{
    HapticLow = 0,
    HapticMedium = 1,
    HapticHigh = 2,
} HapticValueType;



/**
 * contactID_t.
 *
 * @brief Defines contact ID structure.
 */
typedef struct
{
    uint8_t contactIdBits   : 3;/**< Contact id: number of contacts (0-4)*/
    uint8_t reserved1   : 1;    /**< reserved*/
    uint8_t reserved2   : 1;    /**< reserved*/
    uint8_t reserved3   : 1;    /**< reserved*/
    uint8_t tip         : 1;    /**< contact id tip bit, tip = 1 means contact is actively being tracked */
    uint8_t palm        : 1;    /**< contact id palm bit, Palm: 0=valid contact, 1= Large (palmed) contact */

} contactID_t;

/**
 * contactID_t.
 *
 * @brief Defines contact report structure.
 */
typedef struct
{
    contactID_t contactId; /**< contact id*/
    uint8_t x_Size;     /**< contact x size*/
    uint8_t y_Size;     /**< contact y size*/
    uint8_t x_BE[2];    /**< contact x dimension*/
    uint8_t y_BE[2];    /**< contact y dimension*/

} ContactInfo;


/**
 * command_payload_read_click_configuration_t.
 *
 * @brief Payload for click configuration.
 */
typedef struct command_payload_read_click_configuration_t//0x0A
{
    uint16_t pressForce;                /**< press force configuration */
    uint8_t pressIntensity;         /**< press intensity configuration */
    uint8_t pressWaveform;          /**< press waveform configuration */
    uint16_t releaseForce;          /**< release force configuration */
    uint8_t releaseIntensity;       /**< release intensity configuration */
    uint8_t releaseWaveform;        /**< release waveform configuration */
    uint16_t buttonForce;           /**< button force configuration */
    uint16_t buttonReleaseForce;    /**< button release force configuration */

}command_payload_read_click_configuration_t;
/**
 * command_payload_read_fw_version_t.
 *
 * @brief Firmware version payload.
 */
typedef struct command_payload_read_fw_version_t //0x0B
{
    uint8_t fwVersionByte1; /**< Firmware version byte 1 */
    uint8_t fwVersionByte2; /**< Firmware version byte 2 */
    uint8_t fwVersionByte3; /**< Firmware version byte 3 */

}command_payload_read_fw_version_t;

/**
 * command_payload_firmware_upgrade_t.
 *
 * @brief Firmware upgrade payload - currently unsupported.
 */
typedef struct command_payload_firmware_upgrade_t //0x0C
{
    uint8_t errStatus;  /**< Error status */
}command_payload_firmware_upgrade_t;

/**
 * command_payload_get_waveform_count_t.
 *
 * @brief Waveform count payload.
 */
typedef struct command_payload_get_waveform_count_t //0x0D
{
    uint8_t waveformCount;  /**< waveform count */
}command_payload_get_waveform_count_t;

/**
 * ContactDataOptions
 * @brief bitfield toggling contactData packets
 */
typedef union ContactDataOptions
{
    struct
    {
        uint8_t force_ic  : 1; /**< ContactData packets sent to ForceIC */
        uint8_t ptp       : 1; /**< PTP packets */
        uint8_t _reserved : 6; /**< Do not use */
    };
    uint8_t u8;  /**< use this as a uint8_t instead of by bitfields */
} ContactDataOptions;

/**
 * command_payload_enable_contact_data_t
 * @brief packet for HID command
 */
typedef struct command_payload_enable_contact_data //0x13
{
    ContactDataOptions options; /**< choose which ContactData packet to enable/ disable */
}command_payload_enable_contact_data_t;

/**
 * command_payload_contact_data_one_shot_t
 * @brief packet for HID command
 */
typedef struct command_payload_contact_data_one_shot //0x14
{
    ContactDataOptions options; /**< choose which one shot packet to send */
}command_payload_contact_data_one_shot_t;


////////////////////////////////////////////////////////////////////////////////
//Events
////////////////////////////////////////////////////////////////////////////////

/**
 * event_field_t.
 *
 * @brief Event report payload.
 */
typedef struct event_field_t
{

    uint8_t unused: 3;      /**< reserved */
    uint8_t computedForce : 1;  /**< computed force event */
    uint8_t passthru: 1;    /**< passthrough event */
    uint8_t click: 1;       /**< click event */
    uint8_t icerror: 1;     /**< ic error event */
    uint8_t boot : 1;       /**< Boot event */
}event_field_t;

/**
 * event_payload_haptic_ic_err_t.
 *
 * @brief Error report payload.
 */
typedef struct event_payload_haptic_ic_err_t //0x81
{

    uint8_t shortCircuit    : 1;/**< Short circuit error */
    uint8_t UVLO            : 1;/**< UVLO error */
    uint8_t IDAC            : 1;/**< IDAC error */
    uint8_t overTemp        : 1;/**< over temperature error */
    uint8_t overVoltage     : 1;/**< over voltage error */
    uint8_t maxPower        : 1;/**< max power error */
    uint8_t reserved1       : 1;/**< Not used */
    uint8_t reserved2       : 1;/**< Not used */

}event_payload_haptic_ic_err_t;

/**
 * event_payload_click_t.
 *
 * @brief Click state report payload.
 */
typedef struct event_payload_click_t //0x82
{
    uint8_t padClick :1;            /**< click state,  0x00 = Release, 0x01 = Press */
    uint8_t leftButtonClick :1;     /**< click state,  0x00 = Release, 0x01 = Press */
    uint8_t middleButtonClick :1;   /**< click state,  0x00 = Release, 0x01 = Press */
    uint8_t rightButtonClick :1;    /**< click state,  0x00 = Release, 0x01 = Press */
    uint8_t reserved :4;            /**< the reserved bytes                         */
}event_payload_click_t;


/**
 * event_zone_touch_t
 *
 * @brief report 3HB zone to ForceIC
 */
typedef struct event_zone_touch_t //0x84
{
    zoneTouch_t touchInfo; /**<touch information*/

#if (INCLUDE_OPTIONAL_DATA_FOR_ZONE_TOUCH_EVENT == 1)

    zoneTouch_t fingerInfo; /**< finger information*/
    zoneTouch_t palmInfo;   /**< palm information*/
#endif

} event_zone_touch_t;

/**
 * event_moving_contact_t
 *
 * @brief report if contact is moving
 */
typedef struct event_moving_contact_t //0x85
{
    uint8_t is_moving;  /**< indicate that the contact is moving*/
} event_moving_contact_t;


////////////////////////////////////////////////////////////////////////////////
//Commands
////////////////////////////////////////////////////////////////////////////////

/**
 * command_payload_play_t.
 *
 * @brief Play payload.
 */
typedef struct command_payload_play_t//0x02
{
    uint8_t intensity;      /**< intensity */
    uint8_t waveform;       /**< waveform */
    uint8_t repeatCount;    /**< Repeat count */

}command_payload_play_t;

/** e_enable_haptic */
enum e_enable_haptic
{
    disable_hapitics,
    enable_haptics
};

/**
 * command_payload_enable_haptic_t.
 *
 * @brief Enable haptic payload.
 */
typedef struct command_payload_enable_haptic_t//0x03
{
    uint8_t enable_disable; /**< Enable/Disalbee haptic 0=disable haptics, 1=enable haptics */
} command_payload_enable_haptic_t;

/**
 * command_payload_configure_press_force_t.
 *
 * @brief Press force payload.
 */
typedef struct command_payload_configure_press_force_t//0x04
{
    uint16_t press_force;   /**< Press force  */
} command_payload_configure_press_force_t;

/**
 * command_payload_configure_feedback_intensity_t.
 *
 * @brief Press intensity payload.
 */
typedef struct command_payload_configure_feedback_intensity_t//0x05
{
    uint16_t intensity;   /**< Press intensity  */
} command_payload_configure_feedback_intensity_t;

/**
 * command_payload_configure_press_feedback_waveform_t.
 *
 * @brief Press feedback waveform payload.
 */
typedef struct command_payload_configure_press_feedback_waveform_t//0x06
{
    uint8_t press_feedback_waveform;    /**<  Press feedback waveform  */
} command_payload_configure_press_feedback_waveform_t;

/**
 * command_payload_configure_release_force_t.
 *
 * @brief Release force payload.
 */
typedef struct command_payload_configure_release_force_t//0x07
{
    uint16_t release_force;     /**<  Release force */
} command_payload_configure_release_force_t;


/**
 * command_payload_configure_release_feedback_waveform_t.
 *
 * @brief Release feedback waveform payload.
 */
typedef struct command_payload_configure_release_feedback_waveform_t//0x09
{
    uint8_t release_feedback_waveform;  /**< Release feedback waveform */
} command_payload_configure_release_feedback_waveform_t;


/**
 * response_payload_get_computed_force_t
 *
 * @brief GetComputedForce(0x10) response
 */
typedef struct response_payload_get_computed_force_t //0x10
{
    uint16_t computed_force;  /**< Force measured by HapticIC*/
} response_payload_get_computed_force_t;


/**
 * response_read_firmware_version_t
 *
 * @brief ReadFirmwareVersion (0x0B) response
 */
typedef struct response_read_firmware_version_t
{
    uint8_t fw_version[3]; /**< Version of FW for Haptic IC */
}response_read_firmware_version_t;

/**
 * response_configure_release_force_t
 *
 * @brief Configure Release Force (0x07) response
 */
typedef struct response_configure_release_force_t
{
    uint16_t release_force; /**<Force threshold to release physical button*/
} response_configure_release_force_t;

#pragma pack()


// NOTE: currently ContactData is our largest packet
#define NUM_CONTACTS 5
#define HAPTIC_CMD_MAX_PAYLOAD (NUM_CONTACTS * sizeof(ContactInfo))
#define HAPTIC_CMD_MAX_SIZE (sizeof(HapticPayloadHeader) + HAPTIC_CMD_MAX_PAYLOAD)

/**
 * HapticPayloadHeader_deprecated
 *
 * @brief this will be removed when all vendor-specific code using it is revised
 */
typedef struct HapticPayloadHeader_deprecated
{
	uint8_t version;                    /**< api version*/
	uint8_t sequenceNumber;             /**< sequence number*/
	struct control_field_t control;     /**< control field*/
	uint8_t commandId;                  /**< command id*/
	uint8_t payloadLength_BE[2];        /**< payload length*/
} HapticPayloadHeader_deprecated;

/** HapticPayloadFormat*/
typedef struct
{
    HapticPayloadHeader_deprecated header;         /**< header*/
    uint8_t payload[HAPTIC_CMD_MAX_PAYLOAD];   /**< payload buffer*/
} HapticPayloadFormat;

void HapticAPI_BuildCmd(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        haptic_api_commands command_id);
void HapticAPI_BuildPlayCmd(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        command_payload_play_t playPayload);
void HapticAPI_BuildEnableHapticCmd(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        command_payload_enable_haptic_t* cmd);
void HapticAPI_BuildConfigurePressForceCmd(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        command_payload_configure_press_force_t* pressForce);
void HapticAPI_BuildConfigureFeedbackIntensityCmd(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        command_payload_configure_feedback_intensity_t* intensity);
void HapticAPI_BuildConfigurePressFeedbackWaveformCmd(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        command_payload_configure_press_feedback_waveform_t* pressFeedbackWaveform);
void HapticAPI_BuildConfigureReleaseForceCmd(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        command_payload_configure_release_force_t* pressFeedbackWaveform);

void HapticAPI_BuildContactsEvent(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        ContactInfo *contacts,
        uint8_t count);
void HapticAPI_BuildMovingContactEvent(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        event_moving_contact_t moving_contact);

#endif /* HapticAPI_H_ */
