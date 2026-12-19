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

struct OrderLineRequest {
    int productId;
    int quantity;
};

class EventLog : public OrderObserver {
public:
    void OnOrderStatusChanged(const OrderEvent& event) override;
    std::vector<std::string> Take();
private:
    std::vector<std::string> lines_;
};

class ShopMediator {
public:
    ShopMediator(std::size_t warehouseCapacity, int maxActiveOrders);

    ShopMediator(const ShopMediator&) = delete;
    ShopMediator& operator=(const ShopMediator&) = delete;

    int AddProduct(const std::string& type, const std::string& name, std::int64_t priceKopecks, int quantity);
    void ChangePrice(int id, std::int64_t priceKopecks);
    void ChangeQuantity(int id, int delta);
    void TransferProduct(int id, const std::string& fromWarehouse, const std::string& toWarehouse);
    void RemoveProduct(int id);

    int CreateOrder(const std::string& customer, const std::vector<OrderLineRequest>& lines,
                    const std::string& deliveryName);
    bool PayOrder(int id);
    bool ShipOrder(int id);
    bool DeliverOrder(int id);
    bool CancelOrder(int id);
    bool ApplyPromotion(int id, const std::string& promotionName);

    const Warehouse& MainWarehouse() const;
    const Warehouse& BranchWarehouse() const;
    const Product* FindProduct(int id) const;
    const OrderManager& Orders() const;
    const Order* FindOrder(int id) const;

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
