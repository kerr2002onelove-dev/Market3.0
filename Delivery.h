#pragma once
#include <cstdint>
#include <string>
#include "Price.h"

struct DeliveryRequest {
    std::int64_t weightGrams;
};

class Delivery {
public:
    virtual ~Delivery();
    virtual std::string Name() const = 0;
    virtual bool IsAvailable(const DeliveryRequest& request) const = 0;
    virtual Price Cost(const DeliveryRequest& request) const = 0;
    virtual int MinDays() const = 0;
    virtual int MaxDays() const = 0;
};

class CourierDelivery : public Delivery {
public:
    std::string Name() const override;
    bool IsAvailable(const DeliveryRequest& request) const override;
    Price Cost(const DeliveryRequest& request) const override;
    int MinDays() const override;
    int MaxDays() const override;
};

class PickupDelivery : public Delivery {
public:
    std::string Name() const override;
    bool IsAvailable(const DeliveryRequest& request) const override;
    Price Cost(const DeliveryRequest& request) const override;
    int MinDays() const override;
    int MaxDays() const override;
};

class PostDelivery : public Delivery {
public:
    std::string Name() const override;
    bool IsAvailable(const DeliveryRequest& request) const override;
    Price Cost(const DeliveryRequest& request) const override;
    int MinDays() const override;
    int MaxDays() const override;
};
