#include "OrderStatus.h"

std::string StatusName(OrderStatus status) {
    if (status == OrderStatus::Pending) {
        return "Pending";
    }
    if (status == OrderStatus::Paid) {
        return "Paid";
    }
    if (status == OrderStatus::Shipped) {
        return "Shipped";
    }
    if (status == OrderStatus::Delivered) {
        return "Delivered";
    }
    return "Cancelled";
}

bool IsTransitionAllowed(OrderStatus from, OrderStatus to) {
    if (from == OrderStatus::Pending) {
        return to == OrderStatus::Paid || to == OrderStatus::Cancelled;
    }
    if (from == OrderStatus::Paid) {
        return to == OrderStatus::Shipped || to == OrderStatus::Cancelled;
    }
    if (from == OrderStatus::Shipped) {
        return to == OrderStatus::Delivered;
    }
    return false;   // Delivered и Cancelled - конечные состояния
}

bool IsActiveStatus(OrderStatus status) {
    return status != OrderStatus::Delivered && status != OrderStatus::Cancelled;
}
