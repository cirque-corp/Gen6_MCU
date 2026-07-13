/* 
 * HapticAPI.c
 *
 * Copyright (c) 2021 Cirque Corp. Restrictions apply. 
 * See: www.cirque.com/sw-license
 */
 
#include <stdint.h>
#include <string.h>

#include "HapticAPI.h"
#include "Utils.h"


/*
 * Used to build the following parameter-less commands:
 *
 * haptic_api_command_reset
 * haptic_api_command_sleep
 * haptic_api_command_get_events
 * haptic_api_command_get_computed_force
 * haptic_api_command_read_click_configuration
 * haptic_api_command_read_firmware_version
 * haptic_api_command_get_waveform_count
 *
 * and this event-request commands
 * haptic_api_event_click
 *
 *
 */
void HapticAPI_BuildCmd(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        haptic_api_commands command_id)
{
    HapticPayloadHeader *packet = (HapticPayloadHeader *)buffer;

    packet->version = HAPTIC_API_VERSION;
    packet->sequenceNumber = sequence_number;
    packet->control.error_code = 0;
    packet->control.cmd_rsp = 0;
    packet->commandId = command_id;
    BE_set_u16(packet->payloadLength_BE, 0);
    *cmd_length = sizeof(HapticPayloadHeader);
}


void HapticAPI_BuildPlayCmd(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        command_payload_play_t playPayload)
{

    HapticPayloadHeader *packet = (HapticPayloadHeader *)buffer;

    packet->version = HAPTIC_API_VERSION;
    packet->sequenceNumber = sequence_number;
    packet->control.error_code = 0;
    packet->control.cmd_rsp = 0;
    packet->commandId = haptic_api_command_play;
    BE_set_u16(packet->payloadLength_BE, sizeof(command_payload_play_t));
    memcpy(packet->payload, &playPayload, sizeof(command_payload_play_t));

    *cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_play_t);

}

void HapticAPI_BuildEnableHapticCmd(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        command_payload_enable_haptic_t* cmd)
{
    HapticPayloadHeader *packet = (HapticPayloadHeader *)buffer;

    packet->version = HAPTIC_API_VERSION;
    packet->sequenceNumber = sequence_number;
    packet->control.error_code = 0;
    packet->control.cmd_rsp = 0;
    packet->commandId = haptic_api_command_enable_haptic;
    BE_set_u16(packet->payloadLength_BE, sizeof(command_payload_enable_haptic_t));
    packet->payload[0] = cmd->enable_disable;

    *cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_enable_haptic_t);
}

void HapticAPI_BuildConfigurePressForceCmd(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        command_payload_configure_press_force_t* pressForce)
{
    HapticPayloadHeader *packet = (HapticPayloadHeader *)buffer;

    packet->version = HAPTIC_API_VERSION;
    packet->sequenceNumber = sequence_number;
    packet->control.error_code = 0;
    packet->control.cmd_rsp = 0;
    packet->commandId = haptic_api_command_configure_press_force;
    BE_set_u16(packet->payloadLength_BE, sizeof(command_payload_configure_press_force_t));
    memcpy(packet->payload,  &pressForce->press_force, sizeof(command_payload_configure_press_force_t));

    *cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_configure_press_force_t);
}

void HapticAPI_BuildConfigureFeedbackIntensityCmd(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        command_payload_configure_feedback_intensity_t* intensity)
{
    HapticPayloadHeader *packet = (HapticPayloadHeader *)buffer;

    packet->version = HAPTIC_API_VERSION;
    packet->sequenceNumber = sequence_number;
    packet->control.error_code = 0;
    packet->control.cmd_rsp = 0;
    packet->commandId = haptic_api_command_configure_feedback_intensity;
    BE_set_u16(packet->payloadLength_BE, sizeof(command_payload_configure_feedback_intensity_t));
    packet->payload[0] = intensity->intensity;

    *cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_configure_feedback_intensity_t);
}

