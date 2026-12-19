#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>
#include "Delivery.h"
#include "MessageSink.h"

class DeliveryProxy : public Delivery {
public:
    DeliveryProxy(const Delivery& real, MessageSink& sink);

    void SetRealDelivery(const Delivery& real);

    std::string Name() const override;
    bool IsAvailable(const DeliveryRequest& request) const override;
    Price Cost(const DeliveryRequest& request) const override;
    int MinDays() const override;
    int MaxDays() const override;

    std::size_t CacheSize() const;

private:
    struct CacheEntry {
        std::int64_t weightGrams;
        Price cost;
    };

    std::string Prefix() const;

    const Delivery* real_;
    MessageSink* sink_;
    mutable std::vector<CacheEntry> cache_;
};
