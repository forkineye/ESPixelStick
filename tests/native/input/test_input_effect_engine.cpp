#include "input_file_test.hpp"

void testInputEffectEngine()
{
    const std::string header = readInputProjectFile("include/input/InputEffectEngine.hpp");
    const std::string source = readInputProjectFile("src/input/InputEffectEngine.cpp");
    TEST_ASSERT_TRUE(inputFileContainsAll(header, {"class c_InputEffectEngine", "setEffect", "setBrightness", "setSpeed", "setDelay", "setColor", "SetConfig", "GetConfig"}));
    TEST_ASSERT_TRUE(inputFileContainsAll(source, {"c_InputEffectEngine::Begin", "c_InputEffectEngine::Process", "c_InputEffectEngine::ProcessButtonActions", "c_InputEffectEngine::SetConfig", "c_InputEffectEngine::effectSolidColor", "c_InputEffectEngine::effectChase", "c_InputEffectEngine::effectRainbow", "c_InputEffectEngine::effectBlink", "c_InputEffectEngine::rgb2hsv", "c_InputEffectEngine::hsv2rgb"}));
}

int main() { UNITY_BEGIN(); RUN_TEST(testInputEffectEngine); return UNITY_END(); }
