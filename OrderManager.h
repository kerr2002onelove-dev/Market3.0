#pragma once
#include <cstddef>
#include <memory>
#include <string>
#include <vector>
#include "Order.h"
#include "OrderObserver.h"
#include "Price.h"

// Статистика по клиенту
struct CustomerStats {
    std::string customer;
    int ordersCreated;
    int activeOrders;
    Price paidTotal;   // оплачено за вычетом возвратов
};

// Менеджер заказов. Создаёт заказы, ищет их, держит лимит активных заказов и статистику.
// Статистику обновляет по СОБЫТИЯМ заказов (он сам их наблюдатель), а события приходят
// только при реальном допустимом переходе. Поэтому повторные вызовы ничего не считают дважды.
//
// Модель оборота: оборот = сумма оплат заказов, оплаченных и не отменённых после оплаты.
// Если оплаченный заказ отменяют до отправки, сумма возвращается (вычитается).
// Отправка и доставка оборот не меняют. Активный заказ: Pending, Paid или Shipped.
class OrderManager : public OrderObserver {
public:
    // maxActiveOrders должен быть не меньше 1 (std::invalid_argument)
    explicit OrderManager(int maxActiveOrders);

    // Менеджер нельзя копировать: заказы подписаны на него по адресу
    OrderManager(const OrderManager&) = delete;
    OrderManager& operator=(const OrderManager&) = delete;

    // Создать заказ. При достигнутом лимите активных заказов бросает std::runtime_error.
    Order& CreateOrder(const std::string& customer);

    Order* FindOrder(int id);
    const Order* FindOrder(int id) const;

    std::size_t OrderCount() const;
    const Order& OrderAt(std::size_t index) const;   // std::out_of_range при неверном индексе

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
