#include <atomic>
#include <chrono>
#include <config.h>
#include <iostream>
#include <memory>
#include <print>
#include <string_view>
#include <system_error>
#include <thread>

class ConfigManager {
public:
    ConfigManager(std::string_view configPath, std::chrono::milliseconds reloadInterval);

    // При вызове деструктора этого класса нужно выставить `isActive_` в `false`,
    // чтобы поток `mainRoutine_` также завершил свою работу
    ~ConfigManager() { isActive_ = false; }

    // Запрещаем копирование и перемещение
    ConfigManager(const ConfigManager &) = delete;
    ConfigManager &operator=(const ConfigManager &) = delete;
    ConfigManager(ConfigManager &&) = delete;
    ConfigManager &operator=(ConfigManager &&) = delete;

    // При создании объекта класса `Config` просто передаём ему ссылку на указатель `configData_`
    Config get() const { return Config{configData_}; }

private:
    void MainRoutine() {
        while (isActive_) {
            // Читаем содержимое файла
            auto newConfigRaw = Read();

            // Если содержимое отличается от прочитанного в последний раз, запускаем процесс обновления
            if (newConfigRaw != currentConfigRaw_) {
                currentConfigRaw_ = newConfigRaw;

                // Преобразовываем прочитанные данные в структуру `ConfigData` и записываем в переменную `configData`
                auto [configData, err] = Parse(currentConfigRaw_);
                if (err != std::errc()) {
                    std::print(std::cerr, "\n\t> Error: failed to update configuration due to file parsing error\n");
                    continue;
                }
                std::print("\n\t> Configuration will be Updated\n");

                // Обновляем данные
                configData_.store(std::make_shared<const ConfigData>(configData));
            }

            // Ставим выполнение на паузу на `reloadInterval_` миллисекунд перед следующей попыткой обновить данные
            std::this_thread::sleep_for(reloadInterval_);
        }
    }

    std::string Read() const { /**/ }

    std::tuple<ConfigData, std::errc> Parse(std::string_view str) const { /**/ }

    const std::string configPath_;                               // Путь до файла с параметрами
    const std::chrono::milliseconds reloadInterval_;             // Интервал обновления данных из файла
    std::atomic<std::shared_ptr<const ConfigData>> configData_;  // Указатель, хранящий актуальную конфигурацию
    std::string currentConfigRaw_;                               // Содержимое прочитанного файла
    std::jthread mainRoutine_;          // Поток, в котором будет происходить чтение из файла и обновление параметров
    std::atomic_bool isActive_ = true;  // Поток работает, пока эта переменная выставлена в `true`
};