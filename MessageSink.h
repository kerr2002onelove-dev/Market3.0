#pragma once
#include <cstddef>
#include <string>
#include <vector>

// Простой приёмник сообщений (журнал). Через него DeliveryProxy записывает события.
class MessageSink {
public:
    virtual ~MessageSink();
    virtual void Write(const std::string& message) = 0;
};

// Приёмник, который хранит сообщения в памяти (удобно для демонстрации и проверок)
class MemorySink : public MessageSink {
public:
    void Write(const std::string& message) override;
    std::size_t Count() const;
    const std::string& At(std::size_t index) const;   // std::out_of_range при неверном индексе
    void Clear();

private:
    std::vector<std::string> messages_;
};