void HapticAPI_BuildConfigurePressFeedbackWaveformCmd(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        command_payload_configure_press_feedback_waveform_t* pressFeedbackWaveform)
{
    HapticPayloadHeader *packet = (HapticPayloadHeader *)buffer;

    packet->version = HAPTIC_API_VERSION;
    packet->sequenceNumber = sequence_number;
    packet->control.error_code = 0;
    packet->control.cmd_rsp = 0;
    packet->commandId = haptic_api_command_configure_press_feedback_waveform;
    BE_set_u16(packet->payloadLength_BE, sizeof(command_payload_configure_press_feedback_waveform_t));
    packet->payload[0] = pressFeedbackWaveform->press_feedback_waveform;

    *cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_configure_press_feedback_waveform_t);
}

void HapticAPI_BuildConfigureReleaseForceCmd(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        command_payload_configure_release_force_t* pressFeedbackWaveform)
{
    HapticPayloadHeader *packet = (HapticPayloadHeader *)buffer;

    packet->version = HAPTIC_API_VERSION;
    packet->sequenceNumber = sequence_number;
    packet->control.error_code = 0;
    packet->control.cmd_rsp = 0;
    packet->commandId = haptic_api_command_configure_release_force;
    BE_set_u16(packet->payloadLength_BE, sizeof(command_payload_configure_release_force_t));
    memcpy(packet->payload,  &pressFeedbackWaveform->release_force, sizeof(command_payload_configure_release_force_t));

    *cmd_length = sizeof(HapticPayloadHeader) + sizeof(command_payload_configure_release_force_t);
}



////////////////////////////////////////////////////////////////////////////////
// Events
////////////////////////////////////////////////////////////////////////////////


//0x83
void HapticAPI_BuildContactsEvent(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        ContactInfo *contacts,
        uint8_t count)
{
    HapticPayloadHeader *packet = (HapticPayloadHeader *)buffer;
    uint16_t payload_length = count * sizeof(ContactInfo);

    packet->version = HAPTIC_API_VERSION;
    packet->sequenceNumber = sequence_number;
    packet->control.error_code = 0;
    packet->control.cmd_rsp = 0;
    packet->commandId = haptic_api_event_touch;
    BE_set_u16(packet->payloadLength_BE, payload_length);
    memcpy(packet->payload,  contacts, payload_length);

    *cmd_length = sizeof(HapticPayloadHeader) + payload_length;
}

//0x84
void HapticAPI_BuildZoneContactsEvent(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        event_zone_touch_t *zone_touch)
{
    HapticPayloadHeader *packet = (HapticPayloadHeader *)buffer;

    packet->version = HAPTIC_API_VERSION;
    packet->sequenceNumber = sequence_number;
    packet->control.error_code = 0;
    packet->control.cmd_rsp = 0;
    packet->commandId = haptic_api_event_zone_touch;
    BE_set_u16(packet->payloadLength_BE, sizeof(event_zone_touch_t));
    memcpy(packet->payload,  zone_touch, sizeof(event_zone_touch_t));

    *cmd_length = sizeof(HapticPayloadHeader) + sizeof(event_zone_touch_t);
}


//0x85
void HapticAPI_BuildMovingContactEvent(
        uint8_t *buffer,
        uint8_t sequence_number,
        uint16_t *cmd_length,
        event_moving_contact_t moving_contact)
{
    HapticPayloadHeader *packet = (HapticPayloadHeader *)buffer;

    packet->version = HAPTIC_API_VERSION;
    packet->sequenceNumber = sequence_number;
    packet->control.error_code = 0;
    packet->control.cmd_rsp = 0;
    packet->commandId = haptic_api_event_contact_drag;
    BE_set_u16(packet->payloadLength_BE, sizeof(event_moving_contact_t));
    packet->payload[0] = moving_contact.is_moving;

    *cmd_length = sizeof(HapticPayloadHeader) + sizeof(event_moving_contact_t);
}
