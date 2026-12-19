#pragma once
#include <cstdint>

class Weight {
public:
    explicit Weight(std::int64_t grams = 0);

    std::int64_t Grams() const;

private:
    std::int64_t grams_;
};
