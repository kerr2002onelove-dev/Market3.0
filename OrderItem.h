#pragma once
#include <cstdint>
#include <string>
#include "Price.h"
#include "Product.h"

// Строка заказа. Хранит СНИМОК товара на момент заказа (ID, название, цену, массу)
// и ЗАКАЗАННОЕ количество. Это не складской остаток и не ссылка на товар:
// смена цены в каталоге строку уже созданного заказа не меняет.
class OrderItem {
public:
    // quantity должно быть больше 0, иначе std::invalid_argument
    OrderItem(const Product& product, int quantity);

    int ProductId() const;
    const std::string& ProductName() const;
    const Price& UnitPrice() const;
    std::int64_t UnitWeightGrams() const;
    int Quantity() const;

    Price LinePrice() const;               // цена единицы * количество строки
    std::int64_t LineWeightGrams() const;  // масса единицы * количество строки

    void IncreaseQuantity(int extra);      // extra должно быть больше 0

private:
    int productId_;
    std::string productName_;
    Price unitPrice_;
    std::int64_t unitWeightGrams_;
    int quantity_;
};
