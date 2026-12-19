#pragma once
#include <string>
#include <vector>
#include "Price.h"

// "Черновик" расчёта заказа. Заказ каждый раз строит его заново с нуля,
// а потом по очереди пропускает через акции. Поэтому повторный пересчёт
// даёт тот же результат и ничего не начисляется дважды.
struct PriceCalculation {
    Price itemsTotal;                 // сумма строк заказа до акций
    Price discount;                   // суммарная скидка на товары
    Price deliveryCost;               // стоимость доставки (после акций)
    Price cashback;                   // бонусы: отдельное начисление, оплату НЕ уменьшает
    std::vector<std::string> gifts;   // подарки

    Price GoodsAfterDiscount() const;  // itemsTotal - discount
    Price ToPay() const;               // GoodsAfterDiscount + deliveryCost
};
