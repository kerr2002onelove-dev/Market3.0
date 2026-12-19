#include "InputChain.h"
#include <climits>
#include <stdexcept>

// ======================= Разбор ввода =======================
bool Tokenize(const std::string& line, std::vector<std::string>& tokens, std::string& error) {
    tokens.clear();
    std::string current;
    bool inQuotes = false;
    bool hasToken = false;   // нужно, чтобы пустые кавычки "" тоже давали слово

    for (std::size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '"') {
            inQuotes = !inQuotes;
            hasToken = true;
        } else if ((c == ' ' || c == '\t') && !inQuotes) {
            if (hasToken) {
                tokens.push_back(current);
                current.clear();
                hasToken = false;
            }
        } else {
            current += c;
            hasToken = true;
        }
    }
    if (inQuotes) {
        error = "Unclosed quotation mark";
        return false;
    }
    if (hasToken) {
        tokens.push_back(current);
    }
    return true;
}

bool ParseInt(const std::string& text, int& value) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = (text[0] == '-');
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long result = 0;
    for (std::size_t i = start; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        result = result * 10 + (text[i] - '0');
        if (result > static_cast<long long>(INT_MAX) + 1) {
            return false;   // слишком большое число
        }
    }
    if (negative) {
        result = -result;
    }
    if (result > INT_MAX || result < INT_MIN) {
        return false;
    }
    value = static_cast<int>(result);
    return true;
}

bool ParseRubles(const std::string& text, std::int64_t& kopecks) {
    if (text.empty()) {
        return false;
    }
    std::int64_t rubles = 0;
    std::int64_t fraction = 0;
    std::size_t i = 0;
    std::size_t digits = 0;

    // рубли
    while (i < text.size() && text[i] >= '0' && text[i] <= '9') {
        rubles = rubles * 10 + (text[i] - '0');
        ++digits;
        ++i;
        if (digits > 12) {
            return false;   // слишком большая сумма
        }
    }
    if (digits == 0) {
        return false;
    }
    // копейки (необязательно): точка и 1-2 цифры
    if (i < text.size()) {
        if (text[i] != '.') {
            return false;
        }
        ++i;
        std::size_t fractionDigits = 0;
        while (i < text.size() && text[i] >= '0' && text[i] <= '9') {
            fraction = fraction * 10 + (text[i] - '0');
            ++fractionDigits;
            ++i;
        }
        if (i != text.size() || fractionDigits == 0 || fractionDigits > 2) {
            return false;
        }
        if (fractionDigits == 1) {
            fraction *= 10;   // "1000.5" означает 50 копеек
        }
    }
    kopecks = rubles * 100 + fraction;
    return true;
}

bool ParseOrderLine(const std::string& text, OrderLineRequest& line) {
    std::size_t colon = text.find(':');
    if (colon == std::string::npos) {
        return false;
    }
    int id = 0;
    int quantity = 0;
    if (!ParseInt(text.substr(0, colon), id) || !ParseInt(text.substr(colon + 1), quantity)) {
        return false;
    }
    if (id <= 0 || quantity <= 0) {
        return false;
    }
    line.productId = id;
    line.quantity = quantity;
    return true;
}

// ======================= Вспомогательное для обработчиков =======================
static bool Is(const std::vector<std::string>& tokens, const std::string& first, const std::string& second) {
    return tokens.size() >= 2 && tokens[0] == first && tokens[1] == second;
}

static bool IsDeliveryName(const std::string& name) {
    return name == "courier" || name == "pickup" || name == "post";
}

static bool IsWarehouseName(const std::string& name) {
    return name == "main" || name == "branch";
}

static bool IsProductType(const std::string& type) {
    return type == "Smartphone" || type == "Laptop" || type == "TShirt"
           || type == "Jacket" || type == "Milk" || type == "Bread";
}

static bool IsPromotionName(const std::string& name) {
    return name == "percent" || name == "cashback" || name == "gift" || name == "freedelivery";
}

// ======================= InputHandler (общая часть цепочки) =======================
InputHandler::InputHandler(ShopFacade& facade) : facade_(facade), next_(nullptr) {
}

InputHandler::~InputHandler() {
}

void InputHandler::SetNext(InputHandler* next) {
    next_ = next;
}

CommandResult InputHandler::Handle(const std::vector<std::string>& tokens) {
    if (Recognizes(tokens)) {
        std::string error;
        std::unique_ptr<Command> command = BuildCommand(tokens, error);
        if (!command) {
            // Команда известна, но аргументы неверны: торговая операция НЕ выполняется
            return CommandResult::Failure("Invalid arguments: " + error);
        }
        try {
            return command->Execute();
        } catch (const std::exception& e) {
            return CommandResult::Failure(std::string("Error: ") + e.what());
        }
    }
    if (next_ != nullptr) {
        return next_->Handle(tokens);
    }
    return CommandResult::Failure("Unknown command: '" + tokens[0] + "'. Type 'help' to see the commands.");
}

