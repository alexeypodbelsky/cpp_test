#include <config_data.h>
#include <cstdint>

ConfigData::ConfigData(uint32_t logLevel) : logLevel_(logLevel) {}

uint32_t ConfigData::logLevel() const { return logLevel_; }