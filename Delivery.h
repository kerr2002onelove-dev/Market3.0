#pragma once
#include <cstdint>
#include <string>
#include "Price.h"

// Входные данные для расчёта доставки. Сейчас значима только масса заказа.
struct DeliveryRequest {
    std::int64_t weightGrams;
};

// Общий интерфейс способа доставки (паттерн "Стратегия").
// Расчёт ничего не отправляет: только отвечает на вопросы "можно ли", "сколько стоит", "за сколько дней".
class Delivery {
public:
    virtual ~Delivery();
    virtual std::string Name() const = 0;
    // Логическая доступность
    virtual bool IsAvailable(const DeliveryRequest& request) const = 0;
    // Стоимость. Если доставка недоступна, бросает std::runtime_error
    // (ошибка не маскируется нулевой стоимостью).
    virtual Price Cost(const DeliveryRequest& request) const = 0;
    virtual int MinDays() const = 0;
    virtual int MaxDays() const = 0;
};

// Курьер: 500.00 RUB, 1-2 дня, до 20 кг
class CourierDelivery : public Delivery {
public:
    std::string Name() const override;
    bool IsAvailable(const DeliveryRequest& request) const override;
    Price Cost(const DeliveryRequest& request) const override;
    int MinDays() const override;
    int MaxDays() const override;
};

// Самовывоз: 0.00 RUB, 1-3 дня, без ограничения массы
class PickupDelivery : public Delivery {
public:
    std::string Name() const override;
    bool IsAvailable(const DeliveryRequest& request) const override;
    Price Cost(const DeliveryRequest& request) const override;
    int MinDays() const override;
    int MaxDays() const override;
};

// Почта: 200.00 RUB, 5-10 дней, до 10 кг
class PostDelivery : public Delivery {
public:
    std::string Name() const override;
    bool IsAvailable(const DeliveryRequest& request) const override;
    Price Cost(const DeliveryRequest& request) const override;
    int MinDays() const override;
    int MaxDays() const override;
};
