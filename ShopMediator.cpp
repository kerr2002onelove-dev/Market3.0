#include "ShopMediator.h"
#include <stdexcept>
#include <utility>
#include "Promotion.h"

// ---------------- EventLog ----------------
void EventLog::OnOrderStatusChanged(const OrderEvent& event) {
    lines_.push_back("order #" + std::to_string(event.orderId) + " (" + event.customer + "): "
                     + StatusName(event.oldStatus) + " -> " + StatusName(event.newStatus)
                     + ", amount " + event.total.ToString());
}

std::vector<std::string> EventLog::Take() {
    std::vector<std::string> result = lines_;
    lines_.clear();
    return result;
}

// ---------------- Создание ----------------
ShopMediator::ShopMediator(std::size_t warehouseCapacity, int maxActiveOrders)
    : main_(warehouseCapacity),
      branch_(warehouseCapacity),
      orders_(maxActiveOrders),
      logPosition_(0),
      courierProxy_(courier_, deliveryLog_),
      pickupProxy_(pickup_, deliveryLog_),
      postProxy_(post_, deliveryLog_),
      nextProductId_(1) {
}

// ---------------- Вспомогательные ----------------
Product* ShopMediator::FindProductMutable(int id) {
    Product* product = main_.FindById(id);
    if (product != nullptr) {
        return product;
    }
    return branch_.FindById(id);
}

const Product* ShopMediator::FindProduct(int id) const {
    const Product* product = main_.FindById(id);
    if (product != nullptr) {
        return product;
    }
    return branch_.FindById(id);
}

Warehouse& ShopMediator::WarehouseByName(const std::string& name) {
    if (name == "main") {
        return main_;
    }
    if (name == "branch") {
        return branch_;
    }
    throw std::invalid_argument("Unknown warehouse '" + name + "' (use main or branch)");
}

const ProductFactory& ShopMediator::FactoryByType(const std::string& type) const {
    if (type == "Smartphone") {
        return smartphoneFactory_;
    }
    if (type == "Laptop") {
        return laptopFactory_;
    }
    if (type == "TShirt") {
        return tshirtFactory_;
    }
    if (type == "Jacket") {
        return jacketFactory_;
    }
    if (type == "Milk") {
        return milkFactory_;
    }
    if (type == "Bread") {
        return breadFactory_;
    }
    throw std::invalid_argument("Unknown product type '" + type
                                + "' (use Smartphone, Laptop, TShirt, Jacket, Milk or Bread)");
}

// Масса единицы по умолчанию (в граммах) для каждого типа
std::int64_t ShopMediator::DefaultWeightGrams(const std::string& type) const {
    if (type == "Smartphone") {
        return 180;
    }
    if (type == "Laptop") {
        return 1500;
    }
    if (type == "TShirt") {
        return 200;
    }
    if (type == "Jacket") {
        return 1100;
    }
    if (type == "Milk") {
        return 1000;
    }
    return 400;   // Bread
}

int ShopMediator::NextFreeProductId() {
    // ID уникальны сразу на обоих складах
    while (main_.FindById(nextProductId_) != nullptr || branch_.FindById(nextProductId_) != nullptr) {
        ++nextProductId_;
    }
    return nextProductId_;
}

Delivery& ShopMediator::DeliveryByName(const std::string& name) {
    if (name == "courier") {
        return courierProxy_;
    }
    if (name == "pickup") {
        return pickupProxy_;
    }
    if (name == "post") {
        return postProxy_;
    }
    throw std::invalid_argument("Unknown delivery '" + name + "' (use courier, pickup or post)");
}

Order& ShopMediator::GetOrder(int id) {
    Order* order = orders_.FindOrder(id);
    if (order == nullptr) {
        throw std::out_of_range("Order #" + std::to_string(id) + " not found");
    }
    return *order;
}

// ---------------- Товары ----------------
int ShopMediator::AddProduct(const std::string& type, const std::string& name,
                             std::int64_t priceKopecks, int quantity) {
    const ProductFactory& factory = FactoryByType(type);
    ProductSpec spec;
    spec.id = NextFreeProductId();
    spec.name = name;
    spec.price = Price::FromKopecks(priceKopecks);   // проверки значений: исключения до изменений
    spec.quantity = Quantity(quantity);
    spec.weight = Weight(DefaultWeightGrams(type));

    main_.AddProduct(factory.Create(spec));          // при переполнении бросает исключение
    ++nextProductId_;
    return spec.id;
}

