#include "Quantity.h"
#include <stdexcept>

Quantity::Quantity(int value) : value_(0) {
    if (value < 0) {
        throw std::invalid_argument("Quantity must not be negative");
    }
    value_ = value;
}

int Quantity::Value() const {
    return value_;
}

void Quantity::Change(int delta) {
    // Сначала считаем новое значение отдельно и проверяем его,
    // и только потом записываем в поле.
    long long newValue = static_cast<long long>(value_) + delta;
    if (newValue < 0) {
        throw std::invalid_argument("Not enough items: quantity would become negative");
    }
    value_ = static_cast<int>(newValue);
}
