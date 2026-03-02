#include <config.h>

uint32_t Config::logLevel() const { return configData_.load()->logLevel(); }
