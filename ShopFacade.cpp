#include "ShopFacade.h"
#include <stdexcept>

ShopFacade::ShopFacade(std::size_t warehouseCapacity, int maxActiveOrders)
    : mediator_(warehouseCapacity, maxActiveOrders) {
}

std::string ShopFacade::WithExtras(const std::string& text) {
    std::string result = text;
    std::vector<std::string> log = mediator_.TakeDeliveryLog();
    for (std::size_t i = 0; i < log.size(); ++i) {
        result += "\n  [delivery] " + log[i];
    }
    std::vector<std::string> events = mediator_.TakeEvents();
    for (std::size_t i = 0; i < events.size(); ++i) {
        result += "\n  [event] " + events[i];
    }
    return result;
}

// ---------------- Товары ----------------
std::string ShopFacade::AddProduct(const std::string& type, const std::string& name,
                                   std::int64_t priceKopecks, int quantity) {
    int id = mediator_.AddProduct(type, name, priceKopecks, quantity);
    const Product* product = mediator_.FindProduct(id);
    return "Product added to warehouse 'main': id=" + std::to_string(id) + ", " + product->TypeName()
           + " '" + product->Name() + "', price " + product->GetPrice().ToString()
           + ", quantity " + std::to_string(product->GetQuantity().Value())
           + ", weight " + std::to_string(product->GetWeight().Grams()) + " g";
}

std::string ShopFacade::ChangePrice(int id, std::int64_t priceKopecks) {
    mediator_.ChangePrice(id, priceKopecks);
    return "Price of product " + std::to_string(id) + " is now " + mediator_.FindProduct(id)->GetPrice().ToString()
           + ". Already created orders keep their own prices.";
}

std::string ShopFacade::ChangeQuantity(int id, int delta) {
    mediator_.ChangeQuantity(id, delta);
    const Product* product = mediator_.FindProduct(id);
    return "Quantity of product " + std::to_string(id) + " is now " + std::to_string(product->GetQuantity().Value())
           + " (reserved " + std::to_string(product->Reserved())
           + ", available " + std::to_string(product->Available()) + ")";
}

std::string ShopFacade::TransferProduct(int id, const std::string& from, const std::string& to) {
    mediator_.TransferProduct(id, from, to);
    return "Product " + std::to_string(id) + " moved from '" + from + "' to '" + to + "'";
}

std::string ShopFacade::RemoveProduct(int id) {
    mediator_.RemoveProduct(id);
    return "Product " + std::to_string(id) + " removed";
}

// ---------------- Заказы ----------------
std::string ShopFacade::CreateOrder(const std::string& customer, const std::vector<OrderLineRequest>& lines,
                                    const std::string& delivery) {
    mediator_.TakeDeliveryLog();   // выбрасываем старые строки журнала, чтобы показать только эту операцию
    try {
        int id = mediator_.CreateOrder(customer, lines, delivery);
        const Order* order = mediator_.FindOrder(id);
        return WithExtras("Order #" + std::to_string(id) + " created for '" + customer
                          + "' (status Pending, stock reserved). To pay: "
                          + order->Calculate().ToPay().ToString()
                          + ". Payment and shipping are separate commands.");
    } catch (const std::exception& e) {
        // Прокси мог записать отказ в журнал: показываем его вместе с ошибкой
        throw std::runtime_error(WithExtras(e.what()));
    }
}

std::string ShopFacade::ConfirmPayment(int orderId) {
    bool changed = mediator_.PayOrder(orderId);
    if (!changed) {
        return "Order #" + std::to_string(orderId) + " is already paid: nothing changed";
    }
    return WithExtras("Order #" + std::to_string(orderId) + " paid: "
                      + mediator_.FindOrder(orderId)->PaidAmount().ToString());
}

std::string ShopFacade::ShipOrder(int orderId) {
    mediator_.TakeDeliveryLog();
    try {
        bool changed = mediator_.ShipOrder(orderId);
        if (!changed) {
            return "Order #" + std::to_string(orderId) + " is already shipped: nothing changed";
        }
        return WithExtras("Order #" + std::to_string(orderId)
                          + " shipped: stock written off, reservation released");
    } catch (const std::exception& e) {
        throw std::runtime_error(WithExtras(e.what()));
    }
}

std::string ShopFacade::ConfirmDelivery(int orderId) {
    bool changed = mediator_.DeliverOrder(orderId);
    if (!changed) {
        return "Order #" + std::to_string(orderId) + " is already delivered: nothing changed";
    }
    return WithExtras("Order #" + std::to_string(orderId) + " delivered");
}

std::string ShopFacade::CancelOrder(int orderId) {
    bool changed = mediator_.CancelOrder(orderId);
    if (!changed) {
        return "Order #" + std::to_string(orderId) + " is already cancelled: nothing changed";
    }
    return WithExtras("Order #" + std::to_string(orderId) + " cancelled before shipping: reservation released");
}

std::string ShopFacade::ApplyPromo(int orderId, const std::string& promotion) {
    bool added = mediator_.ApplyPromotion(orderId, promotion);
    if (!added) {
        return "Promotion '" + promotion + "' is already applied to order #" + std::to_string(orderId)
               + ": nothing changed";
    }
    return "Promotion '" + promotion + "' applied to order #" + std::to_string(orderId) + ". To pay now: "
           + mediator_.FindOrder(orderId)->Calculate().ToPay().ToString();
}

