#pragma once
/*
* OutputI2S.hpp - I2S driver code for ESPixelStick I2S Channel
*
* Project: ESPixelStick - An ESP8266 / ESP32 and E1.31 based pixel driver
* Copyright (c) 2026 Shelby Merrick
* http://www.forkineye.com
*
*  This program is provided free for you to use in any way that you wish,
*  subject to the laws and regulations where you are using it.  Due diligence
*  is strongly suggested before using this code.  Please give credit where due.
*
*  The Author makes no warranty of any kind, express or implied, with regard
*  to this program or the documentation contained in this document.  The
*  Author shall not be liable in any event for incidental or consequential
*  damages in connection with, or arising out of, the furnishing, performance
*  or use of these programs.
*
*/

#ifdef SUPPORT_I2S
#include "ESPixelStick.h"
#include "i2s_parallel.hpp"
#include "driver/gpio.h"

// #define USE_I2S_DEBUG_COUNTERS

class c_OutputI2S
{
private:
#ifdef USE_I2S_DEBUG_COUNTERS
struct I2SDebugCounters_t
{
    uint32_t ISR_handlerI;
    uint32_t ISR_handlerII;
    uint32_t ISR_handlerIII;
    uint32_t ISR_handlerIV;
    uint32_t ISR_handlerV;
    uint32_t ISR_handlerVI;
    uint32_t ISR_MoveToNextPortI;
    uint32_t ISR_MoveToNextPortII;
    uint32_t ISR_MoveToNextPortIII;
    uint32_t ISR_MoveToNextPortIV;
    uint32_t ISR_MoveToNextPortV;
    uint32_t ISR_MoveToNextPortVI;
    uint32_t ISR_MoveToNextPortVII;
    uint32_t ISR_MoveToNextPortVIII;
    uint32_t ISR_MoveToNextPortHasDataToSend;
};
#endif // def USE_I2S_DEBUG_COUNTERS


public:
    // a slot is one bit in the output item
    #define I2S_NUM_SLOTA i2s_bits_per_chan_t::I2S_BITS_PER_CHAN_8BIT
    #define I2S_MAX_NUM_PORTS 8

    typedef byte I2S_Item_t;

    struct OutputI2SChannelConfig_t
    {
        uint32_t      I2SChannelId;
        gpio_num_t    DataPin;
        void          *arg;
        bool          (*GetNextIntensityBitSlices) (void * arg, I2S_Item_t * data, uint32_t & numSlices, I2S_Item_t DefaultIntensitySliceData) = nullptr;
        bool          (*StartNewFrame) (void*arg) = nullptr;
        void          (*SetDefaultDataValue) (void*arg, I2S_Item_t DefaultIntensitySliceData) = nullptr;
        OutputI2SChannelConfig_t * NextPort;
        bool          IdleLevelIsHigh;
        volatile bool IsRunning;    // set true when processing data in the ISR
        volatile bool IsEnabled;    // true means the ISR can call the driver entry points
        volatile bool HasDataToSend;// true means the driver has reported that it has data to send.
        #ifdef USE_I2S_DEBUG_COUNTERS
        I2SDebugCounters_t I2SDebugCounters;
        #endif // def USE_I2S_DEBUG_COUNTERS
    };

    // must be a multiple of 32 bits (aka 4 bytes)
    #define I2S_NumSendBufferItems (256 * sizeof(uint32_t))

    struct TransmitDmaBuffer_t
    {
        alignas (4) lldesc_t   header; // must be first
        #ifdef USE_I2S_DEBUG_COUNTERS
        alignas (4) uint32_t   id;
        alignas (4) uint32_t   UsageCounter;
        #endif // def USE_I2S_DEBUG_COUNTERS
        alignas (4) I2S_Item_t data[I2S_NumSendBufferItems];
    };

    union I2SDataAsUint_t
    {
        c_OutputI2S::I2S_Item_t DataAsBytes[4];
        uint32_t AsUint;
    };

    union I2SDataAsUint64_t
    {
        c_OutputI2S::I2S_Item_t DataAsBytes[8];
        uint64_t AsUint;
    };

private:
    // array of configuration settings
    OutputI2SChannelConfig_t OutputI2SSlotConfigs[I2S_MAX_NUM_PORTS + 1];
    OutputI2SChannelConfig_t * pCurrentPort = OutputI2SSlotConfigs;

    bool ISR_MoveToNextPort();

    // must be more than zero
    #define I2S_NumSendBuffers 4

    // Class to manage the io device
    esp_i2s_parallel    i2sParallel;
    I2S_Item_t          DefaultIntensitySliceData = I2S_Item_t(-1);

    #ifdef USE_I2S_DEBUG_COUNTERS

    I2SDebugCounters_t I2SDebugCounters;

    #define I2S_DEBUG_INC_COUNTER(c)      {(++I2SDebugCounters.c); if(pCurrentPort){pCurrentPort->I2SDebugCounters.c++;}}
    #define I2S_DEBUG_COUNTER(c)          (I2SDebugCounters.c)
    #define I2S_DEBUG_PORT_COUNTER(p, c)  (p->I2SDebugCounters.c)

    #else

    #define I2S_DEBUG_INC_COUNTER(c)
    #define I2S_DEBUG_COUNTER(c)
    #define I2S_DEBUG_PORT_COUNTER(p, c)

    #endif // def USE_I2S_DEBUG_COUNTERS

public:
    c_OutputI2S ();
    virtual ~c_OutputI2S ();

    void        Begin               ();
    void        RegisterSlotDevice  (OutputI2SChannelConfig_t config, I2S_Item_t & DataBit, I2S_Item_t & DataBitMask);
    void        RemoveSlotDevice    (uint32_t I2SChannelId);
    void        GetStatus           (ArduinoJson::JsonObject& jsonStatus);
    void        GetDriverName       (String &value)  { value = F("I2S"); }
    uint32_t    GetNumTimeSlicesForTargetTimeNS    (uint32_t BitTimeInNanoSec);
    void        EnableOutput        (uint32_t I2SChannelId, bool NewState);
    void        SetGpio             (uint32_t I2SChannelId, gpio_num_t NewGpio);
    void        ISR_Handler         (void * _TransmitDmaBuffer);

}; // c_OutputI2S

#endif // def #ifdef SUPPORT_I2S
