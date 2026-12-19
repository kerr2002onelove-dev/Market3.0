#include "Order.h"
#include <cstddef>
#include <stdexcept>
#include <utility>

Order::Order(int id, const std::string& customer)
    : id_(id), customer_(customer), status_(OrderStatus::Pending),
      hasDelivery_(false), deliveryMinDays_(0), deliveryMaxDays_(0), paidOnce_(false) {
    if (customer.empty()) {
        throw std::invalid_argument("Customer name must not be empty");
    }
}

int Order::Id() const {
    return id_;
}

const std::string& Order::Customer() const {
    return customer_;
}

OrderStatus Order::Status() const {
    return status_;
}

void Order::RequirePending() const {
    if (status_ != OrderStatus::Pending) {
        throw std::runtime_error("Order #" + std::to_string(id_) + " can be changed only while it is Pending (now "
                                 + StatusName(status_) + ")");
    }
}

void Order::ResetDelivery() {
    hasDelivery_ = false;
    deliveryName_.clear();
    deliveryCost_ = Price();
    deliveryMinDays_ = 0;
    deliveryMaxDays_ = 0;
}

std::size_t Order::IndexOfItem(int productId) const {
    for (std::size_t i = 0; i < items_.size(); ++i) {
        if (items_[i].ProductId() == productId) {
            return i;
        }
    }
    return items_.size();
}

// ---------------- Позиции ----------------
void Order::AddItem(const Product& product, int quantity) {
    RequirePending();
    if (quantity <= 0) {
        throw std::invalid_argument("Ordered quantity must be positive");
    }
    std::size_t index = IndexOfItem(product.Id());
    long long alreadyOrdered = 0;
    if (index != items_.size()) {
        alreadyOrdered = items_[index].Quantity();
    }
    // Проверка ДО изменения: при ошибке заказ остаётся прежним
    if (alreadyOrdered + quantity > product.Available()) {
        throw std::invalid_argument("Not enough available items for product " + std::to_string(product.Id())
                                    + " (available " + std::to_string(product.Available()) + ")");
    }
    if (index == items_.size()) {
        items_.push_back(OrderItem(product, quantity));
    } else {
        items_[index].IncreaseQuantity(quantity);
    }
    ResetDelivery();
}

bool Order::RemoveItem(int productId) {
    RequirePending();
    std::size_t index = IndexOfItem(productId);
    if (index == items_.size()) {
        return false;
    }
    items_.erase(items_.begin() + static_cast<std::ptrdiff_t>(index));
    ResetDelivery();
    return true;
}

std::vector<OrderItem> Order::Items() const {
    return items_;   // копия
}

std::size_t Order::ItemCount() const {
    return items_.size();
}

Price Order::ItemsTotal() const {
    Price total;
    for (std::size_t i = 0; i < items_.size(); ++i) {
        total = total.Plus(items_[i].LinePrice());
    }
    return total;
}

std::int64_t Order::TotalWeightGrams() const {
    std::int64_t total = 0;
    for (std::size_t i = 0; i < items_.size(); ++i) {
        total += items_[i].LineWeightGrams();
    }
    return total;
}

// ---------------- Доставка и акции ----------------
void Order::SetDelivery(const Delivery& delivery) {
    RequirePending();
    DeliveryRequest request;
    request.weightGrams = TotalWeightGrams();
    // Сначала спрашиваем стоимость (может бросить исключение), и только потом меняем заказ
    Price cost = delivery.Cost(request);
    hasDelivery_ = true;
    deliveryName_ = delivery.Name();
    deliveryCost_ = cost;
    deliveryMinDays_ = delivery.MinDays();
    deliveryMaxDays_ = delivery.MaxDays();
}

bool Order::HasDelivery() const {
    return hasDelivery_;
}

const std::string& Order::DeliveryName() const {
    return deliveryName_;
}

bool Order::ApplyPromotion(const Promotion& promotion) {
    RequirePending();
    std::string name = promotion.Name();
    for (std::size_t i = 0; i < promotions_.size(); ++i) {
        if (promotions_[i]->Name() == name) {
            return false;
        }
    }
    promotions_.push_back(promotion.Clone());
    return true;
}

std::vector<std::string> Order::PromotionNames() const {
    std::vector<std::string> names;
    for (std::size_t i = 0; i < promotions_.size(); ++i) {
        names.push_back(promotions_[i]->Name());
    }
    return names;
}

PriceCalculation Order::Calculate() const {
    PriceCalculation calculation;
    calculation.itemsTotal = ItemsTotal();
    if (hasDelivery_) {
        calculation.deliveryCost = deliveryCost_;
    }
    // Акции применяются по очереди, в порядке добавления
    for (std::size_t i = 0; i < promotions_.size(); ++i) {
        promotions_[i]->Apply(calculation);
    }
    return calculation;
}

bool Order::WasPaid() const {
    return paidOnce_;
}

