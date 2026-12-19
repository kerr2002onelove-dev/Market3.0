#include "MessageSink.h"
#include <stdexcept>

MessageSink::~MessageSink() {
}

void MemorySink::Write(const std::string& message) {
    messages_.push_back(message);
}

std::size_t MemorySink::Count() const {
    return messages_.size();
}

const std::string& MemorySink::At(std::size_t index) const {
    if (index >= messages_.size()) {
        throw std::out_of_range("Message index is out of range");
    }
    return messages_[index];
}

void MemorySink::Clear() {
    messages_.clear();
}
