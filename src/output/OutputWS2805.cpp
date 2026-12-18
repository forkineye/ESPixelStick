/*
* OutputWS2805.cpp - WS2805 driver code for ESPixelStick UART
*
* Project: ESPixelStick - An ESP8266 / ESP32 and E1.31 based pixel driver
* Copyright (c) 2015, 2027 Shelby Merrick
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
#include "output/OutputWS2805.hpp"
#if defined(SUPPORT_OutputProtocol_WS2805)

//----------------------------------------------------------------------------
c_OutputWS2805::c_OutputWS2805 (OM_OutputPortDefinition_t & OutputPortDefinition,
                                c_OutputMgr::e_OutputProtocolType outputType) :
    c_OutputPixel (OutputPortDefinition, outputType, String (F("rgbcc")))
{
    // DEBUG_START;

    InterFrameGapInMicroSec = WS2805_PIXEL_IDLE_TIME_US;

    // DEBUG_END;
} // c_OutputWS2805

//----------------------------------------------------------------------------
c_OutputWS2805::~c_OutputWS2805 ()
{
    // DEBUG_START;

    // DEBUG_END;
} // ~c_OutputWS2805

//----------------------------------------------------------------------------
void c_OutputWS2805::Begin ()
{
    // DEBUG_START;

    c_OutputPixel::Begin ();
    HasBeenInitialized = true;

    // DEBUG_END;
} // Begin

//----------------------------------------------------------------------------
void c_OutputWS2805::GetConfig (ArduinoJson::JsonObject& jsonConfig)
{
    // DEBUG_START;

    c_OutputPixel::GetConfig (jsonConfig);

    // DEBUG_END;
} // GetConfig

//----------------------------------------------------------------------------
void c_OutputWS2805::GetStatus (ArduinoJson::JsonObject& jsonStatus)
{
    // // DEBUG_START;
    c_OutputPixel::GetStatus (jsonStatus);

    // jsonStatus["canRefresh"] = canRefresh();
    // // DEBUG_END;
} // GetStatus

//----------------------------------------------------------------------------
/* Process the config
*
*   needs
*       reference to string to process
*   returns
*       true - config has been accepted
*       false - Config rejected. Using defaults for invalid settings
*/
bool c_OutputWS2805::SetConfig (ArduinoJson::JsonObject& jsonConfig)
{
    // DEBUG_START;

    bool response = c_OutputPixel::SetConfig (jsonConfig);

    // Calculate our refresh time
    
    // DEBUG_V(String("   WS2805_PIXEL_DATA_RATE: ") + String(WS2805_PIXEL_DATA_RATE));
    // DEBUG_V(String("WS2805_PIXEL_NS_BIT_TOTAL: ") + String(WS2805_PIXEL_NS_BIT_TOTAL));
    SetFrameDurration(float(WS2805_PIXEL_NS_BIT_TOTAL) / float(NanoSecondsInAMicroSecond));

    // DEBUG_END;
    return response;

} // SetConfig
#endif // defined(SUPPORT_OutputProtocol_WS2805)
