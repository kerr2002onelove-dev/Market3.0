#include "OrderManager.h"
#include <stdexcept>

OrderManager::OrderManager(int maxActiveOrders)
    : maxActiveOrders_(maxActiveOrders), activeOrders_(0), nextOrderId_(1) {
    if (maxActiveOrders < 1) {
        throw std::invalid_argument("Active orders limit must be at least 1");
    }
}

CustomerStats& OrderManager::GetOrCreateStats(const std::string& customer) {
    for (std::size_t i = 0; i < stats_.size(); ++i) {
        if (stats_[i].customer == customer) {
            return stats_[i];
        }
    }
    CustomerStats stats;
    stats.customer = customer;
    stats.ordersCreated = 0;
    stats.activeOrders = 0;
    stats_.push_back(stats);
    return stats_.back();
}

Order& OrderManager::CreateOrder(const std::string& customer) {
    if (customer.empty()) {
        throw std::invalid_argument("Customer name must not be empty");
    }
    if (activeOrders_ >= maxActiveOrders_) {
        throw std::runtime_error("Active orders limit reached (" + std::to_string(maxActiveOrders_) + ")");
    }
    std::unique_ptr<Order> order(new Order(nextOrderId_, customer));
    order->Subscribe(*this);
    orders_.push_back(std::move(order));
    ++nextOrderId_;
    ++activeOrders_;

    CustomerStats& stats = GetOrCreateStats(customer);
    ++stats.ordersCreated;
    ++stats.activeOrders;

    return *orders_.back();
}

Order* OrderManager::FindOrder(int id) {
    for (std::size_t i = 0; i < orders_.size(); ++i) {
        if (orders_[i]->Id() == id) {
            return orders_[i].get();
        }
    }
    return nullptr;
}

const Order* OrderManager::FindOrder(int id) const {
    for (std::size_t i = 0; i < orders_.size(); ++i) {
        if (orders_[i]->Id() == id) {
            return orders_[i].get();
        }
    }
    return nullptr;
}

std::size_t OrderManager::OrderCount() const {
    return orders_.size();
}

const Order& OrderManager::OrderAt(std::size_t index) const {
    if (index >= orders_.size()) {
        throw std::out_of_range("Order index is out of range");
    }
    return *orders_[index];
}

int OrderManager::ActiveOrders() const {
    return activeOrders_;
}

int OrderManager::MaxActiveOrders() const {
    return maxActiveOrders_;
}

Price OrderManager::TotalTurnover() const {
    return turnover_;
}

int OrderManager::StatusCount(OrderStatus status) const {
    int count = 0;
    for (std::size_t i = 0; i < orders_.size(); ++i) {
        if (orders_[i]->Status() == status) {
            ++count;
        }
    }
    return count;
}

std::size_t OrderManager::CustomerCount() const {
    return stats_.size();
}

const CustomerStats& OrderManager::CustomerStatsAt(std::size_t index) const {
    if (index >= stats_.size()) {
        throw std::out_of_range("Customer index is out of range");
    }
    return stats_[index];
}

const CustomerStats* OrderManager::FindCustomerStats(const std::string& customer) const {
    for (std::size_t i = 0; i < stats_.size(); ++i) {
        if (stats_[i].customer == customer) {
            return &stats_[i];
        }
    }
    return nullptr;
}

void OrderManager::OnOrderStatusChanged(const OrderEvent& event) {
    CustomerStats& stats = GetOrCreateStats(event.customer);

    if (event.newStatus == OrderStatus::Paid) {
        stats.paidTotal = stats.paidTotal.Plus(event.total);
        turnover_ = turnover_.Plus(event.total);
    }
    // Возврат: оплаченный заказ отменили до отправки
    if (event.oldStatus == OrderStatus::Paid && event.newStatus == OrderStatus::Cancelled) {
        stats.paidTotal = stats.paidTotal.Minus(event.total);
        turnover_ = turnover_.Minus(event.total);
    }
    // Заказ перестал быть активным (событие приходит один раз, при реальном переходе)
    if (!IsActiveStatus(event.newStatus)) {
        --activeOrders_;
        --stats.activeOrders;
    }
}