void ShopMediator::ChangePrice(int id, std::int64_t priceKopecks) {
    Product* product = FindProductMutable(id);
    if (product == nullptr) {
        throw std::out_of_range("Product " + std::to_string(id) + " not found");
    }
    Price newPrice = Price::FromKopecks(priceKopecks);
    // Каталог меняется, а уже созданные заказы хранят свои снимки цен и не меняются
    product->SetPrice(newPrice);
}

void ShopMediator::ChangeQuantity(int id, int delta) {
    Product* product = FindProductMutable(id);
    if (product == nullptr) {
        throw std::out_of_range("Product " + std::to_string(id) + " not found");
    }
    product->ChangeQuantity(delta);   // не даёт уйти ниже нуля и ниже резерва
}

void ShopMediator::TransferProduct(int id, const std::string& fromWarehouse, const std::string& toWarehouse) {
    Warehouse& source = WarehouseByName(fromWarehouse);
    Warehouse& target = WarehouseByName(toWarehouse);
    if (&source == &target) {
        throw std::invalid_argument("Source and target warehouses are the same");
    }
    Product* product = source.FindById(id);
    if (product == nullptr) {
        throw std::out_of_range("Product " + std::to_string(id) + " not found in warehouse '" + fromWarehouse + "'");
    }
    if (product->Reserved() > 0) {
        throw std::runtime_error("Product " + std::to_string(id) + " is reserved by active orders (reserved "
                                 + std::to_string(product->Reserved()) + "): transfer is not allowed");
    }
    if (!Warehouse::TransferProduct(source, target, id)) {
        throw std::runtime_error("Transfer refused: target warehouse '" + toWarehouse
                                 + "' is full or already has this ID");
    }
}

void ShopMediator::RemoveProduct(int id) {
    Warehouse* holder = &main_;
    Product* product = main_.FindById(id);
    if (product == nullptr) {
        holder = &branch_;
        product = branch_.FindById(id);
    }
    if (product == nullptr) {
        throw std::out_of_range("Product " + std::to_string(id) + " not found");
    }
    if (product->Reserved() > 0) {
        throw std::runtime_error("Product " + std::to_string(id) + " is reserved by active orders (reserved "
                                 + std::to_string(product->Reserved()) + "): removal is not allowed");
    }
    holder->RemoveById(id);
}

// ---------------- Заказы ----------------
int ShopMediator::CreateOrder(const std::string& customer, const std::vector<OrderLineRequest>& lines,
                              const std::string& deliveryName) {
    if (customer.empty()) {
        throw std::invalid_argument("Customer name must not be empty");
    }
    if (lines.empty()) {
        throw std::invalid_argument("Order must contain at least one line");
    }
    Delivery& delivery = DeliveryByName(deliveryName);

    // ШАГ 1. Проверяем ВСЕ строки, ничего не меняя.
    // Если один и тот же товар указан в нескольких строках, количества суммируются.
    std::int64_t totalWeight = 0;
    for (std::size_t i = 0; i < lines.size(); ++i) {
        const OrderLineRequest& line = lines[i];
        if (line.quantity <= 0) {
            throw std::invalid_argument("Ordered quantity must be positive (product "
                                        + std::to_string(line.productId) + ")");
        }
        const Product* product = FindProduct(line.productId);
        if (product == nullptr) {
            throw std::out_of_range("Product " + std::to_string(line.productId) + " not found");
        }
        long long requested = 0;
        for (std::size_t j = 0; j < lines.size(); ++j) {
            if (lines[j].productId == line.productId) {
                requested += lines[j].quantity;
            }
        }
        if (requested > product->Available()) {
            throw std::runtime_error("Not enough available items for product " + std::to_string(line.productId)
                                     + ": requested " + std::to_string(requested)
                                     + ", available " + std::to_string(product->Available()));
        }
        totalWeight += product->GetWeight().Grams() * line.quantity;
    }
    DeliveryRequest request;
    request.weightGrams = totalWeight;
    if (!delivery.IsAvailable(request)) {
        throw std::runtime_error("Delivery '" + deliveryName + "' is not available for this order (weight "
                                 + std::to_string(totalWeight) + " g)");
    }

    // ШАГ 2. Создаём заказ (может отказать из-за лимита активных заказов, пока ничего не зарезервировано)
    Order& order = orders_.CreateOrder(customer);
    order.Subscribe(events_);
    for (std::size_t i = 0; i < lines.size(); ++i) {
        order.AddItem(*FindProduct(lines[i].productId), lines[i].quantity);
    }
    order.SetDelivery(delivery);

    // ШАГ 3. Резервируем (все проверки уже пройдены, ошибок здесь быть не должно)
    std::vector<OrderItem> items = order.Items();
    for (std::size_t i = 0; i < items.size(); ++i) {
        FindProductMutable(items[i].ProductId())->Reserve(items[i].Quantity());
    }
    return order.Id();
}

