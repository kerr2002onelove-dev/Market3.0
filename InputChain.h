#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include "Command.h"
#include "ShopFacade.h"

bool Tokenize(const std::string& line, std::vector<std::string>& tokens, std::string& error);

bool ParseInt(const std::string& text, int& value);

bool ParseRubles(const std::string& text, std::int64_t& kopecks);

bool ParseOrderLine(const std::string& text, OrderLineRequest& line);

class InputHandler {
public:
    explicit InputHandler(ShopFacade& facade);
    virtual ~InputHandler();

    void SetNext(InputHandler* next);
    CommandResult Handle(const std::vector<std::string>& tokens);

protected:
    virtual bool Recognizes(const std::vector<std::string>& tokens) const = 0;
    virtual std::unique_ptr<Command> BuildCommand(const std::vector<std::string>& tokens, std::string& error) = 0;

    ShopFacade& facade_;

private:
    InputHandler* next_;
};

class ProductCommandHandler : public InputHandler {
public:
    explicit ProductCommandHandler(ShopFacade& facade);
protected:
    bool Recognizes(const std::vector<std::string>& tokens) const override;
    std::unique_ptr<Command> BuildCommand(const std::vector<std::string>& tokens, std::string& error) override;
};

class OrderCommandHandler : public InputHandler {
public:
    explicit OrderCommandHandler(ShopFacade& facade);
protected:
    bool Recognizes(const std::vector<std::string>& tokens) const override;
    std::unique_ptr<Command> BuildCommand(const std::vector<std::string>& tokens, std::string& error) override;
};

class InfoCommandHandler : public InputHandler {
public:
    explicit InfoCommandHandler(ShopFacade& facade);
protected:
    bool Recognizes(const std::vector<std::string>& tokens) const override;
    std::unique_ptr<Command> BuildCommand(const std::vector<std::string>& tokens, std::string& error) override;
};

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
