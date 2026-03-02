#include <cstdint>

class ConfigData {
public:
    ConfigData(uint32_t logLevel);

    ConfigData(ConfigData &&) noexcept = default;
    ConfigData &operator=(ConfigData &&) noexcept = default;
    ~ConfigData() = default;

    // Запрещаем копирование
    ConfigData(const ConfigData &) noexcept = delete;
    ConfigData &operator=(const ConfigData &) noexcept = delete;

    uint32_t logLevel() const;

private:
    uint32_t logLevel_;
};