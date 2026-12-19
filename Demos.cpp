#include "Demos.h"
#include <iostream>
#include <string>
#include <vector>
#include "Delivery.h"
#include "DeliveryProxy.h"
#include "InputChain.h"
#include "Lab1Demo.h"
#include "MessageSink.h"
#include "OrderManager.h"
#include "Product.h"
#include "ProductFactory.h"
#include "Promotion.h"
#include "ShopFacade.h"
#include "Warehouse.h"

namespace {

int g_checks = 0;
int g_failed = 0;

void Check(bool condition, const std::string& text) {
    ++g_checks;
    if (!condition) {
        ++g_failed;
    }
    std::cout << (condition ? "  [OK]   " : "  [FAIL] ") << text << "\n";
}

void PrintSection(const std::string& text) {
    std::cout << "\n===== " << text << " =====\n";
}

Price Rub(int rubles) {
    return Price::FromKopecks(static_cast<std::int64_t>(rubles) * 100);
}

bool Contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

// Подписчик, который считает события
class CountingObserver : public OrderObserver {
public:
    CountingObserver() : count_(0) {
    }
    void OnOrderStatusChanged(const OrderEvent& event) override {
        (void)event;
        ++count_;
    }
    int Count() const {
        return count_;
    }
private:
    int count_;
};

// Выполнить одну строку ввода и показать результат
void Run(InputPipeline& pipeline, const std::string& line) {
    std::cout << "> " << line << "\n";
    CommandResult result = pipeline.Process(line);
    if (!result.text.empty()) {
        std::cout << (result.ok ? "" : "  ! ") << result.text << "\n";
    }
}

}  // namespace

