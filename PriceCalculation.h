#pragma once
#include <string>
#include <vector>
#include "Price.h"

struct PriceCalculation {
    Price itemsTotal;
    Price discount;
    Price deliveryCost;
    Price cashback;
    std::vector<std::string> gifts;

    Price GoodsAfterDiscount() const;
    Price ToPay() const;
};
