#include "OrderItem.h"
#include <stdexcept>

OrderItem::OrderItem(const Product& product, int quantity)
    : productId_(product.Id()),
      productName_(product.Name()),
      unitPrice_(product.GetPrice()),
      unitWeightGrams_(product.GetWeight().Grams()),
      quantity_(quantity) {
    if (quantity <= 0) {
        throw std::invalid_argument("Ordered quantity must be positive");
    }
}

int OrderItem::ProductId() const {
    return productId_;
}

const std::string& OrderItem::ProductName() const {
    return productName_;
}

const Price& OrderItem::UnitPrice() const {
    return unitPrice_;
}

std::int64_t OrderItem::UnitWeightGrams() const {
    return unitWeightGrams_;
}

int OrderItem::Quantity() const {
    return quantity_;
}

Price OrderItem::LinePrice() const {
    return unitPrice_.Times(quantity_);
}

std::int64_t OrderItem::LineWeightGrams() const {
    return unitWeightGrams_ * quantity_;
}

void OrderItem::IncreaseQuantity(int extra) {
    if (extra <= 0) {
        throw std::invalid_argument("Quantity increase must be positive");
    }
    quantity_ += extra;
}
