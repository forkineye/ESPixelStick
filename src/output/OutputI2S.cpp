/*
* OutputI2S.cpp - driver code for ESPixelStick I2S Channel
*
* Project: ESPixelStick - An ESP8266 / ESP32 and E1.31 based pixel driver
* Copyright (c) 2026, 2026 Shelby Merrick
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
#include "ESPixelStick.h"
#if defined (SUPPORT_I2S)

#include "output/OutputI2S.hpp"
#include "driver/gpio.h"
#include "esp_attr.h"

//----------------------------------------------------------------------------
// array of transmit buffers that get chained into a ring
static c_OutputI2S::TransmitDmaBuffer_t TransmitDmaBuffers[I2S_NumSendBuffers] DRAM_ATTR __attribute__ ( (aligned (4)));

//----------------------------------------------------------------------------
static void IRAM_ATTR IRQ_Handler (void * arg, void * buffer)
{
    static_cast<c_OutputI2S*> (arg)->ISR_Handler (buffer);
} // IRQ_Handler

//----------------------------------------------------------------------------
void IRAM_ATTR c_OutputI2S::ISR_Handler (void * _TransmitDmaBuffer)
{
    I2S_DEBUG_INC_COUNTER (ISR_handlerI);

    TransmitDmaBuffer_t * TransmitDmaBuffer = (TransmitDmaBuffer_t*)_TransmitDmaBuffer;

    #ifdef USE_I2S_DEBUG_COUNTERS
    // show we have used the buffer
    TransmitDmaBuffer->UsageCounter++;
    #endif // def USE_I2S_DEBUG_COUNTERS

    I2S_DEBUG_INC_COUNTER (ISR_handlerII);

    // reset the buffer management fields
    TransmitDmaBuffer->header.length = TransmitDmaBuffer->header.size;
    TransmitDmaBuffer->header.offset = 0; // Always start at the begining of the buffer
    
    uint32_t numSlices = TransmitDmaBuffer->header.size;
    memset(TransmitDmaBuffer->data, DefaultIntensitySliceData, numSlices);

    // does the current port still have data to send?
    if (false == pCurrentPort->HasDataToSend)
    {
        I2S_DEBUG_INC_COUNTER (ISR_handlerIII);
        pCurrentPort->HasDataToSend = ISR_MoveToNextPort ();
    }
    I2S_DEBUG_INC_COUNTER (ISR_handlerIV);

    if (true == pCurrentPort->HasDataToSend)
    {
        I2S_DEBUG_INC_COUNTER (ISR_handlerV);

        // fill in the data
        pCurrentPort->IsRunning = true;
        pCurrentPort->HasDataToSend = pCurrentPort->GetNextIntensityBitSlices (pCurrentPort->arg, (I2S_Item_t *) (TransmitDmaBuffer->header.buf), numSlices, DefaultIntensitySliceData);
        pCurrentPort->IsRunning = false;
    }
    I2S_DEBUG_INC_COUNTER (ISR_handlerVI);

    // hand the buffer back to the dma engine
    TransmitDmaBuffer->header.eof = true; // cause an end of buffer interrupt
    TransmitDmaBuffer->header.owner = I2sParallelDmaBufferOwnerDMA;

} // ISR_Handler

//----------------------------------------------------------------------------
bool IRAM_ATTR c_OutputI2S::ISR_MoveToNextPort ()
{
    bool FoundDataToSend = false;

    I2S_DEBUG_INC_COUNTER (ISR_MoveToNextPortI);

    for (int PortId = 0; PortId < I2S_MAX_NUM_PORTS; ++PortId)
    {
        I2S_DEBUG_INC_COUNTER (ISR_MoveToNextPortII);

        // next port
        pCurrentPort = pCurrentPort->NextPort;
        
        I2S_DEBUG_INC_COUNTER (ISR_MoveToNextPortIV);

        // did we find a port to output?
        if (true == pCurrentPort->IsEnabled)
        {
            I2S_DEBUG_INC_COUNTER (ISR_MoveToNextPortVI);

            // output this port
            pCurrentPort->IsRunning = true;
            // frame can refuse to send data
            FoundDataToSend = pCurrentPort->StartNewFrame (pCurrentPort->arg);
            pCurrentPort->IsRunning = false;

            #ifdef USE_I2S_DEBUG_COUNTERS
            pCurrentPort->I2SDebugCounters.ISR_MoveToNextPortHasDataToSend = FoundDataToSend;
            #endif // def USE_I2S_DEBUG_COUNTERS
            if(FoundDataToSend)
            {
                I2S_DEBUG_INC_COUNTER (ISR_MoveToNextPortVII);
                break;
            }
        }
        // try the next port

        I2S_DEBUG_INC_COUNTER (ISR_MoveToNextPortVIII);
    } // for (int PortId = 0; PortId < I2S_MAX_NUM_PORTS; ++PortId)

    return FoundDataToSend;

} // ISR_MoveToNextPort

//----------------------------------------------------------------------------
c_OutputI2S::c_OutputI2S ()
{
    // DEBUG_START;

    #ifdef USE_I2S_DEBUG_COUNTERS
    // clear the stats buffer
    memset(&I2SDebugCounters, 0, sizeof(I2SDebugCounters));
    #endif // def USE_I2S_DEBUG_COUNTERS

    int id = 0;
    for (auto & CurrentChannel : OutputI2SSlotConfigs)
    {
        CurrentChannel.I2SChannelId = id++;
        CurrentChannel.DataPin = gpio_num_t (I2S_PIN_NO_CHANGE);
        CurrentChannel.arg = nullptr;
        CurrentChannel.GetNextIntensityBitSlices = nullptr;
        CurrentChannel.StartNewFrame = nullptr;
        CurrentChannel.IdleLevelIsHigh = false;
        CurrentChannel.IsEnabled = false;
        CurrentChannel.IsRunning = false;
        CurrentChannel.HasDataToSend = false;
        CurrentChannel.NextPort = &OutputI2SSlotConfigs[id]; // ID has already been incremented

        #ifdef USE_I2S_DEBUG_COUNTERS
        // clear the stats buffer
        memset(&CurrentChannel.I2SDebugCounters, 0, sizeof(CurrentChannel.I2SDebugCounters));
        #endif // def USE_I2S_DEBUG_COUNTERS
    } // for (auto & CurrentChannel : OutputI2SSlotConfigs)

    OutputI2SSlotConfigs[I2S_MAX_NUM_PORTS - 1].NextPort = &OutputI2SSlotConfigs[0]; // Link last port to the first port
    OutputI2SSlotConfigs[I2S_MAX_NUM_PORTS].NextPort = &OutputI2SSlotConfigs[0]; // Link the extra port to the first port

    pCurrentPort = &OutputI2SSlotConfigs[I2S_MAX_NUM_PORTS]; // point at the extra port

    uint BufferId = 0;
    for (auto &CurrentDmaBuffer : TransmitDmaBuffers)
    {
        #ifdef USE_I2S_DEBUG_COUNTERS
        CurrentDmaBuffer.id = BufferId;
        CurrentDmaBuffer.UsageCounter = 0;
        #endif // def USE_I2S_DEBUG_COUNTERS
        CurrentDmaBuffer.header.size = sizeof (CurrentDmaBuffer.data);
        CurrentDmaBuffer.header.length = sizeof (CurrentDmaBuffer.data);
        CurrentDmaBuffer.header.offset = 0; // Always start to the begining of the buffer
        CurrentDmaBuffer.header.sosf = false;
        CurrentDmaBuffer.header.eof = true; // cause an end of buffer interrupt
        CurrentDmaBuffer.header.buf = (uint8_t*)&CurrentDmaBuffer.data[0];
        CurrentDmaBuffer.header.qe.stqe_next = & (TransmitDmaBuffers[BufferId + 1].header);
        CurrentDmaBuffer.header.owner = I2sParallelDmaBufferOwnerCPU;

        // clear the data space
        memset (CurrentDmaBuffer.data, 0x00, sizeof(CurrentDmaBuffer.data));

        // next buffer ID
        ++BufferId;
    }

    // link last buffer to the first buffer
    TransmitDmaBuffers[I2S_NumSendBuffers-1].header.qe.stqe_next = & (TransmitDmaBuffers[0].header);

    // DEBUG_END;
} // c_OutputI2S

//----------------------------------------------------------------------------
c_OutputI2S::~c_OutputI2S ()
{
    // DEBUG_START;

    // DEBUG_END;
} // ~c_OutputI2S

//----------------------------------------------------------------------------
void c_OutputI2S::Begin ()
{
    // DEBUG_START;

    do // once
    {
        // 1. Configure the core I2S settings
        i2s_parallel_config_t i2s_config;
            i2s_config.port = i2s_port_t::I2S_NUM_1;
            i2s_config.gpio_clk = I2S_PIN_NO_CHANGE;
            i2s_config.sample_width = i2s_parallel_sample_width_t::I2S_PARALLEL_WIDTH_8;
            i2s_config.sample_rate = 800000 * 4; // 800khz divided into 4 time slices
            i2s_config.invert_clk = false;
            i2s_config.irq_hndlr = IRQ_Handler;
            i2s_config.arg1 = this;
            memset (i2s_config.gpios_bus, I2S_PIN_NO_CHANGE, sizeof (i2s_config.gpios_bus));
    
        // DEBUG_V (String ("Install driver onto I2S Port ") + String (I2S_DeviceID));
        if (ESP_OK != i2sParallel.driver_install (i2s_config))
        {
            String FailReason = (F ("Failed to install I2S driver"));
            RequestReboot (FailReason, 10000, true);
            break;
        }
        // DEBUG_V ();
    
        // start the outputs
        if (ESP_OK != i2sParallel.send_dma (& (TransmitDmaBuffers[0].header)))
        {
            logcon (F ("Could not start the I2S DMA channel"));
        }
    
        // DEBUG_V ();

    } while (false);

    // DEBUG_END;

} // Begin

//----------------------------------------------------------------------------
void c_OutputI2S::GetStatus (ArduinoJson::JsonObject& jsonStatus)
{
    // // DEBUG_START;

    #ifdef USE_I2S_DEBUG_COUNTERS
    JsonObject debugStatus = jsonStatus["I2S Driver Debug"].to<JsonObject> ();

    debugStatus["ISR_handlerI"]             = I2S_DEBUG_COUNTER (ISR_handlerI);
    debugStatus["ISR_handlerII"]            = I2S_DEBUG_COUNTER (ISR_handlerII);
    debugStatus["ISR_handlerIII"]           = I2S_DEBUG_COUNTER (ISR_handlerIII);
    debugStatus["ISR_handlerIV"]            = I2S_DEBUG_COUNTER (ISR_handlerIV);
    debugStatus["ISR_handlerV"]             = I2S_DEBUG_COUNTER (ISR_handlerV);
    debugStatus["ISR_handlerVI"]            = I2S_DEBUG_COUNTER (ISR_handlerVI);
    debugStatus["ISR_MoveToNextPortI"]      = I2S_DEBUG_COUNTER (ISR_MoveToNextPortI);
    debugStatus["ISR_MoveToNextPortII"]     = I2S_DEBUG_COUNTER (ISR_MoveToNextPortII);
    debugStatus["ISR_MoveToNextPortIII"]    = I2S_DEBUG_COUNTER (ISR_MoveToNextPortIII);
    debugStatus["ISR_MoveToNextPortIV"]     = I2S_DEBUG_COUNTER (ISR_MoveToNextPortIV);
    debugStatus["ISR_MoveToNextPortV"]      = I2S_DEBUG_COUNTER (ISR_MoveToNextPortV);
    debugStatus["ISR_MoveToNextPortVI"]     = I2S_DEBUG_COUNTER (ISR_MoveToNextPortVI);
    debugStatus["ISR_MoveToNextPortVI"]     = I2S_DEBUG_COUNTER (ISR_MoveToNextPortVII);
    debugStatus["ISR_MoveToNextPortVI"]     = I2S_DEBUG_COUNTER (ISR_MoveToNextPortVIII);

    JsonArray ChannelStatusArray = debugStatus["ChannelData"].to<JsonArray> ();

    for (auto CurrentChannel : OutputI2SSlotConfigs)
    {
        JsonObject ChannelStatus = ChannelStatusArray.add<JsonObject> ();

        ChannelStatus["I2SChannelId"]                       = CurrentChannel.I2SChannelId;
        ChannelStatus["DataPin"]                            = CurrentChannel.DataPin;
        ChannelStatus["arg"]                                = String (uint32_t(CurrentChannel.arg), HEX);
        ChannelStatus["DataPin"]                            = CurrentChannel.DataPin;
        ChannelStatus["GetNextIntensityBitSlices"]          = String (uint32_t(CurrentChannel.GetNextIntensityBitSlices), HEX);
        ChannelStatus["StartNewFrame"]                      = String (uint32_t(CurrentChannel.StartNewFrame), HEX);
        ChannelStatus["SetDefaultDataValue"]                = String (uint32_t(CurrentChannel.SetDefaultDataValue), HEX);
        ChannelStatus["IdleLevelIsHigh"]                    = CurrentChannel.IdleLevelIsHigh;
        ChannelStatus["IsRunning"]                          = CurrentChannel.IsRunning;
        ChannelStatus["IsEnabled"]                          = CurrentChannel.IsEnabled;
        ChannelStatus["HasDataToSend"]                      = CurrentChannel.HasDataToSend;

        ChannelStatus["ISR_handlerI"]                       = CurrentChannel.I2SDebugCounters.ISR_handlerI;
        ChannelStatus["ISR_handlerII"]                      = CurrentChannel.I2SDebugCounters.ISR_handlerII;
        ChannelStatus["ISR_handlerIII"]                     = CurrentChannel.I2SDebugCounters.ISR_handlerIII;
        ChannelStatus["ISR_handlerIV"]                      = CurrentChannel.I2SDebugCounters.ISR_handlerIV;
        ChannelStatus["ISR_handlerV"]                       = CurrentChannel.I2SDebugCounters.ISR_handlerV;
        ChannelStatus["ISR_handlerVI"]                      = CurrentChannel.I2SDebugCounters.ISR_handlerVI;
        ChannelStatus["ISR_MoveToNextPortI"]                = CurrentChannel.I2SDebugCounters.ISR_MoveToNextPortI;
        ChannelStatus["ISR_MoveToNextPortII"]               = CurrentChannel.I2SDebugCounters.ISR_MoveToNextPortII;
        ChannelStatus["ISR_MoveToNextPortIII"]              = CurrentChannel.I2SDebugCounters.ISR_MoveToNextPortIII;
        ChannelStatus["ISR_MoveToNextPortIV"]               = CurrentChannel.I2SDebugCounters.ISR_MoveToNextPortIV;
        ChannelStatus["ISR_MoveToNextPortV"]                = CurrentChannel.I2SDebugCounters.ISR_MoveToNextPortV;
        ChannelStatus["ISR_MoveToNextPortVI"]               = CurrentChannel.I2SDebugCounters.ISR_MoveToNextPortVI;
        ChannelStatus["ISR_MoveToNextPortVII"]              = CurrentChannel.I2SDebugCounters.ISR_MoveToNextPortVII;
        ChannelStatus["ISR_MoveToNextPortVIII"]             = CurrentChannel.I2SDebugCounters.ISR_MoveToNextPortVIII;
        ChannelStatus["ISR_MoveToNextPortHasDataToSend"]    = CurrentChannel.I2SDebugCounters.ISR_MoveToNextPortHasDataToSend;
    }

    JsonArray BufferStatusArray = debugStatus["BufferData"].to<JsonArray> ();
    for (auto CurrentBuffer : TransmitDmaBuffers)
    {
        JsonObject BufferStatus = BufferStatusArray.add<JsonObject> ();

        BufferStatus["ID"]              = CurrentBuffer.id;
        BufferStatus["UsageCounter"]    = CurrentBuffer.UsageCounter;
    }

    #endif // def USE_I2S_DEBUG_COUNTERS
    // // DEBUG_END;
} // GetStatus

//----------------------------------------------------------------------------
void c_OutputI2S::RegisterSlotDevice (OutputI2SChannelConfig_t config, I2S_Item_t & DataBit, I2S_Item_t & DataBitMask)
{
    // DEBUG_START;

    do // once
    {
        if (config.I2SChannelId >= I2S_MAX_NUM_PORTS)
        {
            logcon (F ("Invalid I2S channel ID"));
            break;
        }

        if (nullptr == config.GetNextIntensityBitSlices)
        {
            logcon (F ("Invalid GetNextIntensityBit function pointer"));
            break;
        }

        if (nullptr == config.StartNewFrame)
        {
            logcon (F ("Invalid StartNewFrame function pointer"));
            break;
        }

        if (nullptr == config.SetDefaultDataValue)
        {
            logcon (F ("Invalid SetDefaultDataValue function pointer"));
            break;
        }

        auto & currentConfig = OutputI2SSlotConfigs[config.I2SChannelId];
        currentConfig.arg                          = config.arg;
        currentConfig.GetNextIntensityBitSlices    = config.GetNextIntensityBitSlices;
        currentConfig.StartNewFrame                = config.StartNewFrame;
        currentConfig.SetDefaultDataValue          = config.SetDefaultDataValue;
        currentConfig.IdleLevelIsHigh              = config.IdleLevelIsHigh;

        DataBit = 1 << config.I2SChannelId;
        DataBitMask = ~ (1 << config.I2SChannelId);
        // DEBUG_V (String ("DataBit: 0x") + String (*DataBit, HEX));
        SetGpio (config.I2SChannelId, config.DataPin);

        if (config.IdleLevelIsHigh)
        {
            DefaultIntensitySliceData |= DataBit;
        }
        else
        {
            DefaultIntensitySliceData &= DataBitMask;
        }
    
        // DEBUG_V ("notify the active channels that there is a new default output value");
        for (auto currentPort : OutputI2SSlotConfigs)
        {
            if (nullptr != currentPort.SetDefaultDataValue)
            {
                currentPort.SetDefaultDataValue (currentPort.arg, DefaultIntensitySliceData);
            }
        }
    } while (false);

    // DEBUG_END;
} // RegisterSlotDevice

//----------------------------------------------------------------------------
void c_OutputI2S::RemoveSlotDevice (uint32_t I2SChannelId)
{
    // DEBUG_START;

    do // once
    {
        if (I2SChannelId >= I2S_MAX_NUM_PORTS)
        {
            logcon (F ("Invalid I2S channel ID"));
            break;
        }

        // DEBUG_V (String ("I2SChannelId: ") + String (I2SChannelId));

        auto & currentConfig = OutputI2SSlotConfigs[I2SChannelId];

        // must be first
        currentConfig.IsEnabled = false;
        currentConfig.HasDataToSend = false;

        // delay 1 buffer time to give the current ISR time to swap channels
        delayMicroseconds(390);

        // wait for any current operation to complete. 
        // There is no other exit since a stuck ISR / this loop, MUST cause a WDT expiration.
        while(true == currentConfig.IsRunning) {delayMicroseconds(100);}

        currentConfig.arg = nullptr;
        currentConfig.GetNextIntensityBitSlices = nullptr;
        currentConfig.StartNewFrame = nullptr;
        currentConfig.SetDefaultDataValue = nullptr;
        currentConfig.HasDataToSend = false;

        SetGpio (I2SChannelId, gpio_num_t (I2S_PIN_NO_CHANGE));

    } while (false);

    // DEBUG_END;
} // RemoveSlotDevice

//----------------------------------------------------------------------------
void c_OutputI2S::SetGpio (uint32_t I2SChannelId, gpio_num_t NewGpio)
{
    // DEBUG_START;

    do // once
    {
        if (I2SChannelId >= I2S_MAX_NUM_PORTS)
        {
            logcon (F ("ERROR: Invalid I2S channel ID"));
            break;
        }

        // DEBUG_V (String ("I2SChannelId: ") + String (I2SChannelId));
        // DEBUG_V (String ("     NewGpio: ") + String (NewGpio));
        // DEBUG_V (String ("     DataPin: ") + String (OutputI2SSlotConfigs[I2SChannelId].DataPin));

        if (NewGpio == OutputI2SSlotConfigs[I2SChannelId].DataPin)
        {
            // DEBUG_V ("GPIO did not change. Ignore the request");
            break;
        }

        if (I2S_PIN_NO_CHANGE != OutputI2SSlotConfigs[I2SChannelId].DataPin)
        {
            // DEBUG_V ("release the old GPIO from the matrix");
            ResetGpio (OutputI2SSlotConfigs[I2SChannelId].DataPin);
        }

        // DEBUG_V ("attach the new GPIO");
        OutputI2SSlotConfigs[I2SChannelId].DataPin = NewGpio;
        i2sParallel.iomux_set_signal (NewGpio, I2S1O_DATA_OUT0_IDX + I2SChannelId);

    } while (false);

    // DEBUG_END;
} // SetGpio

//----------------------------------------------------------------------------
void c_OutputI2S::EnableOutput (uint32_t I2SChannelId, bool NewState)
{
    // DEBUG_START;

    // DEBUG_V (String ("I2SChannelId: ") + String (I2SChannelId));
    // DEBUG_V (String ("    NewState: ") + String (NewState));
    // DEBUG_V (String ("    OldState: ") + String (OutputI2SSlotConfigs[I2SChannelId].IsEnabled));
    if (OutputI2SSlotConfigs[I2SChannelId].IsEnabled != NewState)
    {
        OutputI2SSlotConfigs[I2SChannelId].IsEnabled = NewState;
    }

    // DEBUG_END;
} // SetOutputState

//----------------------------------------------------------------------------
uint32_t c_OutputI2S::GetNumTimeSlicesForTargetTimeNS (uint32_t TargetTimeInNanoSec)
{
    // DEBUG_START;

    uint32_t Result = 0;
    uint32_t I2S_TickTimeInNS = (uint32_t) (i2sParallel.get_clockNS ());

    if( 0 != I2S_TickTimeInNS)
    {
        // round up
        Result = (TargetTimeInNanoSec + I2S_TickTimeInNS - 1) / I2S_TickTimeInNS;
    }

    if (0 == Result) Result = 1;

    // DEBUG_V (String ("TargetTimeInNanoSec: ") + String (TargetTimeInNanoSec));
    // DEBUG_V (String ("   I2S_TickTimeInNS: ") + String (I2S_TickTimeInNS));
    // DEBUG_V (String ("             Result: ") + String (Result));
    
    // DEBUG_END;
    return Result;
}

#endif // defined (SUPPORT_I2S)
