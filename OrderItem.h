#pragma once
#include <cstdint>
#include <string>
#include "Price.h"
#include "Product.h"

class OrderItem {
public:
    OrderItem(const Product& product, int quantity);

    int ProductId() const;
    const std::string& ProductName() const;
    const Price& UnitPrice() const;
    std::int64_t UnitWeightGrams() const;
    int Quantity() const;

    Price LinePrice() const;
    std::int64_t LineWeightGrams() const;

    void IncreaseQuantity(int extra);

private:
    int productId_;
    std::string productName_;
    Price unitPrice_;
    std::int64_t unitWeightGrams_;
    int quantity_;
};
