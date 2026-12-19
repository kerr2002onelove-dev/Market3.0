#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
#include "Delivery.h"
#include "DeliveryProxy.h"
#include "MessageSink.h"
#include "OrderManager.h"
#include "OrderObserver.h"
#include "ProductFactory.h"
#include "Warehouse.h"

// Одна строка создаваемого заказа: ID товара и ЗАКАЗАННОЕ количество
struct OrderLineRequest {
    int productId;
    int quantity;
};

// Простой подписчик: запоминает события заказов, чтобы вывести их пользователю
class EventLog : public OrderObserver {
public:
    void OnOrderStatusChanged(const OrderEvent& event) override;
    std::vector<std::string> Take();   // отдать накопленные строки и очистить
private:
    std::vector<std::string> lines_;
};

// Посредник (паттерн "Посредник").
// Склады, менеджер заказов, доставка и сами заказы НЕ знают друг о друге.
// Все сценарии, которые затрагивают несколько подсистем, координирует только посредник:
// создание заказа с резервированием, отмена с возвратом резерва, отправка со списанием остатка.
//
// Правила посредника:
//  - Любая операция либо выполняется целиком, либо ничего не меняет (сначала проверки, потом изменения).
//  - Товар, зарезервированный активными заказами, нельзя удалить, перенести, и его остаток
//    нельзя уменьшить ниже резерва.
// Ошибки передаются исключениями: std::invalid_argument (неверное значение),
// std::out_of_range (нет такого ID), std::runtime_error (операция недопустима сейчас).
class ShopMediator {
public:
    ShopMediator(std::size_t warehouseCapacity, int maxActiveOrders);

    ShopMediator(const ShopMediator&) = delete;
    ShopMediator& operator=(const ShopMediator&) = delete;

    // ----- Товары (работа №1) -----
    // Создаёт товар фабрикой работы №1 и кладёт на склад "main". ID выдаёт посредник.
    int AddProduct(const std::string& type, const std::string& name, std::int64_t priceKopecks, int quantity);
    void ChangePrice(int id, std::int64_t priceKopecks);
    void ChangeQuantity(int id, int delta);
    void TransferProduct(int id, const std::string& fromWarehouse, const std::string& toWarehouse);
    void RemoveProduct(int id);

    // ----- Заказы (работа №2) -----
    // Создаёт заказ и резервирует товар. Если хоть одна строка не проходит проверку,
    // не создаётся ничего и не резервируется ничего.
    int CreateOrder(const std::string& customer, const std::vector<OrderLineRequest>& lines,
                    const std::string& deliveryName);
    // Следующие операции возвращают false, если действие уже было выполнено (состояние не меняется)
    bool PayOrder(int id);
    bool ShipOrder(int id);        // проверяет доставку через прокси ДО смены статуса и списания остатка
    bool DeliverOrder(int id);
    bool CancelOrder(int id);      // только до отправки; возвращает резерв один раз
    // Применить акцию (percent, cashback, gift, freedelivery). false, если она уже применена.
    bool ApplyPromotion(int id, const std::string& promotionName);

    // ----- Просмотр -----
    const Warehouse& MainWarehouse() const;
    const Warehouse& BranchWarehouse() const;
    const Product* FindProduct(int id) const;
    const OrderManager& Orders() const;
    const Order* FindOrder(int id) const;

    // Новые строки журнала событий заказов и журнала прокси доставки (то, что появилось с прошлого вызова)
    std::vector<std::string> TakeEvents();
    std::vector<std::string> TakeDeliveryLog();

private:
    Product* FindProductMutable(int id);
    Warehouse& WarehouseByName(const std::string& name);
    const ProductFactory& FactoryByType(const std::string& type) const;
    std::int64_t DefaultWeightGrams(const std::string& type) const;
    int NextFreeProductId();
    Delivery& DeliveryByName(const std::string& name);
    Order& GetOrder(int id);

    Warehouse main_;
    Warehouse branch_;
    OrderManager orders_;
    EventLog events_;
    MemorySink deliveryLog_;
    std::size_t logPosition_;

    CourierDelivery courier_;
    PickupDelivery pickup_;
    PostDelivery post_;
    DeliveryProxy courierProxy_;
    DeliveryProxy pickupProxy_;
    DeliveryProxy postProxy_;

    SmartphoneFactory smartphoneFactory_;
    LaptopFactory laptopFactory_;
    TShirtFactory tshirtFactory_;
    JacketFactory jacketFactory_;
    MilkFactory milkFactory_;
    BreadFactory breadFactory_;

    int nextProductId_;
};
