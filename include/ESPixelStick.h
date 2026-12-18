#pragma once
/*
* ESPixelStick.h
*
* Project: ESPixelStick - An ESP8266 / ESP32 and E1.31 based pixel driver
* Copyright (c) 2016, 2025 Shelby Merrick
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

#include <Arduino.h>

#if defined(ARDUINO_ARCH_ESP8266)
#	include <ESP8266WiFi.h>
#	include <ESPAsyncTCP.h>
#	include <ESPAsyncUDP.h>
#elif defined(ARDUINO_ARCH_ESP32)
#   include <AsyncTCP.h>
#   include <AsyncUDP.h>
#   include <WiFi.h>
#   include "esp_heap_caps.h"
#else
#	error "Unsupported CPU type"
#endif

// Most targets have a WiFi radio. Boards that do not (e.g. the ESP32-P4, which
// has no native radio) define WIFI_NOT_SUPPORTED and build Ethernet-only.
#ifndef WIFI_NOT_SUPPORTED
#   define SUPPORT_WIFI
#endif // ndef WIFI_NOT_SUPPORTED

#ifdef BOARD_HAS_PSRAM
#   error "PSRAM is not supported by ESPixelStick"
#endif // def BOARD_HAS_PSRAM

#define ARDUINOJSON_USE_LONG_LONG 1
#define ARDUINOJSON_DEFAULT_NESTING_LIMIT 15

#include <Ticker.h>
#include <ArduinoJson.h>
#ifdef ARDUINO_ARCH_ESP8266
#   include <coredecls.h> // can_yield()
#endif // def ARDUINO_ARCH_ESP8266

#include "memdebug.h"
#include "ConstNames.hpp"
#include "GPIO_Defs.hpp"
#include "FastTimer.hpp"

#ifdef ARDUINO_ARCH_ESP8266
#define DRAM_ATTR
#endif // def ARDUINO_ARCH_ESP8266

#define LOG_PORT        Serial  ///< Serial port for console logging
#define CLIENT_TIMEOUT  15      ///< In station/client mode try to connection for 15 seconds
#define AP_TIMEOUT      120     ///< In AP mode, wait 120 seconds for a connection or reboot

#define MilliSecondsInASecond       1000
#define MicroSecondsInAmilliSecond  1000
#define MicroSecondsInASecond       (MicroSecondsInAmilliSecond * MilliSecondsInASecond)
#define NanoSecondsInAMicroSecond   1000
#define NanoSecondsInASecond        (MicroSecondsInASecond * NanoSecondsInAMicroSecond)
#define NanoSecondsInAMilliSecond   (NanoSecondsInAMicroSecond * MicroSecondsInAmilliSecond)

#define CPU_ClockTimeNS             ((1.0 / float(F_CPU)) * float(NanoSecondsInASecond))

// Macro strings
#define STRINGIFY(X) #X
#define STRING(X) STRINGIFY(X)

extern void RequestReboot(String & Reason, uint32_t LoopDelay, bool SkipDisable = false);
extern bool RebootInProgress();
extern void DelayReboot(uint32_t MinDelay);

/// Core configuration structure
struct config_t
{
    // Device
    char        id[65];
    uint32_t    BlankDelay = uint32_t(5);
};

String  serializeCore          (bool pretty = false);
void    deserializeCoreHandler (JsonDocument& jsonDoc);
bool    deserializeCore        (JsonObject & json);
bool    dsDevice               (JsonObject & json);
bool    dsNetwork              (JsonObject & json);

struct __attribute__((packed)) ConstConfig_t
{
    const char key[32];
    const char Version[32];
    const char BuildDate[32];
    const char BuildCommit[16];   ///< commit the image was built from (8 hex digits, -dirty when the tree had changes), empty when the build did not know
    const char ConfigFileName[32];
    const uint8_t CurrentConfigVersion;
};

extern ConstConfig_t ConstConfig;

extern  bool IsBooting;
extern  bool ResetWiFi;
extern  void FeedWDT ();

// Use this instead of delay() in code that the SDK runs outside of loop(): UDP, web and timer callbacks.
// On the ESP8266, delay() cannot wait there and it corrupts the SDK timer list when loop() is in delay()
// at the same time. This only waits when called from the loop() context.
inline void SafeDelay (uint32_t ms)
{
#ifdef ARDUINO_ARCH_ESP8266
    if (!can_yield ()) { return; }
#endif // def ARDUINO_ARCH_ESP8266
    delay (ms);
} // SafeDelay
extern  uint32_t DiscardedRxData;

extern void PrettyPrint (JsonObject& jsonStuff, String Name);
extern void PrettyPrint (JsonArray& jsonStuff, String Name);
extern void PrettyPrint(JsonDocument &jsonStuff, String Name);

void inline SafeStrncpy(char* dest, const char* src, uint destSize)
{
    memset(dest, 0x00, destSize);
    size_t cpyLen = min(destSize-1, strlen(src));
    memcpy(dest, src, cpyLen);
} // SafeStrncpy

template <typename T, typename N>
bool setFromJSON (T& OutValue, JsonObject & Json, N Name)
{
    bool HasBeenModified = false;

    if (Json[(char*)Name].template is<T>())
    {
        T temp = Json[(char*)Name];
        if (temp != OutValue)
        {
            OutValue = temp;
            HasBeenModified = true;
        }
    }
    else
    {
        // Only the field name: the record can hold credentials and must not reach the log.
        DEBUG_V(String("Could not find field '") + Name + "' in the json record");
    }

    return HasBeenModified;
};

template <typename N, size_t S>
bool setFromJSON (char (&OutValue)[S], JsonObject & Json, N Name)
{
    bool HasBeenModified = false;

    if (Json[(char*)Name].template is<String>())
    {
        String temp = Json[(char*)Name];
        if (!temp.equals(String(OutValue)))
        {
            SafeStrncpy(OutValue, temp.c_str(), S);
            HasBeenModified = true;
        }
    }
    else
    {
        // Only the field name: the record can hold credentials and must not reach the log.
        DEBUG_V(String("Could not find field '") + Name + "' in the json record");
    }

    return HasBeenModified;
};

template <typename T, typename N>
bool setFromJSON (T& OutValue, JsonVariant & Json, N Name)
{
    bool HasBeenModified = false;

    if (Json[(char*)Name].template is<T>())
    {
        T temp = Json[(char*)Name];
        if (temp != OutValue)
        {
            OutValue = temp;
            HasBeenModified = true;
        }
    }
    else
    {
        // Only the field name: the record can hold credentials and must not reach the log.
        DEBUG_V(String("Could not find field '") + Name + "' in the json record");
    }

    return HasBeenModified;
};

#if defined(ARDUINO_ARCH_ESP8266)
#   define JsonWrite(j, n, v)  (j)[String(n)] = (v)
void inline ResetGpio(const gpio_num_t pinId)
{
    if(gpio_num_t(33) > pinId)
    {
        pinMode(pinId, INPUT);
    }
}
#else // defined(ARDUINO_ARCH_ESP32)
#   define JsonWrite(j, n, v)  (j)[(char*)(n)] = (v)
void inline ResetGpio(const gpio_num_t pinId)
{
    if(GPIO_IS_VALID_OUTPUT_GPIO(pinId))
    {
        pinMatrixOutDetach(pinId, false, false);
        gpio_reset_pin(pinId);
        pinMode(pinId, INPUT);
    }
    // else
    // {
    //     DEBUG_V("GPIO Is not a valid output");
    // }
}
#endif

extern bool ConsoleUartIsActive;
#define logcon(msg) \
{ \
    String DN; \
    GetDriverName (DN); \
    extern void _logcon (String & DriverName, String Message); \
    _logcon (DN, msg); \
}

extern config_t config;
extern bool ConfigSaveNeeded;

#define LOAD_CONFIG_DELAY 4
// #define DEBUG_GPIO gpio_num_t::GPIO_NUM_25
// #define DEBUG_GPIO1 gpio_num_t::GPIO_NUM_14