Price Order::PaidAmount() const {
    return paidAmount_;
}

// ---------------- Статусы ----------------
bool Order::SetStatus(OrderStatus newStatus) {
    if (newStatus == status_) {
        return false;   // повторная установка того же статуса: ничего не меняем, события нет
    }
    if (!IsTransitionAllowed(status_, newStatus)) {
        throw std::runtime_error("Order #" + std::to_string(id_) + ": transition "
                                 + StatusName(status_) + " -> " + StatusName(newStatus) + " is not allowed");
    }
    Price amount;
    if (newStatus == OrderStatus::Paid) {
        if (items_.empty()) {
            throw std::runtime_error("Cannot pay an empty order");
        }
        if (!hasDelivery_) {
            throw std::runtime_error("Delivery is not selected for the order");
        }
        amount = Calculate().ToPay();
    }
    // Все проверки пройдены, дальше только присваивания
    OrderStatus oldStatus = status_;
    if (newStatus == OrderStatus::Paid) {
        paidAmount_ = amount;   // сумма фиксируется в момент оплаты
        paidOnce_ = true;
    }
    status_ = newStatus;
    Notify(oldStatus, newStatus);
    return true;
}

bool Order::Pay() {
    return SetStatus(OrderStatus::Paid);
}

bool Order::Ship() {
    return SetStatus(OrderStatus::Shipped);
}

bool Order::Deliver() {
    return SetStatus(OrderStatus::Delivered);
}

bool Order::Cancel() {
    return SetStatus(OrderStatus::Cancelled);
}

// ---------------- Наблюдатель ----------------
bool Order::Subscribe(OrderObserver& observer) {
    for (std::size_t i = 0; i < observers_.size(); ++i) {
        if (observers_[i] == &observer) {
            return false;   // без дублей
        }
    }
    observers_.push_back(&observer);
    return true;
}

bool Order::Unsubscribe(OrderObserver& observer) {
    for (std::size_t i = 0; i < observers_.size(); ++i) {
        if (observers_[i] == &observer) {
            observers_.erase(observers_.begin() + static_cast<std::ptrdiff_t>(i));
            return true;
        }
    }
    return false;
}

void Order::Notify(OrderStatus oldStatus, OrderStatus newStatus) {
    OrderEvent event;
    event.orderId = id_;
    event.customer = customer_;
    event.oldStatus = oldStatus;
    event.newStatus = newStatus;
    event.total = paidOnce_ ? paidAmount_ : Calculate().ToPay();

    // Идём по копии списка: подписчик может отписаться прямо во время уведомления
    std::vector<OrderObserver*> copy = observers_;
    for (std::size_t i = 0; i < copy.size(); ++i) {
        copy[i]->OnOrderStatusChanged(event);
    }
}

// ---------------- Строковое представление ----------------
std::string Order::ToString() const {
    std::string text = "Order #" + std::to_string(id_) + " | customer: " + customer_
                       + " | status: " + StatusName(status_) + "\n";
    text += "  items:\n";
    if (items_.empty()) {
        text += "    <none>\n";
    }
    for (std::size_t i = 0; i < items_.size(); ++i) {
        const OrderItem& item = items_[i];
        text += "    - " + item.ProductName() + " (id " + std::to_string(item.ProductId()) + ") x"
                + std::to_string(item.Quantity()) + " @ " + item.UnitPrice().ToString()
                + " = " + item.LinePrice().ToString() + ", " + std::to_string(item.LineWeightGrams()) + " g\n";
    }
    text += "  delivery: ";
    if (hasDelivery_) {
        text += deliveryName_ + ", " + deliveryCost_.ToString() + ", "
                + std::to_string(deliveryMinDays_) + "-" + std::to_string(deliveryMaxDays_) + " days\n";
    } else {
        text += "not selected\n";
    }
    text += "  promotions: ";
    if (promotions_.empty()) {
        text += "none";
    }
    for (std::size_t i = 0; i < promotions_.size(); ++i) {
        if (i > 0) {
            text += ", ";
        }
        text += promotions_[i]->Name();
    }
    text += "\n";

    PriceCalculation calculation = Calculate();
    text += "  goods: " + calculation.itemsTotal.ToString()
            + ", discount: " + calculation.discount.ToString()
            + ", delivery: " + calculation.deliveryCost.ToString()
            + ", cashback: " + calculation.cashback.ToString() + "\n";
    text += "  gifts: ";
    if (calculation.gifts.empty()) {
        text += "none";
    }
    for (std::size_t i = 0; i < calculation.gifts.size(); ++i) {
        if (i > 0) {
            text += ", ";
        }
        text += calculation.gifts[i];
    }
    text += "\n";
    if (paidOnce_) {
        text += "  PAID (fixed): " + paidAmount_.ToString() + "\n";
    } else {
        text += "  TO PAY: " + calculation.ToPay().ToString() + "\n";
    }
    return text;
}