// ======================= Товарные команды =======================
ProductCommandHandler::ProductCommandHandler(ShopFacade& facade) : InputHandler(facade) {
}

bool ProductCommandHandler::Recognizes(const std::vector<std::string>& tokens) const {
    return Is(tokens, "add", "product") || Is(tokens, "change", "price") || Is(tokens, "change", "quantity")
           || Is(tokens, "transfer", "product") || Is(tokens, "remove", "product");
}

std::unique_ptr<Command> ProductCommandHandler::BuildCommand(const std::vector<std::string>& tokens,
                                                             std::string& error) {
    if (Is(tokens, "add", "product")) {
        // add product <Type> "<name>" <price> <quantity>
        std::string usage = "expected: add product <Type> \"<name>\" <price> <quantity>";
        if (tokens.size() != 6) {
            error = usage;
            return nullptr;
        }
        if (!IsProductType(tokens[2])) {
            error = "unknown type '" + tokens[2] + "' (Smartphone, Laptop, TShirt, Jacket, Milk or Bread)";
            return nullptr;
        }
        if (tokens[3].empty()) {
            error = "product name must not be empty";
            return nullptr;
        }
        std::int64_t kopecks = 0;
        if (!ParseRubles(tokens[4], kopecks)) {
            error = "price '" + tokens[4] + "' is not a valid amount in rubles (example: 1000.00)";
            return nullptr;
        }
        int quantity = 0;
        if (!ParseInt(tokens[5], quantity) || quantity < 0) {
            error = "quantity '" + tokens[5] + "' must be a whole number, zero or more";
            return nullptr;
        }
        return std::unique_ptr<Command>(new AddProductCommand(facade_, tokens[2], tokens[3], kopecks, quantity));
    }

    if (Is(tokens, "change", "price")) {
        std::string usage = "expected: change price <ID> <new price>";
        if (tokens.size() != 4) {
            error = usage;
            return nullptr;
        }
        int id = 0;
        std::int64_t kopecks = 0;
        if (!ParseInt(tokens[2], id)) {
            error = "ID '" + tokens[2] + "' must be a whole number";
            return nullptr;
        }
        if (!ParseRubles(tokens[3], kopecks)) {
            error = "price '" + tokens[3] + "' is not a valid amount in rubles (example: 1000.00)";
            return nullptr;
        }
        return std::unique_ptr<Command>(new ChangePriceCommand(facade_, id, kopecks));
    }

    if (Is(tokens, "change", "quantity")) {
        std::string usage = "expected: change quantity <ID> <+delta or -delta>";
        if (tokens.size() != 4) {
            error = usage;
            return nullptr;
        }
        int id = 0;
        int delta = 0;
        if (!ParseInt(tokens[2], id)) {
            error = "ID '" + tokens[2] + "' must be a whole number";
            return nullptr;
        }
        if (!ParseInt(tokens[3], delta)) {
            error = "delta '" + tokens[3] + "' must be a whole number (example: -5 or +10)";
            return nullptr;
        }
        return std::unique_ptr<Command>(new ChangeQuantityCommand(facade_, id, delta));
    }

    if (Is(tokens, "transfer", "product")) {
        std::string usage = "expected: transfer product <ID> <from> <to>";
        if (tokens.size() != 5) {
            error = usage;
            return nullptr;
        }
        int id = 0;
        if (!ParseInt(tokens[2], id)) {
            error = "ID '" + tokens[2] + "' must be a whole number";
            return nullptr;
        }
        if (!IsWarehouseName(tokens[3]) || !IsWarehouseName(tokens[4])) {
            error = "warehouse names are 'main' and 'branch'";
            return nullptr;
        }
        return std::unique_ptr<Command>(new TransferProductCommand(facade_, id, tokens[3], tokens[4]));
    }

    // remove product <ID>
    if (tokens.size() != 3) {
        error = "expected: remove product <ID>";
        return nullptr;
    }
    int id = 0;
    if (!ParseInt(tokens[2], id)) {
        error = "ID '" + tokens[2] + "' must be a whole number";
        return nullptr;
    }
    return std::unique_ptr<Command>(new RemoveProductCommand(facade_, id));
}

// ======================= Заказные команды =======================
OrderCommandHandler::OrderCommandHandler(ShopFacade& facade) : InputHandler(facade) {
}

bool OrderCommandHandler::Recognizes(const std::vector<std::string>& tokens) const {
    return Is(tokens, "create", "order") || Is(tokens, "apply", "promo") || Is(tokens, "confirm", "payment")
           || Is(tokens, "ship", "order") || Is(tokens, "confirm", "delivery") || Is(tokens, "cancel", "order");
}

