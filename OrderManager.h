#pragma once
#include <cstddef>
#include <memory>
#include <string>
#include <vector>
#include "Order.h"
#include "OrderObserver.h"
#include "Price.h"

struct CustomerStats {
    std::string customer;
    int ordersCreated;
    int activeOrders;
    Price paidTotal;
};

class OrderManager : public OrderObserver {
public:
    explicit OrderManager(int maxActiveOrders);

    OrderManager(const OrderManager&) = delete;
    OrderManager& operator=(const OrderManager&) = delete;

    Order& CreateOrder(const std::string& customer);

    Order* FindOrder(int id);
    const Order* FindOrder(int id) const;

    std::size_t OrderCount() const;
    const Order& OrderAt(std::size_t index) const;

    int ActiveOrders() const;
    int MaxActiveOrders() const;
    Price TotalTurnover() const;
    int StatusCount(OrderStatus status) const;

    std::size_t CustomerCount() const;
    const CustomerStats& CustomerStatsAt(std::size_t index) const;
    const CustomerStats* FindCustomerStats(const std::string& customer) const;

    void OnOrderStatusChanged(const OrderEvent& event) override;

private:
    CustomerStats& GetOrCreateStats(const std::string& customer);

    int maxActiveOrders_;
    int activeOrders_;
    int nextOrderId_;
    Price turnover_;
    std::vector<std::unique_ptr<Order>> orders_;
    std::vector<CustomerStats> stats_;
};
