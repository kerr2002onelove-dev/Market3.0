#include "Command.h"

CommandResult CommandResult::Ok(const std::string& text) {
    CommandResult result;
    result.ok = true;
    result.text = text;
    return result;
}

CommandResult CommandResult::Failure(const std::string& text) {
    CommandResult result;
    result.ok = false;
    result.text = text;
    return result;
}

Command::~Command() {
}

AddProductCommand::AddProductCommand(ShopFacade& facade, const std::string& type, const std::string& name,
                                     std::int64_t priceKopecks, int quantity)
    : facade_(facade), type_(type), name_(name), priceKopecks_(priceKopecks), quantity_(quantity) {
}

std::string AddProductCommand::Name() const {
    return "add product";
}

// Выполнение: команда только вызывает фасад. Исключения (ошибки) перехватывает обработчик ввода.
CommandResult AddProductCommand::Execute() {
    return CommandResult::Ok(facade_.AddProduct(type_, name_, priceKopecks_, quantity_));
}

ChangePriceCommand::ChangePriceCommand(ShopFacade& facade, int id, std::int64_t priceKopecks)
    : facade_(facade), id_(id), priceKopecks_(priceKopecks) {
}

std::string ChangePriceCommand::Name() const {
    return "change price";
}

// Выполнение: команда только вызывает фасад. Исключения (ошибки) перехватывает обработчик ввода.
CommandResult ChangePriceCommand::Execute() {
    return CommandResult::Ok(facade_.ChangePrice(id_, priceKopecks_));
}

ChangeQuantityCommand::ChangeQuantityCommand(ShopFacade& facade, int id, int delta)
    : facade_(facade), id_(id), delta_(delta) {
}

std::string ChangeQuantityCommand::Name() const {
    return "change quantity";
}

// Выполнение: команда только вызывает фасад. Исключения (ошибки) перехватывает обработчик ввода.
CommandResult ChangeQuantityCommand::Execute() {
    return CommandResult::Ok(facade_.ChangeQuantity(id_, delta_));
}

TransferProductCommand::TransferProductCommand(ShopFacade& facade, int id, const std::string& from,
                                               const std::string& to)
    : facade_(facade), id_(id), from_(from), to_(to) {
}

std::string TransferProductCommand::Name() const {
    return "transfer product";
}

// Выполнение: команда только вызывает фасад. Исключения (ошибки) перехватывает обработчик ввода.
CommandResult TransferProductCommand::Execute() {
    return CommandResult::Ok(facade_.TransferProduct(id_, from_, to_));
}

RemoveProductCommand::RemoveProductCommand(ShopFacade& facade, int id)
    : facade_(facade), id_(id) {
}

std::string RemoveProductCommand::Name() const {
    return "remove product";
}

// Выполнение: команда только вызывает фасад. Исключения (ошибки) перехватывает обработчик ввода.
CommandResult RemoveProductCommand::Execute() {
    return CommandResult::Ok(facade_.RemoveProduct(id_));
}

CreateOrderCommand::CreateOrderCommand(ShopFacade& facade, const std::string& customer,
                                       const std::vector<OrderLineRequest>& lines, const std::string& delivery)
    : facade_(facade), customer_(customer), lines_(lines), delivery_(delivery) {
}

std::string CreateOrderCommand::Name() const {
    return "create order";
}

// Выполнение: команда только вызывает фасад. Исключения (ошибки) перехватывает обработчик ввода.
CommandResult CreateOrderCommand::Execute() {
    return CommandResult::Ok(facade_.CreateOrder(customer_, lines_, delivery_));
}

ApplyPromoCommand::ApplyPromoCommand(ShopFacade& facade, int orderId, const std::string& promotion)
    : facade_(facade), orderId_(orderId), promotion_(promotion) {
}

std::string ApplyPromoCommand::Name() const {
    return "apply promo";
}

// Выполнение: команда только вызывает фасад. Исключения (ошибки) перехватывает обработчик ввода.
CommandResult ApplyPromoCommand::Execute() {
    return CommandResult::Ok(facade_.ApplyPromo(orderId_, promotion_));
}

