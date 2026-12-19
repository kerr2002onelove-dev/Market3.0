#pragma once
#include <cstddef>
#include <string>
#include <vector>

class MessageSink {
public:
    virtual ~MessageSink();
    virtual void Write(const std::string& message) = 0;
};

class MemorySink : public MessageSink {
public:
    void Write(const std::string& message) override;
    std::size_t Count() const;
    const std::string& At(std::size_t index) const;
    void Clear();

private:
    std::vector<std::string> messages_;
};
