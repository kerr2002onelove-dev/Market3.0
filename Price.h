#pragma once
#include <cstdint>
#include <string>

// Цена товара. Хранится в целых копейках, значение никогда не отрицательное.
class Price {
public:
    // Нулевая цена (нужна, чтобы объект можно было создать по умолчанию)
    Price();

    // Создать цену из копеек. Если копеек меньше нуля, бросает std::invalid_argument.
    static Price FromKopecks(std::int64_t kopecks);

    std::int64_t Kopecks() const;

    // Строка вида "500.00 RUB"
    std::string ToString() const;

    // ----- Операции для работы №2 (результат всегда в целых копейках) -----

    // Сумма двух цен
    Price Plus(const Price& other) const;

    // Разность. Если результат был бы отрицательным, бросает std::invalid_argument.
    Price Minus(const Price& other) const;

    // Цена, умноженная на количество. Если count меньше нуля, бросает std::invalid_argument.
    Price Times(int count) const;

    // percent процентов от цены, 0..100 (иначе std::invalid_argument).
    // Округление ЯВНОЕ: до целой копейки, половина копейки округляется вверх.
    Price Percent(int percent) const;

private:
    explicit Price(std::int64_t kopecks);
    std::int64_t kopecks_;
};
