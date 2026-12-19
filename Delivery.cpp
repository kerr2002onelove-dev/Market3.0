#include "Delivery.h"
#include <stdexcept>

Delivery::~Delivery() {
}

// ---------- Курьер ----------
static const std::int64_t kCourierMaxGrams = 20000;   // 20 кг

std::string CourierDelivery::Name() const {
    return "courier";
}

bool CourierDelivery::IsAvailable(const DeliveryRequest& request) const {
    return request.weightGrams <= kCourierMaxGrams;
}

Price CourierDelivery::Cost(const DeliveryRequest& request) const {
    if (!IsAvailable(request)) {
        throw std::runtime_error("Courier delivery is not available: weight over 20 kg");
    }
    return Price::FromKopecks(50000);
}

int CourierDelivery::MinDays() const {
    return 1;
}

int CourierDelivery::MaxDays() const {
    return 2;
}

// ---------- Самовывоз ----------
std::string PickupDelivery::Name() const {
    return "pickup";
}

bool PickupDelivery::IsAvailable(const DeliveryRequest& request) const {
    (void)request;   // масса не ограничена
    return true;
}

Price PickupDelivery::Cost(const DeliveryRequest& request) const {
    if (!IsAvailable(request)) {
        throw std::runtime_error("Pickup is not available");
    }
    return Price();
}

int PickupDelivery::MinDays() const {
    return 1;
}

int PickupDelivery::MaxDays() const {
    return 3;
}

// ---------- Почта ----------
static const std::int64_t kPostMaxGrams = 10000;   // 10 кг

std::string PostDelivery::Name() const {
    return "post";
}

bool PostDelivery::IsAvailable(const DeliveryRequest& request) const {
    return request.weightGrams <= kPostMaxGrams;
}

Price PostDelivery::Cost(const DeliveryRequest& request) const {
    if (!IsAvailable(request)) {
        throw std::runtime_error("Post delivery is not available: weight over 10 kg");
    }
    return Price::FromKopecks(20000);
}

int PostDelivery::MinDays() const {
    return 5;
}

int PostDelivery::MaxDays() const {
    return 10;
}
