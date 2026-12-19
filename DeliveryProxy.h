#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>
#include "Delivery.h"
#include "MessageSink.h"

// Заместитель доставки (паттерн "Прокси"). Тот же интерфейс Delivery, что и у настоящей доставки.
//  - Доступность проверяется ВСЕГДА, до выдачи стоимости, в том числе когда стоимость есть в кеше.
//  - Кеш хранит стоимость по значимому входу тарифа (масса заказа, а не ID заказа).
//    Если заменить настоящую доставку (SetRealDelivery), кеш полностью сбрасывается.
//  - Каждое обращение записывает в журнал РОВНО ОДНО сообщение с исходом:
//    CALCULATED (расчёт), CACHE HIT (из кеша), REFUSED (отказ), AVAILABLE / NOT AVAILABLE (запрос доступности).
//  - Отказ ничего не меняет: ни кеш, ни заказ.
// Заместитель не владеет настоящей доставкой и журналом: они должны жить дольше него.
class DeliveryProxy : public Delivery {
public:
    DeliveryProxy(const Delivery& real, MessageSink& sink);

    // Заменить настоящую доставку (стратегию). Кеш сбрасывается.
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
    mutable std::vector<CacheEntry> cache_;   // mutable: кеш меняется даже в const-методах
};
