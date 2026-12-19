#pragma once
#include <cstdint>

// Масса ОДНОЙ единицы товара в граммах. Никогда не отрицательная.
class Weight {
public:
    // Если grams меньше нуля, бросает std::invalid_argument.
    explicit Weight(std::int64_t grams = 0);

    std::int64_t Grams() const;

private:
    std::int64_t grams_;
};
