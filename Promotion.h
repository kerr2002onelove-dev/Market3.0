#pragma once
#include <memory>
#include <string>
#include "PriceCalculation.h"

class Promotion {
public:
    virtual ~Promotion();
    virtual std::string Name() const = 0;
    virtual void Apply(PriceCalculation& calculation) const = 0;
    virtual std::unique_ptr<Promotion> Clone() const = 0;
};

class PercentDiscountPromotion : public Promotion {
public:
    explicit PercentDiscountPromotion(int percent);
    std::string Name() const override;
    void Apply(PriceCalculation& calculation) const override;
    std::unique_ptr<Promotion> Clone() const override;
private:
    int percent_;
};

class CashbackPromotion : public Promotion {
public:
    explicit CashbackPromotion(int percent);
    std::string Name() const override;
    void Apply(PriceCalculation& calculation) const override;
    std::unique_ptr<Promotion> Clone() const override;
private:
    int percent_;
};

class FreeDeliveryPromotion : public Promotion {
public:
    std::string Name() const override;
    void Apply(PriceCalculation& calculation) const override;
    std::unique_ptr<Promotion> Clone() const override;
};

class GiftPromotion : public Promotion {
public:
    explicit GiftPromotion(const std::string& giftName);
    std::string Name() const override;
    void Apply(PriceCalculation& calculation) const override;
    std::unique_ptr<Promotion> Clone() const override;
private:
    std::string giftName_;
};
