#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "ShopFacade.h"

// Результат выполнения команды: успех или неудача и текст для пользователя
struct CommandResult {
    bool ok;
    std::string text;

    static CommandResult Ok(const std::string& text);
    static CommandResult Failure(const std::string& text);
};

// Команда (паттерн "Команда"): каждое действие пользователя - объект.
// Параметры команды хранятся в её полях, получатель - фасад.
class Command {
public:
    virtual ~Command();
    virtual std::string Name() const = 0;
    virtual CommandResult Execute() = 0;
};

// ---------- Товары ----------
class AddProductCommand : public Command {
public:
    AddProductCommand(ShopFacade& facade, const std::string& type, const std::string& name,
                      std::int64_t priceKopecks, int quantity);
    std::string Name() const override;
    CommandResult Execute() override;
private:
    ShopFacade& facade_;
    std::string type_;
    std::string name_;
    std::int64_t priceKopecks_;
    int quantity_;
};

class ChangePriceCommand : public Command {
public:
    ChangePriceCommand(ShopFacade& facade, int id, std::int64_t priceKopecks);
    std::string Name() const override;
    CommandResult Execute() override;
private:
    ShopFacade& facade_;
    int id_;
    std::int64_t priceKopecks_;
};

class ChangeQuantityCommand : public Command {
public:
    ChangeQuantityCommand(ShopFacade& facade, int id, int delta);
    std::string Name() const override;
    CommandResult Execute() override;
private:
    ShopFacade& facade_;
    int id_;
    int delta_;
};

class TransferProductCommand : public Command {
public:
    TransferProductCommand(ShopFacade& facade, int id, const std::string& from, const std::string& to);
    std::string Name() const override;
    CommandResult Execute() override;
private:
    ShopFacade& facade_;
    int id_;
    std::string from_;
    std::string to_;
};

class RemoveProductCommand : public Command {
public:
    RemoveProductCommand(ShopFacade& facade, int id);
    std::string Name() const override;
    CommandResult Execute() override;
private:
    ShopFacade& facade_;
    int id_;
};

// ---------- Заказы ----------
class CreateOrderCommand : public Command {
public:
    CreateOrderCommand(ShopFacade& facade, const std::string& customer,
                       const std::vector<OrderLineRequest>& lines, const std::string& delivery);
    std::string Name() const override;
    CommandResult Execute() override;
private:
    ShopFacade& facade_;
    std::string customer_;
    std::vector<OrderLineRequest> lines_;
    std::string delivery_;
};

class ApplyPromoCommand : public Command {
public:
    ApplyPromoCommand(ShopFacade& facade, int orderId, const std::string& promotion);
    std::string Name() const override;
    CommandResult Execute() override;
private:
    ShopFacade& facade_;
    int orderId_;
    std::string promotion_;
};

class ConfirmPaymentCommand : public Command {
public:
    ConfirmPaymentCommand(ShopFacade& facade, int orderId);
    std::string Name() const override;
    CommandResult Execute() override;
private:
    ShopFacade& facade_;
    int orderId_;
};

class ShipOrderCommand : public Command {
public:
    ShipOrderCommand(ShopFacade& facade, int orderId);
    std::string Name() const override;
    CommandResult Execute() override;
private:
    ShopFacade& facade_;
    int orderId_;
};

class ConfirmDeliveryCommand : public Command {
public:
    ConfirmDeliveryCommand(ShopFacade& facade, int orderId);
    std::string Name() const override;
    CommandResult Execute() override;
private:
    ShopFacade& facade_;
    int orderId_;
};

class CancelOrderCommand : public Command {
public:
    CancelOrderCommand(ShopFacade& facade, int orderId);
    std::string Name() const override;
    CommandResult Execute() override;
private:
    ShopFacade& facade_;
    int orderId_;
};

// ---------- Просмотр ----------
class ShowProductsCommand : public Command {
public:
    explicit ShowProductsCommand(ShopFacade& facade);
    std::string Name() const override;
    CommandResult Execute() override;
private:
    ShopFacade& facade_;
};

class ShowOrdersCommand : public Command {
public:
    explicit ShowOrdersCommand(ShopFacade& facade);
    std::string Name() const override;
    CommandResult Execute() override;
private:
    ShopFacade& facade_;
};

class ShowOrderCommand : public Command {
public:
    ShowOrderCommand(ShopFacade& facade, int orderId);
    std::string Name() const override;
    CommandResult Execute() override;
private:
    ShopFacade& facade_;
    int orderId_;
};

class ShowStatsCommand : public Command {
public:
    explicit ShowStatsCommand(ShopFacade& facade);
    std::string Name() const override;
    CommandResult Execute() override;
private:
    ShopFacade& facade_;
};

class HelpCommand : public Command {
public:
    explicit HelpCommand(ShopFacade& facade);
    std::string Name() const override;
    CommandResult Execute() override;
private:
    ShopFacade& facade_;
};
