#include "PriceCalculation.h"

Price PriceCalculation::GoodsAfterDiscount() const {
    return itemsTotal.Minus(discount);
}

Price PriceCalculation::ToPay() const {
    return GoodsAfterDiscount().Plus(deliveryCost);
}