bool ShopMediator::PayOrder(int id) {
    Order& order = GetOrder(id);
    if (order.Status() != OrderStatus::Pending && order.WasPaid()) {
        return false;   // уже оплачен: второй платёж и второй учёт оборота не создаются
    }
    return order.Pay();
}

bool ShopMediator::ShipOrder(int id) {
    Order& order = GetOrder(id);
    if (order.Status() == OrderStatus::Shipped || order.Status() == OrderStatus::Delivered) {
        return false;   // уже отправлен
    }
    if (order.Status() != OrderStatus::Paid) {
        throw std::runtime_error("Order #" + std::to_string(id) + " must be paid before shipping (now "
                                 + StatusName(order.Status()) + ")");
    }

    // ШАГ 1. Проверки без изменений: доставка (через прокси) и остатки
    DeliveryRequest request;
    request.weightGrams = order.TotalWeightGrams();
    Delivery& delivery = DeliveryByName(order.DeliveryName());
    if (!delivery.IsAvailable(request)) {
        throw std::runtime_error("Delivery '" + order.DeliveryName() + "' is not available: order is not shipped");
    }
    std::vector<OrderItem> items = order.Items();
    for (std::size_t i = 0; i < items.size(); ++i) {
        const Product* product = FindProduct(items[i].ProductId());
        if (product == nullptr || product->GetQuantity().Value() < items[i].Quantity()) {
            throw std::runtime_error("Not enough stock to ship product " + std::to_string(items[i].ProductId()));
        }
    }

    // ШАГ 2. Меняем статус, затем списываем остаток и снимаем резерв
    order.Ship();
    for (std::size_t i = 0; i < items.size(); ++i) {
        Product* product = FindProductMutable(items[i].ProductId());
        product->Release(items[i].Quantity());           // сначала снимаем резерв,
        product->ChangeQuantity(-items[i].Quantity());   // потом уменьшаем остаток
    }
    return true;
}

bool ShopMediator::DeliverOrder(int id) {
    Order& order = GetOrder(id);
    if (order.Status() == OrderStatus::Delivered) {
        return false;
    }
    return order.Deliver();   // из любого статуса, кроме Shipped, бросит исключение
}

bool ShopMediator::CancelOrder(int id) {
    Order& order = GetOrder(id);
    if (order.Status() == OrderStatus::Cancelled) {
        return false;   // повторная отмена: резерв второй раз не возвращаем
    }
    order.Cancel();     // для Shipped и Delivered бросает исключение, ничего не меняя
    std::vector<OrderItem> items = order.Items();
    for (std::size_t i = 0; i < items.size(); ++i) {
        Product* product = FindProductMutable(items[i].ProductId());
        if (product != nullptr) {
            product->Release(items[i].Quantity());
        }
    }
    return true;
}

bool ShopMediator::ApplyPromotion(int id, const std::string& promotionName) {
    Order& order = GetOrder(id);
    if (promotionName == "percent") {
        return order.ApplyPromotion(PercentDiscountPromotion(10));
    }
    if (promotionName == "cashback") {
        return order.ApplyPromotion(CashbackPromotion(5));
    }
    if (promotionName == "gift") {
        return order.ApplyPromotion(GiftPromotion("Gift card"));
    }
    if (promotionName == "freedelivery") {
        return order.ApplyPromotion(FreeDeliveryPromotion());
    }
    throw std::invalid_argument("Unknown promotion '" + promotionName
                                + "' (use percent, cashback, gift or freedelivery)");
}

// ---------------- Просмотр ----------------
const Warehouse& ShopMediator::MainWarehouse() const {
    return main_;
}

const Warehouse& ShopMediator::BranchWarehouse() const {
    return branch_;
}

const OrderManager& ShopMediator::Orders() const {
    return orders_;
}

const Order* ShopMediator::FindOrder(int id) const {
    return orders_.FindOrder(id);
}

std::vector<std::string> ShopMediator::TakeEvents() {
    return events_.Take();
}

std::vector<std::string> ShopMediator::TakeDeliveryLog() {
    std::vector<std::string> result;
    while (logPosition_ < deliveryLog_.Count()) {
        result.push_back(deliveryLog_.At(logPosition_));
        ++logPosition_;
    }
    return result;
}