// ======================================================================
// Работа №2: проверки
// ======================================================================
void RunLab2Checks() {
    g_checks = 0;
    g_failed = 0;
    SmartphoneFactory smartphoneFactory;
    LaptopFactory laptopFactory;

    Warehouse catalog(5);
    catalog.AddProduct(smartphoneFactory.Create({1, "Phone X", Rub(50000), Quantity(20), Weight(180)}));
    catalog.AddProduct(laptopFactory.Create({2, "Laptop Pro", Rub(90000), Quantity(30), Weight(1500)}));
    Product* phone = catalog.FindById(1);
    Product* laptop = catalog.FindById(2);

    // ---------- Стратегия: способы доставки ----------
    PrintSection("L2-1. Delivery strategies");
    CourierDelivery courier;
    PickupDelivery pickup;
    PostDelivery post;
    DeliveryRequest light;
    light.weightGrams = 5000;
    DeliveryRequest medium;
    medium.weightGrams = 15000;
    DeliveryRequest heavy;
    heavy.weightGrams = 25000;

    Check(courier.Cost(light).Kopecks() == 50000 && courier.MinDays() == 1 && courier.MaxDays() == 2,
          "courier: 500.00 RUB, 1-2 days");
    Check(pickup.Cost(heavy).Kopecks() == 0 && pickup.IsAvailable(heavy), "pickup: 0.00 RUB, no weight limit");
    Check(post.Cost(light).Kopecks() == 20000 && post.MinDays() == 5 && post.MaxDays() == 10,
          "post: 200.00 RUB, 5-10 days");
    Check(courier.IsAvailable(medium) && !courier.IsAvailable(heavy), "courier: up to 20 kg only");
    Check(post.IsAvailable(light) && !post.IsAvailable(medium), "post: up to 10 kg only");
    bool threw = false;
    try {
        courier.Cost(heavy);
    } catch (const std::exception&) {
        threw = true;
    }
    Check(threw, "unavailable delivery is an error, not a zero cost");

    // ---------- Прокси ----------
    PrintSection("L2-2. DeliveryProxy: availability, cache, log");
    MemorySink sink;
    DeliveryProxy proxy(courier, sink);
    proxy.Cost(light);
    Check(sink.Count() == 1 && Contains(sink.At(0), "CALCULATED"), "first request: CALCULATED, one log message");
    proxy.Cost(light);
    Check(sink.Count() == 2 && Contains(sink.At(1), "CACHE HIT"), "same weight: CACHE HIT, one more message");
    proxy.Cost(medium);
    Check(sink.Count() == 3 && Contains(sink.At(2), "CALCULATED") && proxy.CacheSize() == 2,
          "different weight is a different key: CALCULATED again");
    threw = false;
    try {
        proxy.Cost(heavy);
    } catch (const std::exception&) {
        threw = true;
    }
    Check(threw && sink.Count() == 4 && Contains(sink.At(3), "REFUSED") && proxy.CacheSize() == 2,
          "refusal: exception, REFUSED in log, cache not changed");
    Check(!proxy.IsAvailable(heavy) && proxy.IsAvailable(light) && sink.Count() == 6,
          "availability queries log one message each");
    proxy.SetRealDelivery(post);
    Check(proxy.CacheSize() == 0 && proxy.Cost(light).Kopecks() == 20000,
          "replacing the strategy clears the cache and uses the new tariff");

    // ---------- Акции ----------
    PrintSection("L2-3. Promotions (Strategy) and recalculation");
    Order order(1, "Ivan");
    order.AddItem(*phone, 2);
    order.AddItem(*laptop, 1);                       // 2 x 500.00 + 900.00 = 1900.00 (в тыс.)
    order.SetDelivery(courier);
    Check(order.ItemsTotal().Kopecks() == 19000000, "items total is price x quantity per line");
    Check(order.ApplyPromotion(PercentDiscountPromotion(10)), "percent discount applied");
    Check(order.ApplyPromotion(CashbackPromotion(5)), "cashback applied");
    Check(order.ApplyPromotion(FreeDeliveryPromotion()), "free delivery applied");
    Check(order.ApplyPromotion(GiftPromotion("Gift card")), "gift applied");
    Check(!order.ApplyPromotion(PercentDiscountPromotion(10)), "the same promotion is not applied twice");
    PriceCalculation first = order.Calculate();
    PriceCalculation second = order.Calculate();
    Check(first.discount.Kopecks() == 1900000, "10% of 190000.00 RUB is 19000.00 RUB");
    Check(first.cashback.Kopecks() == 855000, "cashback 5% of goods after discount");
    Check(first.deliveryCost.Kopecks() == 0 && order.ItemsTotal().Kopecks() == 19000000,
          "free delivery zeroes only the delivery cost");
    Check(first.ToPay().Kopecks() == 17100000, "cashback does not reduce the payment");
    Check(first.ToPay().Kopecks() == second.ToPay().Kopecks() && first.cashback.Kopecks() == second.cashback.Kopecks()
              && second.gifts.size() == 1,
          "recalculation gives the same result: no double cashback or gift");
    Check(Price::FromKopecks(9999).Percent(15).Kopecks() == 1500, "explicit rounding: 15% of 99.99 is 15.00 (half up)");

    // ---------- Наблюдатель и менеджер ----------
    PrintSection("L2-4. Observer, statuses and OrderManager");
    OrderManager manager(2);
    CountingObserver observer;
    Order& managed = manager.CreateOrder("Anna");
    managed.AddItem(*phone, 1);
    managed.SetDelivery(courier);
    Check(managed.Subscribe(observer) && !managed.Subscribe(observer), "subscription without duplicates");
    Check(managed.Pay() && observer.Count() == 1, "real transition notifies once");
    Check(!managed.Pay() && observer.Count() == 1, "repeated status: no change, no event");
    Check(manager.TotalTurnover().Kopecks() == 5050000, "turnover updated once (50000.00 goods + 500.00 courier = 50500.00)");
    threw = false;
    try {
        managed.Deliver();
    } catch (const std::exception&) {
        threw = true;
    }
    Check(threw && managed.Status() == OrderStatus::Paid, "invalid transition: error, status unchanged");
    phone->SetPrice(Rub(1));
    Check(managed.PaidAmount().Kopecks() == 5050000, "catalog change does not touch the paid amount");
    Check(managed.Cancel() && manager.TotalTurnover().Kopecks() == 0, "cancel after payment refunds the turnover");
    Check(!managed.Cancel() && manager.TotalTurnover().Kopecks() == 0 && manager.ActiveOrders() == 0,
          "repeated cancel changes nothing; active place is freed once");
    Check(managed.Unsubscribe(observer) && !managed.Unsubscribe(observer), "unsubscription works once");
    manager.CreateOrder("Boris");
    manager.CreateOrder("Cara");
    threw = false;
    try {
        manager.CreateOrder("Dan");
    } catch (const std::exception&) {
        threw = true;
    }
    Check(threw && manager.ActiveOrders() == 2, "active orders limit is enforced");

    std::cout << "\nLab 2 checks: " << (g_checks - g_failed) << " of " << g_checks << " passed\n";
}

