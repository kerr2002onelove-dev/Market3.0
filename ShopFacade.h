#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
#include "ShopMediator.h"

class ShopFacade {
public:
    ShopFacade(std::size_t warehouseCapacity, int maxActiveOrders);

    ShopFacade(const ShopFacade&) = delete;
    ShopFacade& operator=(const ShopFacade&) = delete;

    std::string AddProduct(const std::string& type, const std::string& name, std::int64_t priceKopecks, int quantity);
    std::string ChangePrice(int id, std::int64_t priceKopecks);
    std::string ChangeQuantity(int id, int delta);
    std::string TransferProduct(int id, const std::string& from, const std::string& to);
    std::string RemoveProduct(int id);

    std::string CreateOrder(const std::string& customer, const std::vector<OrderLineRequest>& lines,
                            const std::string& delivery);
    std::string ConfirmPayment(int orderId);
    std::string ShipOrder(int orderId);
    std::string ConfirmDelivery(int orderId);
    std::string CancelOrder(int orderId);
    std::string ApplyPromo(int orderId, const std::string& promotion);

    std::string ShowProducts();
    std::string ShowOrders();
    std::string ShowOrder(int orderId);
    std::string ShowStats();
    std::string Help() const;

private:
    std::string WithExtras(const std::string& text);
    std::string DescribeWarehouse(const std::string& title, const Warehouse& warehouse) const;

    ShopMediator mediator_;
};
