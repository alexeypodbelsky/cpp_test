#include <config_data.h>
#include <cstdint>
#include <memory>

class Config {
public:
    Config(const std::atomic<std::shared_ptr<const ConfigData>> &configData) : configData_{configData} {}

    uint32_t logLevel() const;

private:
    const std::atomic<std::shared_ptr<const ConfigData>> &configData_;
};