ConfirmPaymentCommand::ConfirmPaymentCommand(ShopFacade& facade, int orderId)
    : facade_(facade), orderId_(orderId) {
}

std::string ConfirmPaymentCommand::Name() const {
    return "confirm payment";
}

// Выполнение: команда только вызывает фасад. Исключения (ошибки) перехватывает обработчик ввода.
CommandResult ConfirmPaymentCommand::Execute() {
    return CommandResult::Ok(facade_.ConfirmPayment(orderId_));
}

ShipOrderCommand::ShipOrderCommand(ShopFacade& facade, int orderId)
    : facade_(facade), orderId_(orderId) {
}

std::string ShipOrderCommand::Name() const {
    return "ship order";
}

// Выполнение: команда только вызывает фасад. Исключения (ошибки) перехватывает обработчик ввода.
CommandResult ShipOrderCommand::Execute() {
    return CommandResult::Ok(facade_.ShipOrder(orderId_));
}

ConfirmDeliveryCommand::ConfirmDeliveryCommand(ShopFacade& facade, int orderId)
    : facade_(facade), orderId_(orderId) {
}

std::string ConfirmDeliveryCommand::Name() const {
    return "confirm delivery";
}

// Выполнение: команда только вызывает фасад. Исключения (ошибки) перехватывает обработчик ввода.
CommandResult ConfirmDeliveryCommand::Execute() {
    return CommandResult::Ok(facade_.ConfirmDelivery(orderId_));
}

CancelOrderCommand::CancelOrderCommand(ShopFacade& facade, int orderId)
    : facade_(facade), orderId_(orderId) {
}

std::string CancelOrderCommand::Name() const {
    return "cancel order";
}

// Выполнение: команда только вызывает фасад. Исключения (ошибки) перехватывает обработчик ввода.
CommandResult CancelOrderCommand::Execute() {
    return CommandResult::Ok(facade_.CancelOrder(orderId_));
}

ShowProductsCommand::ShowProductsCommand(ShopFacade& facade) : facade_(facade) {
}

std::string ShowProductsCommand::Name() const {
    return "show products";
}

// Выполнение: команда только вызывает фасад. Исключения (ошибки) перехватывает обработчик ввода.
CommandResult ShowProductsCommand::Execute() {
    return CommandResult::Ok(facade_.ShowProducts());
}

ShowOrdersCommand::ShowOrdersCommand(ShopFacade& facade) : facade_(facade) {
}

std::string ShowOrdersCommand::Name() const {
    return "show orders";
}

// Выполнение: команда только вызывает фасад. Исключения (ошибки) перехватывает обработчик ввода.
CommandResult ShowOrdersCommand::Execute() {
    return CommandResult::Ok(facade_.ShowOrders());
}

ShowOrderCommand::ShowOrderCommand(ShopFacade& facade, int orderId)
    : facade_(facade), orderId_(orderId) {
}

std::string ShowOrderCommand::Name() const {
    return "show order";
}

// Выполнение: команда только вызывает фасад. Исключения (ошибки) перехватывает обработчик ввода.
CommandResult ShowOrderCommand::Execute() {
    return CommandResult::Ok(facade_.ShowOrder(orderId_));
}

ShowStatsCommand::ShowStatsCommand(ShopFacade& facade) : facade_(facade) {
}

std::string ShowStatsCommand::Name() const {
    return "show stats";
}

// Выполнение: команда только вызывает фасад. Исключения (ошибки) перехватывает обработчик ввода.
CommandResult ShowStatsCommand::Execute() {
    return CommandResult::Ok(facade_.ShowStats());
}

HelpCommand::HelpCommand(ShopFacade& facade) : facade_(facade) {
}

std::string HelpCommand::Name() const {
    return "help";
}

// Выполнение: команда только вызывает фасад. Исключения (ошибки) перехватывает обработчик ввода.
CommandResult HelpCommand::Execute() {
    return CommandResult::Ok(facade_.Help());
}