// ======================================================================
// Работа №3: сценарии через ввод -> цепочка -> команда -> фасад
// ======================================================================
void RunLab3Demo() {
    ShopFacade facade(20, 10);
    InputPipeline pipeline(facade);

    PrintSection("L3-1. Creating products with factories #1 and viewing through the warehouse/iterator");
    Run(pipeline, "add product Smartphone \"Phone X\" 50000.00 10");
    Run(pipeline, "add product Laptop \"Laptop Pro\" 90000.00 5");
    Run(pipeline, "add product TShirt \"Basic T-Shirt\" 800.00 40");
    Run(pipeline, "add product Milk \"Milk 1L\" 90.50 100");
    Run(pipeline, "add product Bread \"Rye Bread\" 55 30");
    Run(pipeline, "show products");

    PrintSection("L3-2. Order: creation, separate payment, delivery through Proxy/Strategy/Observer");
    Run(pipeline, "create order \"Ivan Petrov\" 1:2 2:1 courier");
    Run(pipeline, "apply promo 1 percent");
    Run(pipeline, "apply promo 1 percent");
    Run(pipeline, "show order 1");
    Run(pipeline, "ship order 1");
    Run(pipeline, "confirm payment 1");
    Run(pipeline, "confirm payment 1");
    Run(pipeline, "ship order 1");
    Run(pipeline, "confirm delivery 1");
    Run(pipeline, "show products");
    Run(pipeline, "show stats");

    PrintSection("L3-3. Price and quantity changes: paid sum is stable, no negative availability");
    Run(pipeline, "create order \"Anna\" 3:5 pickup");
    Run(pipeline, "change price 3 999.00");
    Run(pipeline, "show order 2");
    Run(pipeline, "confirm payment 2");
    Run(pipeline, "change price 3 1.00");
    Run(pipeline, "show order 2");
    Run(pipeline, "change quantity 3 -36");
    Run(pipeline, "change quantity 3 -100");
    Run(pipeline, "change quantity 3 -35");
    Run(pipeline, "remove product 3");
    Run(pipeline, "transfer product 3 main branch");
    Run(pipeline, "show products");

    PrintSection("L3-4. Cancel before shipping: reservation restored once, statistics are correct");
    Run(pipeline, "cancel order 2");
    Run(pipeline, "cancel order 2");
    Run(pipeline, "show products");
    Run(pipeline, "show stats");
    Run(pipeline, "cancel order 1");

    PrintSection("L3-5. Several lines: if the second line is short, the first is not reserved");
    Run(pipeline, "create order \"Boris\" 4:10 5:1000 post");
    Run(pipeline, "show products");
    Run(pipeline, "show orders");

    PrintSection("L3-6. Delivery events: calculation, cache hit, refusal (simple sink)");
    Run(pipeline, "change quantity 2 +40");
    Run(pipeline, "create order \"Dan\" 2:13 post");
    Run(pipeline, "create order \"Dan\" 2:13 courier");
    Run(pipeline, "create order \"Eve\" 2:13 courier");
    Run(pipeline, "show orders");

    PrintSection("L3-7. Moving between warehouses and removal");
    Run(pipeline, "transfer product 5 main branch");
    Run(pipeline, "transfer product 5 main branch");
    Run(pipeline, "transfer product 5 branch main");
    Run(pipeline, "remove product 4");
    Run(pipeline, "show products");

    PrintSection("L3-8. Unknown input, wrong arguments, missing IDs, repeats, unavailable delivery");
    Run(pipeline, "make coffee");
    Run(pipeline, "add product Spaceship \"X\" 10 1");
    Run(pipeline, "add product Milk \"Milk\" abc 1");
    Run(pipeline, "add product Milk \"Milk\" -5 1");
    Run(pipeline, "add product Milk \"Unclosed 10 1");
    Run(pipeline, "change price 99 10.00");
    Run(pipeline, "change price abc 10.00");
    Run(pipeline, "change quantity 1 x");
    Run(pipeline, "create order \"Cara\" 1:1 drone");
    Run(pipeline, "create order \"Cara\" 1:0 pickup");
    Run(pipeline, "create order \"Cara\" 99:1 pickup");
    Run(pipeline, "ship order 99");
    Run(pipeline, "confirm payment 99");
    Run(pipeline, "show order");
    Run(pipeline, "transfer product 1 main nowhere");
    Run(pipeline, "show orders");

    std::cout << "\n(Orders that were refused above were not created: see 'show orders' and 'show products'.)\n";
}

void RunAllDemos() {
    std::cout << "################ Lab 1 scenarios (repeated) ################\n";
    RunLab1Scenarios();
    std::cout << "\n################ Lab 2 checks (repeated) ################\n";
    RunLab2Checks();
    std::cout << "\n################ Lab 3 scenarios ################\n";
    RunLab3Demo();
}
