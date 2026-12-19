#pragma once
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include "Delivery.h"
#include "OrderItem.h"
#include "OrderObserver.h"
#include "OrderStatus.h"
#include "PriceCalculation.h"
#include "Product.h"
#include "Promotion.h"

class Order {
public:
    Order(int id, const std::string& customer);

    Order(const Order&) = delete;
    Order& operator=(const Order&) = delete;

    int Id() const;
    const std::string& Customer() const;
    OrderStatus Status() const;

    void AddItem(const Product& product, int quantity);

    bool ApplyPromotion(const Promotion& promotion);

    void SetDelivery(const Delivery& delivery);

    bool RemoveItem(int productId);
    std::vector<OrderItem> Items() const;
    std::size_t ItemCount() const;
    Price ItemsTotal() const;
    std::int64_t TotalWeightGrams() const;

    bool HasDelivery() const;
    const std::string& DeliveryName() const;
    std::vector<std::string> PromotionNames() const;

    PriceCalculation Calculate() const;

    bool WasPaid() const;
    Price PaidAmount() const;

    bool SetStatus(OrderStatus newStatus);
    bool Pay();
    bool Ship();
    bool Deliver();
    bool Cancel();

    bool Subscribe(OrderObserver& observer);
    bool Unsubscribe(OrderObserver& observer);

    std::string ToString() const;

private:
    void RequirePending() const;
    void ResetDelivery();
    std::size_t IndexOfItem(int productId) const;
    void Notify(OrderStatus oldStatus, OrderStatus newStatus);

    int id_;
    std::string customer_;
    OrderStatus status_;
    std::vector<OrderItem> items_;

    bool hasDelivery_;
    std::string deliveryName_;
    Price deliveryCost_;
    int deliveryMinDays_;
    int deliveryMaxDays_;

    std::vector<std::unique_ptr<Promotion>> promotions_;
    std::vector<OrderObserver*> observers_;

    bool paidOnce_;
    Price paidAmount_;
};
