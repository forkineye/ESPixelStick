#pragma once

#include <cstdint>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace TestMocks
{
inline uint32_t msCounter;
inline bool rebootRequested;
inline uint32_t rebootDelay;
inline std::string rebootReason;

inline uint32_t millis()
{
    return msCounter;
}

inline void advanceMillis(uint32_t milliseconds)
{
    msCounter += milliseconds;
}

inline void requestReboot(const std::string& reason, uint32_t delay)
{
    rebootRequested = true;
    rebootReason = reason;
    rebootDelay = delay;
}

inline void reset()
{
    msCounter = 0;
    rebootRequested = false;
    rebootDelay = 0;
    rebootReason.clear();
}

struct CallRecord
{
    std::string function;
    std::vector<std::string> arguments;
};

inline std::vector<CallRecord>& callJournal()
{
    static std::vector<CallRecord> calls;
    return calls;
}

inline void clearCallJournal()
{
    callJournal().clear();
}

inline void recordCall(const std::string& function,
                       const std::vector<std::string>& arguments = {})
{
    callJournal().push_back({function, arguments});
}

class MockBuffer
{
public:
    void clear(uint8_t* buffer, uint32_t size)
    {
        std::memset(buffer, 0, size);
    }

    void write(uint8_t* destination, const uint8_t* source, uint32_t size)
    {
        std::memcpy(destination, source, size);
    }
};

class MockJson
{
public:
    bool contains(const std::string& key) const
    {
        return values.find(key) != values.end();
    }

    void set(const std::string& key, const std::string& value)
    {
        values[key] = value;
    }

    std::string get(const std::string& key) const
    {
        const auto found = values.find(key);
        return found == values.end() ? std::string() : found->second;
    }

private:
    std::unordered_map<std::string, std::string> values;
};
} // namespace TestMocks
