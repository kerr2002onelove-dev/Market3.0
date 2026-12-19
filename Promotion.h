#pragma once
#include <memory>
#include <string>
#include "PriceCalculation.h"

// Общий интерфейс акции (паттерн "Стратегия").
// Контракт одинаковый у всех акций: принимает черновик расчёта и изменяет его.
class Promotion {
public:
    virtual ~Promotion();
    virtual std::string Name() const = 0;
    virtual void Apply(PriceCalculation& calculation) const = 0;
    virtual std::unique_ptr<Promotion> Clone() const = 0;
};

// Процентная скидка на товары. Считается от суммы товаров ПОСЛЕ уже применённых скидок.
// Округление до целой копейки, половина копейки вверх (см. Price::Percent).
class PercentDiscountPromotion : public Promotion {
public:
    explicit PercentDiscountPromotion(int percent);   // 1..100
    std::string Name() const override;
    void Apply(PriceCalculation& calculation) const override;
    std::unique_ptr<Promotion> Clone() const override;
private:
    int percent_;
};

// Cashback: начисляет бонусы в процентах от суммы товаров после скидок.
// Это отдельное начисление, оплату не уменьшает.
class CashbackPromotion : public Promotion {
public:
    explicit CashbackPromotion(int percent);          // 1..100
    std::string Name() const override;
    void Apply(PriceCalculation& calculation) const override;
    std::unique_ptr<Promotion> Clone() const override;
private:
    int percent_;
};

// Бесплатная доставка: обнуляет ТОЛЬКО стоимость доставки.
class FreeDeliveryPromotion : public Promotion {
public:
    std::string Name() const override;
    void Apply(PriceCalculation& calculation) const override;
    std::unique_ptr<Promotion> Clone() const override;
};

// Подарок: добавляет подарок в расчёт один раз (повторный пересчёт его не дублирует).
class GiftPromotion : public Promotion {
public:
    explicit GiftPromotion(const std::string& giftName);
    std::string Name() const override;
    void Apply(PriceCalculation& calculation) const override;
    std::unique_ptr<Promotion> Clone() const override;
private:
    std::string giftName_;
};