// ---------------- Просмотр ----------------
std::string ShopFacade::DescribeWarehouse(const std::string& title, const Warehouse& warehouse) const {
    std::string text = title + " (" + std::to_string(warehouse.Size()) + " of "
                       + std::to_string(warehouse.MaxItems()) + " positions):\n";
    if (warehouse.Size() == 0) {
        text += "  <empty>\n";
    }
    for (const Product& product : warehouse) {
        text += "  [id " + std::to_string(product.Id()) + "] " + product.TypeName() + " '" + product.Name()
                + "' | price " + product.GetPrice().ToString()
                + " | quantity " + std::to_string(product.GetQuantity().Value())
                + " | reserved " + std::to_string(product.Reserved())
                + " | available " + std::to_string(product.Available())
                + " | " + std::to_string(product.GetWeight().Grams()) + " g\n";
    }
    return text;
}

std::string ShopFacade::ShowProducts() {
    return DescribeWarehouse("Warehouse 'main'", mediator_.MainWarehouse())
           + DescribeWarehouse("Warehouse 'branch'", mediator_.BranchWarehouse());
}

std::string ShopFacade::ShowOrders() {
    const OrderManager& orders = mediator_.Orders();
    std::string text = "Orders (" + std::to_string(orders.OrderCount()) + "):\n";
    if (orders.OrderCount() == 0) {
        text += "  <none>\n";
    }
    for (std::size_t i = 0; i < orders.OrderCount(); ++i) {
        const Order& order = orders.OrderAt(i);
        std::string amount = "to pay " + order.Calculate().ToPay().ToString();
        if (order.WasPaid()) {
            amount = "paid " + order.PaidAmount().ToString();
            if (order.Status() == OrderStatus::Cancelled) {
                amount += " (refunded)";   // оплаченный заказ отменили до отправки
            }
        }
        text += "  #" + std::to_string(order.Id()) + " | " + order.Customer() + " | " + StatusName(order.Status())
                + " | " + amount + " | delivery: " + (order.HasDelivery() ? order.DeliveryName() : "none") + "\n";
    }
    return text;
}

std::string ShopFacade::ShowOrder(int orderId) {
    const Order* order = mediator_.FindOrder(orderId);
    if (order == nullptr) {
        throw std::out_of_range("Order #" + std::to_string(orderId) + " not found");
    }
    return order->ToString();
}

std::string ShopFacade::ShowStats() {
    const OrderManager& orders = mediator_.Orders();
    std::string text = "Statistics:\n";
    text += "  orders total: " + std::to_string(orders.OrderCount())
            + " (pending " + std::to_string(orders.StatusCount(OrderStatus::Pending))
            + ", paid " + std::to_string(orders.StatusCount(OrderStatus::Paid))
            + ", shipped " + std::to_string(orders.StatusCount(OrderStatus::Shipped))
            + ", delivered " + std::to_string(orders.StatusCount(OrderStatus::Delivered))
            + ", cancelled " + std::to_string(orders.StatusCount(OrderStatus::Cancelled)) + ")\n";
    text += "  active orders: " + std::to_string(orders.ActiveOrders())
            + " of limit " + std::to_string(orders.MaxActiveOrders()) + "\n";
    text += "  turnover: " + orders.TotalTurnover().ToString() + "\n";
    text += "  customers: " + std::to_string(orders.CustomerCount()) + "\n";
    for (std::size_t i = 0; i < orders.CustomerCount(); ++i) {
        const CustomerStats& stats = orders.CustomerStatsAt(i);
        text += "    " + stats.customer + ": orders " + std::to_string(stats.ordersCreated)
                + ", active " + std::to_string(stats.activeOrders)
                + ", paid " + stats.paidTotal.ToString() + "\n";
    }
    text += "  How to read: 'turnover' is the sum of payments of orders that were paid and not cancelled\n"
            "  after payment (a cancelled paid order is refunded and subtracted). Shipping and delivery do not\n"
            "  change it. 'active orders' counts orders that are not yet delivered or cancelled; the limit\n"
            "  is checked when an order is created, and cancelling or delivering frees one place.\n";
    return text;
}

std::string ShopFacade::Help() const {
    return
        "Commands (arguments in <> are required; use double quotes for names with spaces).\n"
        "Units: money in rubles with kopecks (1000.00 or 1000), mass in grams (set by the factory),\n"
        "quantities and deltas are whole numbers, warehouses are 'main' and 'branch'.\n"
        "\n"
        "Products:\n"
        "  add product <Type> \"<name>\" <price> <quantity>\n"
        "      Type: Smartphone | Laptop | TShirt | Jacket | Milk | Bread\n"
        "      The product goes to warehouse 'main', its ID is assigned automatically.\n"
        "  change price <ID> <new price>\n"
        "  change quantity <ID> <+delta or -delta>\n"
        "      Stock cannot become negative or lower than the quantity reserved by active orders.\n"
        "  transfer product <ID> <from> <to>\n"
        "      Not allowed for a product reserved by active orders, or if the target is full.\n"
        "  remove product <ID>\n"
        "      Not allowed for a product reserved by active orders.\n"
        "\n"
        "Orders:\n"
        "  create order \"<client>\" <ID>:<quantity> [<ID>:<quantity> ...] <courier|pickup|post>\n"
        "      The order is created as Pending and the stock is reserved. It is NOT paid or shipped.\n"
        "  apply promo <order ID> <percent|cashback|gift|freedelivery>   (only before payment)\n"
        "  confirm payment <order ID>\n"
        "  ship order <order ID>          (the order must be paid; delivery is checked first)\n"
        "  confirm delivery <order ID>\n"
        "  cancel order <order ID>        (only before shipping)\n"
        "\n"
        "Information:\n"
        "  show products | show orders | show order <order ID> | show stats | help\n"
        "\n"
        "Other: demo (run all demonstration scenarios), exit.\n"
        "\n"
        "Errors: an unknown command prints 'Unknown command'; a known command with wrong arguments prints\n"
        "'Invalid arguments' with the expected form; a refused operation prints 'Error: <reason>'.\n"
        "In all these cases nothing is changed.";
}
