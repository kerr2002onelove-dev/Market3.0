#pragma once
#include <string>
#include "OrderStatus.h"
#include "Price.h"

// Событие "статус заказа действительно изменился"
struct OrderEvent {
    int orderId;
    std::string customer;
    OrderStatus oldStatus;
    OrderStatus newStatus;
    Price total;   // сумма заказа к оплате (после оплаты - зафиксированная оплаченная сумма)
};

// Подписчик на изменения заказа (паттерн "Наблюдатель")
class OrderObserver {
public:
    virtual ~OrderObserver();
    virtual void OnOrderStatusChanged(const OrderEvent& event) = 0;
};
