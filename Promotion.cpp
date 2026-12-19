#include "Promotion.h"
#include <stdexcept>

Promotion::~Promotion() {
}

// ---------- Процентная скидка ----------
PercentDiscountPromotion::PercentDiscountPromotion(int percent) : percent_(percent) {
    if (percent < 1 || percent > 100) {
        throw std::invalid_argument("Discount percent must be between 1 and 100");
    }
}

std::string PercentDiscountPromotion::Name() const {
    return "Percent discount " + std::to_string(percent_) + "%";
}

void PercentDiscountPromotion::Apply(PriceCalculation& calculation) const {
    Price base = calculation.GoodsAfterDiscount();
    calculation.discount = calculation.discount.Plus(base.Percent(percent_));
}

std::unique_ptr<Promotion> PercentDiscountPromotion::Clone() const {
    return std::unique_ptr<Promotion>(new PercentDiscountPromotion(*this));
}

// ---------- Cashback ----------
CashbackPromotion::CashbackPromotion(int percent) : percent_(percent) {
    if (percent < 1 || percent > 100) {
        throw std::invalid_argument("Cashback percent must be between 1 and 100");
    }
}

std::string CashbackPromotion::Name() const {
    return "Cashback " + std::to_string(percent_) + "%";
}

void CashbackPromotion::Apply(PriceCalculation& calculation) const {
    Price base = calculation.GoodsAfterDiscount();
    calculation.cashback = calculation.cashback.Plus(base.Percent(percent_));
}

std::unique_ptr<Promotion> CashbackPromotion::Clone() const {
    return std::unique_ptr<Promotion>(new CashbackPromotion(*this));
}

// ---------- Бесплатная доставка ----------
std::string FreeDeliveryPromotion::Name() const {
    return "Free delivery";
}

void FreeDeliveryPromotion::Apply(PriceCalculation& calculation) const {
    calculation.deliveryCost = Price();   // нулевая цена, товары не трогаем
}

std::unique_ptr<Promotion> FreeDeliveryPromotion::Clone() const {
    return std::unique_ptr<Promotion>(new FreeDeliveryPromotion(*this));
}

// ---------- Подарок ----------
GiftPromotion::GiftPromotion(const std::string& giftName) : giftName_(giftName) {
    if (giftName.empty()) {
        throw std::invalid_argument("Gift name must not be empty");
    }
}

std::string GiftPromotion::Name() const {
    return "Gift: " + giftName_;
}

void GiftPromotion::Apply(PriceCalculation& calculation) const {
    for (std::size_t i = 0; i < calculation.gifts.size(); ++i) {
        if (calculation.gifts[i] == giftName_) {
            return;   // уже есть, второй раз не добавляем
        }
    }
    calculation.gifts.push_back(giftName_);
}

std::unique_ptr<Promotion> GiftPromotion::Clone() const {
    return std::unique_ptr<Promotion>(new GiftPromotion(*this));
}
