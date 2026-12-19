#pragma once

// Количество товара на складе (в штуках). Никогда не отрицательное.
class Quantity {
public:
    // Если value меньше нуля, бросает std::invalid_argument.
    explicit Quantity(int value = 0);

    int Value() const;

    // Изменить количество на delta (delta может быть отрицательной).
    // Если итог получился бы отрицательным, бросает std::invalid_argument,
    // при этом старое значение остаётся без изменений.
    void Change(int delta);

private:
    int value_;
};
