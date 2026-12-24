/****************************************************************
*   File Name  : CAN_Driver.cpp
*   Description:
****************************************************************/

/****************************************************************
*   INCLUDES
****************************************************************/

#include "CAN_Driver.hpp"

// Library Includes
#include "driver/twai.h"

/****************************************************************
*   DEFINES, CONSTANTS
****************************************************************/

// Pin Definitions
const uint8_t CAN_TX_PIN = 18;
const uint8_t CAN_RX_PIN = 19;

// CAN Parameters
const uint16_t MAX_CAN_ID = 0x7FF; // Based on CAN Standard 11 bit identifier limit
const TickType_t TX_TIMEOUT = 0; // Max number of ticks to wait before failing to queue message for TX
const TickType_t RX_TIMEOUT = 0; // Max number of ticks to wait for a message in the RX queue

/****************************************************************
*   GLOBAL VARIABLES
****************************************************************/

/****************************************************************
*   LOCAL VARIABLES (declare as static)
****************************************************************/

/****************************************************************
*   LOCAL FUNCTION PROTOTYPES (declare as static)
****************************************************************/

static bool configureTWAI(void);

/****************************************************************
*   GLOBAL FUNCTIONS
****************************************************************/

/**************************************************
*   Function: CAN_Driver_Init
*   Description:
**************************************************/

bool CAN_Driver_Init(void)
{
    // Initialize TWAI
    bool twaiConfigSuccessful = configureTWAI();

    // Checking whether configuration was successful and returning if it's false
    if(twaiConfigSuccessful == false)
    {
        return false;
    }

    // No initialization failures so return true
    return true;
}


/**************************************************
*   Function: CAN_Driver_SendMsg
*   Description:
**************************************************/

bool CAN_Driver_SendMsg(uint32_t msgId, uint8_t dlc, const uint8_t *outgoingMsgData)
{
    // Checking to see if outgoing message parameters are valid
    if(msgId > MAX_CAN_ID || dlc > MAX_BYTES_OF_DATA_IN_MSG || outgoingMsgData == nullptr)
    {
        return false;
    }

    // Creating library specific frame to interface correctly with library functions
    twai_message_t libOutgoingMsg = {};

    // Converting generic frame to library frame
    libOutgoingMsg.identifier = msgId;
    libOutgoingMsg.data_length_code = dlc;
    memcpy(libOutgoingMsg.data, outgoingMsgData, libOutgoingMsg.data_length_code);

    // Sending message
    
    // Send message (Queue message for transmission). If TX buffer is full, wait up to TX_TIMEOUT ticks for available space before claiming no space for TX message
    esp_err_t sendMsgStatus = twai_transmit(&libOutgoingMsg, TX_TIMEOUT);

    // Checking whether message could be put in TX queue or not
    if(sendMsgStatus != ESP_OK)
    {
        // If this happens often either increase TX_TIMEOUT or implement retry loop like with MCP code.
        Serial.printf("CAN TX Error: ID 0x%3lX, Code %d\r\n", (uint32_t) msgId, (int)sendMsgStatus);
        return false;
    }

    // No errors so message was sent successfully (queued for transmission).
    return true;
}


/**************************************************
*   Function: CAN_Driver_ReceiveMsg
*   Description:
**************************************************/

bool CAN_Driver_ReceiveMsg(CAN_Msg_t *incomingMsg)
{
    // Checking to see if incoming message struct is valid
    if(incomingMsg == nullptr)
    {
        return false;
    }

    // Creating library specific frame to interface correctly with library functions
    twai_message_t libIncomingMsg = {};

    // Receive message
    esp_err_t receiveMsgStatus = twai_receive(&libIncomingMsg, RX_TIMEOUT);

    // Checking receive message error code and handle it appropriatly
    if(receiveMsgStatus == ESP_ERR_TIMEOUT)
    {
        return false;
    }
    else if(receiveMsgStatus != ESP_OK)
    {
        Serial.printf("Error receiveing message: Code %d\r\n", (int)receiveMsgStatus);
        return false;
    }
    
    // Checking to see whether received data is valid
    bool isMsgExtendedID = libIncomingMsg.extd;
    bool isMsgRemoteFrame = libIncomingMsg.rtr;
    bool isIdOutOfRange = libIncomingMsg.identifier > MAX_CAN_ID;
    bool isPayloadLargerThanMax = libIncomingMsg.data_length_code > MAX_BYTES_OF_DATA_IN_MSG;

    if(isMsgExtendedID || isMsgRemoteFrame || isIdOutOfRange || isPayloadLargerThanMax)
    {
        return false;
    }

    // Converting library frame to generic frame
    incomingMsg->msgId = libIncomingMsg.identifier;
    incomingMsg->dlc = libIncomingMsg.data_length_code;
    memcpy(incomingMsg->data, libIncomingMsg.data, incomingMsg->dlc);

    return true;
}


/****************************************************************
*   LOCAL FUNCTIONS
****************************************************************/

/**************************************************
*   Function: configureTWAI
*   Description: Initializes TWAI CAN controller using
*   using built in functions, captures return codes,
*   and prints debug info based on those return codes.
**************************************************/

static bool configureTWAI(void)
{
    // Configures CAN pins and sets operating mode
    twai_general_config_t generalConfig = TWAI_GENERAL_CONFIG_DEFAULT(
        (gpio_num_t)CAN_TX_PIN,
        (gpio_num_t)CAN_RX_PIN,
        TWAI_MODE_NORMAL
    );

    // Setting the software message queue to a max of 16 to make sure software buffer can hold more than enough messages at once
    generalConfig.tx_queue_len = 16;
    generalConfig.rx_queue_len = 16;
    
    // Sets CAN timing bit for 500 kbps
    twai_timing_config_t timingConfig = TWAI_TIMING_CONFIG_500KBITS();

    // Sets CAN message filter to allow all messages to come through
    twai_filter_config_t filterConfig = TWAI_FILTER_CONFIG_ACCEPT_ALL();
    
    // Initializes CAN controller with proper configurations
    esp_err_t returnCode = twai_driver_install(
        &generalConfig,
        &timingConfig,
        &filterConfig
    );

    // Checking ESP error return code to see whether TWAI was initialized correctly
    if(returnCode != ESP_OK)
    {
        Serial.printf("TWAI CAN Controller Initialization Error: Code %d\r\n", (int)returnCode);
        return false;
    }

    // Starting TWAI CAN controller
    returnCode = twai_start();

    if(returnCode != ESP_OK)
    {
        Serial.printf("TWAI CAN Controller Start Error: Code %d\r\n", (int)returnCode);

        // Uninitializes TWAI CAN controller to allow for proper deallocation of resources
        twai_driver_uninstall();
        
        return false;
    }

    // If no errors occured then CAN Driver initialized successfully
    Serial.println("TWAI CAN Controller Successfully Initialized");
    return true;
}