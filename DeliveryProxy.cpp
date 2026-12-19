#include "DeliveryProxy.h"
#include <stdexcept>

DeliveryProxy::DeliveryProxy(const Delivery& real, MessageSink& sink)
    : real_(&real), sink_(&sink) {
}

void DeliveryProxy::SetRealDelivery(const Delivery& real) {
    real_ = &real;
    cache_.clear();   // тариф другой, старые стоимости недействительны
}

std::string DeliveryProxy::Prefix() const {
    return "[proxy " + real_->Name() + "] ";
}

std::string DeliveryProxy::Name() const {
    return real_->Name();
}

int DeliveryProxy::MinDays() const {
    return real_->MinDays();
}

int DeliveryProxy::MaxDays() const {
    return real_->MaxDays();
}

std::size_t DeliveryProxy::CacheSize() const {
    return cache_.size();
}

bool DeliveryProxy::IsAvailable(const DeliveryRequest& request) const {
    bool available = real_->IsAvailable(request);
    std::string weightText = "weight " + std::to_string(request.weightGrams) + " g";
    if (available) {
        sink_->Write(Prefix() + "AVAILABLE (" + weightText + ")");
    } else {
        sink_->Write(Prefix() + "NOT AVAILABLE (" + weightText + ")");
    }
    return available;
}

Price DeliveryProxy::Cost(const DeliveryRequest& request) const {
    std::string weightText = "weight " + std::to_string(request.weightGrams) + " g";

    // 1. Доступность проверяем всегда, ДО выдачи стоимости (даже если она есть в кеше)
    if (!real_->IsAvailable(request)) {
        sink_->Write(Prefix() + "REFUSED (" + weightText + ")");
        throw std::runtime_error("Delivery '" + real_->Name() + "' is not available for weight "
                                 + std::to_string(request.weightGrams) + " g");
    }

    // 2. Ищем в кеше по значимому входу (масса)
    for (std::size_t i = 0; i < cache_.size(); ++i) {
        if (cache_[i].weightGrams == request.weightGrams) {
            sink_->Write(Prefix() + "CACHE HIT cost=" + cache_[i].cost.ToString() + " (" + weightText + ")");
            return cache_[i].cost;
        }
    }

    // 3. В кеше нет: считаем у настоящей доставки и запоминаем
    Price cost = real_->Cost(request);
    CacheEntry entry;
    entry.weightGrams = request.weightGrams;
    entry.cost = cost;
    cache_.push_back(entry);
    sink_->Write(Prefix() + "CALCULATED cost=" + cost.ToString() + " (" + weightText + ")");
    return cost;
}
