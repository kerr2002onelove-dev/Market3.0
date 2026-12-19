#pragma once
#include <string>
#include "OrderStatus.h"
#include "Price.h"

struct OrderEvent {
    int orderId;
    std::string customer;
    OrderStatus oldStatus;
    OrderStatus newStatus;
    Price total;
};

class OrderObserver {
public:
    virtual ~OrderObserver();
    virtual void OnOrderStatusChanged(const OrderEvent& event) = 0;
};
