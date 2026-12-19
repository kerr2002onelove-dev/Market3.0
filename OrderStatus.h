#pragma once
#include <string>

enum class OrderStatus {
    Pending,
    Paid,
    Shipped,
    Delivered,
    Cancelled
};

std::string StatusName(OrderStatus status);

bool IsTransitionAllowed(OrderStatus from, OrderStatus to);

bool IsActiveStatus(OrderStatus status);
