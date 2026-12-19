#pragma once
#include <string>

enum class OrderStatus {
    Pending,     // создан, товар зарезервирован
    Paid,        // оплачен
    Shipped,     // отправлен
    Delivered,   // доставлен
    Cancelled    // отменён (только до отправки)
};

std::string StatusName(OrderStatus status);

// Допустимые переходы:
// Pending -> Paid, Pending -> Cancelled, Paid -> Shipped, Paid -> Cancelled, Shipped -> Delivered
bool IsTransitionAllowed(OrderStatus from, OrderStatus to);

// Активный заказ: ещё не доставлен и не отменён (Pending, Paid, Shipped)
bool IsActiveStatus(OrderStatus status);
