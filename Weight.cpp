#include "Weight.h"
#include <stdexcept>

Weight::Weight(std::int64_t grams) : grams_(0) {
    if (grams < 0) {
        throw std::invalid_argument("Weight must not be negative");
    }
    grams_ = grams;
}

std::int64_t Weight::Grams() const {
    return grams_;
}
