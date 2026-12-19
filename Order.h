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

// Заказ: клиент, строки (снимки товаров), доставка, акции, статус.
// Заказ ничего не знает про склад: резервированием занимается координатор (ShopMediator).
class Order {
public:
    // Название клиента не должно быть пустым (std::invalid_argument)
    Order(int id, const std::string& customer);

    // Заказ нельзя копировать: у него есть подписчики
    Order(const Order&) = delete;
    Order& operator=(const Order&) = delete;

    int Id() const;
    const std::string& Customer() const;
    OrderStatus Status() const;

    // ----- Три операции взаимодействия: добавить позицию, применить акцию, назначить доставку -----

    // Добавить позицию (только в статусе Pending). Если такой товар уже есть, количество складывается.
    // Нельзя заказать больше, чем Product::Available(). Строка хранит снимок цены и массы.
    // После изменения состава выбранная доставка сбрасывается (вес изменился, её нужно выбрать заново).
    void AddItem(const Product& product, int quantity);

    // Применить акцию (только в статусе Pending). false, если такая акция уже применена.
    bool ApplyPromotion(const Promotion& promotion);

    // Назначить доставку (только в статусе Pending). Стоимость берётся у доставки и сохраняется в заказе.
    // Если доставка недоступна, бросает исключение, заказ не меняется.
    void SetDelivery(const Delivery& delivery);

    // ----- Остальное -----
    bool RemoveItem(int productId);                 // только Pending; false, если позиции нет
    std::vector<OrderItem> Items() const;           // КОПИЯ строк: изнутри заказ не изменить
    std::size_t ItemCount() const;
    Price ItemsTotal() const;
    std::int64_t TotalWeightGrams() const;

    bool HasDelivery() const;
    const std::string& DeliveryName() const;
    std::vector<std::string> PromotionNames() const;

    // Полный расчёт заказа заново (ничего не накапливается между вызовами)
    PriceCalculation Calculate() const;

    bool WasPaid() const;
    Price PaidAmount() const;   // сумма, зафиксированная при оплате

    // ----- Статусы -----
    // Меняет статус. false - если новый статус равен текущему (событие не создаётся).
    // Недопустимый переход: std::runtime_error. Оплатить можно только непустой заказ с выбранной доставкой.
    bool SetStatus(OrderStatus newStatus);
    bool Pay();
    bool Ship();
    bool Deliver();
    bool Cancel();

    // ----- Наблюдатель -----
    // false, если этот подписчик уже подписан / не был подписан. Подписчик должен жить дольше заказа
    // (или отписаться до своего уничтожения).
    bool Subscribe(OrderObserver& observer);
    bool Unsubscribe(OrderObserver& observer);

    // Понятное строковое представление заказа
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