std::unique_ptr<Command> OrderCommandHandler::BuildCommand(const std::vector<std::string>& tokens,
                                                           std::string& error) {
    if (Is(tokens, "create", "order")) {
        // create order "<client>" <ID>:<qty> ... <delivery>
        std::string usage = "expected: create order \"<client>\" <ID>:<quantity> [...] <courier|pickup|post>";
        if (tokens.size() < 5) {
            error = usage;
            return nullptr;
        }
        const std::string& customer = tokens[2];
        const std::string& delivery = tokens[tokens.size() - 1];
        if (customer.empty()) {
            error = "client name must not be empty";
            return nullptr;
        }
        if (!IsDeliveryName(delivery)) {
            error = "last word must be a delivery: courier, pickup or post (got '" + delivery + "')";
            return nullptr;
        }
        std::vector<OrderLineRequest> lines;
        for (std::size_t i = 3; i + 1 < tokens.size(); ++i) {
            OrderLineRequest line;
            if (!ParseOrderLine(tokens[i], line)) {
                error = "line '" + tokens[i] + "' must look like <product ID>:<quantity>, both positive (example: 1:2)";
                return nullptr;
            }
            lines.push_back(line);
        }
        return std::unique_ptr<Command>(new CreateOrderCommand(facade_, customer, lines, delivery));
    }

    if (Is(tokens, "apply", "promo")) {
        if (tokens.size() != 4) {
            error = "expected: apply promo <order ID> <percent|cashback|gift|freedelivery>";
            return nullptr;
        }
        int orderId = 0;
        if (!ParseInt(tokens[2], orderId)) {
            error = "order ID '" + tokens[2] + "' must be a whole number";
            return nullptr;
        }
        if (!IsPromotionName(tokens[3])) {
            error = "promotion must be percent, cashback, gift or freedelivery (got '" + tokens[3] + "')";
            return nullptr;
        }
        return std::unique_ptr<Command>(new ApplyPromoCommand(facade_, orderId, tokens[3]));
    }

    // Остальные четыре команды: <две команды слова> <order ID>
    if (tokens.size() != 3) {
        error = "expected: " + tokens[0] + " " + tokens[1] + " <order ID>";
        return nullptr;
    }
    int orderId = 0;
    if (!ParseInt(tokens[2], orderId)) {
        error = "order ID '" + tokens[2] + "' must be a whole number";
        return nullptr;
    }
    if (Is(tokens, "confirm", "payment")) {
        return std::unique_ptr<Command>(new ConfirmPaymentCommand(facade_, orderId));
    }
    if (Is(tokens, "ship", "order")) {
        return std::unique_ptr<Command>(new ShipOrderCommand(facade_, orderId));
    }
    if (Is(tokens, "confirm", "delivery")) {
        return std::unique_ptr<Command>(new ConfirmDeliveryCommand(facade_, orderId));
    }
    return std::unique_ptr<Command>(new CancelOrderCommand(facade_, orderId));
}

// ======================= Информационные команды =======================
InfoCommandHandler::InfoCommandHandler(ShopFacade& facade) : InputHandler(facade) {
}

bool InfoCommandHandler::Recognizes(const std::vector<std::string>& tokens) const {
    return Is(tokens, "show", "products") || Is(tokens, "show", "orders") || Is(tokens, "show", "order")
           || Is(tokens, "show", "stats") || tokens[0] == "help";
}

std::unique_ptr<Command> InfoCommandHandler::BuildCommand(const std::vector<std::string>& tokens,
                                                          std::string& error) {
    if (tokens[0] == "help") {
        if (tokens.size() != 1) {
            error = "expected: help";
            return nullptr;
        }
        return std::unique_ptr<Command>(new HelpCommand(facade_));
    }
    if (Is(tokens, "show", "order")) {
        if (tokens.size() != 3) {
            error = "expected: show order <order ID>";
            return nullptr;
        }
        int orderId = 0;
        if (!ParseInt(tokens[2], orderId)) {
            error = "order ID '" + tokens[2] + "' must be a whole number";
            return nullptr;
        }
        return std::unique_ptr<Command>(new ShowOrderCommand(facade_, orderId));
    }
    // show products / show orders / show stats: без аргументов
    if (tokens.size() != 2) {
        error = "expected: " + tokens[0] + " " + tokens[1] + " (no arguments)";
        return nullptr;
    }
    if (Is(tokens, "show", "products")) {
        return std::unique_ptr<Command>(new ShowProductsCommand(facade_));
    }
    if (Is(tokens, "show", "orders")) {
        return std::unique_ptr<Command>(new ShowOrdersCommand(facade_));
    }
    return std::unique_ptr<Command>(new ShowStatsCommand(facade_));
}

// ======================= Конвейер =======================
InputPipeline::InputPipeline(ShopFacade& facade)
    : products_(facade), orders_(facade), info_(facade) {
    // Цепочка: товарные -> заказные -> информационные
    products_.SetNext(&orders_);
    orders_.SetNext(&info_);
}

CommandResult InputPipeline::Process(const std::string& line) {
    std::vector<std::string> tokens;
    std::string error;
    if (!Tokenize(line, tokens, error)) {
        return CommandResult::Failure("Invalid input: " + error);
    }
    if (tokens.empty()) {
        return CommandResult::Ok("");   // пустая строка: ничего не делаем
    }
    return products_.Handle(tokens);
}
