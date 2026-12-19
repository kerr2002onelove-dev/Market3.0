#include "Price.h"
#include <stdexcept>

Price::Price() : kopecks_(0) {
}

Price::Price(std::int64_t kopecks) : kopecks_(kopecks) {
}

Price Price::FromKopecks(std::int64_t kopecks) {
    if (kopecks < 0) {
        throw std::invalid_argument("Price must not be negative");
    }
    return Price(kopecks);
}

std::int64_t Price::Kopecks() const {
    return kopecks_;
}

std::string Price::ToString() const {
    std::int64_t rubles = kopecks_ / 100;
    std::int64_t kop = kopecks_ % 100;

    std::string result = std::to_string(rubles) + ".";
    if (kop < 10) {
        result += "0";
    }
    result += std::to_string(kop) + " RUB";
    return result;
}

Price Price::Plus(const Price& other) const {
    return Price(kopecks_ + other.kopecks_);
}

Price Price::Minus(const Price& other) const {
    if (other.kopecks_ > kopecks_) {
        throw std::invalid_argument("Result of price subtraction would be negative");
    }
    return Price(kopecks_ - other.kopecks_);
}

Price Price::Times(int count) const {
    if (count < 0) {
        throw std::invalid_argument("Count must not be negative");
    }
    return Price(kopecks_ * count);
}

Price Price::Percent(int percent) const {
    if (percent < 0 || percent > 100) {
        throw std::invalid_argument("Percent must be between 0 and 100");
    }
    // +50 нужно, чтобы округлять половину копейки вверх
    return Price((kopecks_ * percent + 50) / 100);
}
