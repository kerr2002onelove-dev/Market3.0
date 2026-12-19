#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include "Command.h"
#include "ShopFacade.h"

// ---------- Разбор ввода (простые функции) ----------

// Делит строку на слова. Слова в двойных кавычках считаются одним словом.
// false и текст ошибки, если кавычка не закрыта.
bool Tokenize(const std::string& line, std::vector<std::string>& tokens, std::string& error);

// Целое число с необязательным знаком + или -. false при любых лишних символах или переполнении.
bool ParseInt(const std::string& text, int& value);

// Деньги в рублях: "1000", "1000.5", "1000.50". Результат в копейках. Знак и лишние символы запрещены.
// Это явная граница приложения: дальше по системе деньги живут только как Price (целые копейки).
bool ParseRubles(const std::string& text, std::int64_t& kopecks);

// Строка вида "ID:количество"
bool ParseOrderLine(const std::string& text, OrderLineRequest& line);

// ---------- Цепочка обязанностей ----------
// Каждый обработчик узнаёт СВОЮ группу команд и, если команда не его, передаёт её следующему.
// Различаем три исхода:
//   1) команда не распознана никем       -> "Unknown command"
//   2) команда распознана, аргументы неверны -> "Invalid arguments" + как правильно (торговая операция не выполняется)
//   3) команда распознана, аргументы верны   -> создаётся объект команды и выполняется
class InputHandler {
public:
    explicit InputHandler(ShopFacade& facade);
    virtual ~InputHandler();

    void SetNext(InputHandler* next);
    CommandResult Handle(const std::vector<std::string>& tokens);

protected:
    // Распознаёт ли обработчик эту команду (по первым словам)
    virtual bool Recognizes(const std::vector<std::string>& tokens) const = 0;
    // Проверяет аргументы и создаёт команду. nullptr и текст в error, если аргументы неверны.
    virtual std::unique_ptr<Command> BuildCommand(const std::vector<std::string>& tokens, std::string& error) = 0;

    ShopFacade& facade_;

private:
    InputHandler* next_;
};

// Товарные команды: add product, change price, change quantity, transfer product, remove product
class ProductCommandHandler : public InputHandler {
public:
    explicit ProductCommandHandler(ShopFacade& facade);
protected:
    bool Recognizes(const std::vector<std::string>& tokens) const override;
    std::unique_ptr<Command> BuildCommand(const std::vector<std::string>& tokens, std::string& error) override;
};

// Заказные команды: create order, apply promo, confirm payment, ship order, confirm delivery, cancel order
class OrderCommandHandler : public InputHandler {
public:
    explicit OrderCommandHandler(ShopFacade& facade);
protected:
    bool Recognizes(const std::vector<std::string>& tokens) const override;
    std::unique_ptr<Command> BuildCommand(const std::vector<std::string>& tokens, std::string& error) override;
};

// Информационные команды: show products, show orders, show order, show stats, help
class InfoCommandHandler : public InputHandler {
public:
    explicit InfoCommandHandler(ShopFacade& facade);
protected:
    bool Recognizes(const std::vector<std::string>& tokens) const override;
    std::unique_ptr<Command> BuildCommand(const std::vector<std::string>& tokens, std::string& error) override;
};

// Весь путь одной строки ввода: ввод -> цепочка -> команда -> фасад
class InputPipeline {
public:
    explicit InputPipeline(ShopFacade& facade);
    InputPipeline(const InputPipeline&) = delete;
    InputPipeline& operator=(const InputPipeline&) = delete;

    CommandResult Process(const std::string& line);

private:
    ProductCommandHandler products_;
    OrderCommandHandler orders_;
    InfoCommandHandler info_;
};
