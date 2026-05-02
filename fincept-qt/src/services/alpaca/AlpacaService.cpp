#include "AlpacaService.h"
#include <QDebug>
#include <QJsonDocument>
#include <QUrl>
#include <QUrlQuery>
#include <QCryptographicHash>
#include <QDateTime>

namespace fincept::services::alpaca {

AlpacaMarketDataService::AlpacaMarketDataService(AlpacaEnvironment env, QObject* parent)
    : QObject(parent)
    , m_environment(env)
    , m_network_manager(new QNetworkAccessManager(this)) {

    m_base_url = getBaseUrl();
}

QString AlpacaMarketDataService::getBaseUrl() const {
    switch (m_environment) {
        case AlpacaEnvironment::PAPER:
            return "https://paper-api.alpaca.markets";
        case AlpacaEnvironment::LIVE:
            return "https://api.alpaca.markets";
        default:
            return "https://paper-api.alpaca.markets";
    }
}

void AlpacaMarketDataService::configure(const QString& api_key, const QString& api_secret) {
    m_api_key = api_key;
    m_api_secret = api_secret;
    qDebug() << "Alpaca Market Data configured for:" << getBaseUrl();
}

void AlpacaMarketDataService::getLatestQuote(const QString& symbol,
                                             std::function<void(const AlpacaQuote&)> callback) {
    QUrlQuery params;
    params.addQueryItem("symbols", symbol);

    sendRequest("/v2/stocks/quotes/latest", params, [callback, this](const QJsonObject& response) {
        if (response.contains("quotes")) {
            QJsonObject quotes = response["quotes"].toObject();
            if (quotes.contains(symbol)) {
                AlpacaQuote quote = parseQuote(quotes[symbol].toObject());
                emit quoteReceived(quote);
                callback(quote);
                return;
            }
        }
        emit errorOccurred("Quote not found for " + symbol);
        AlpacaQuote empty;
        callback(empty);
    });
}

void AlpacaMarketDataService::getLatestBar(const QString& symbol,
                                            std::function<void(const AlpacaBar&)> callback) {
    sendRequest("/v2/stocks/" + symbol + "/latest", QUrlQuery(), [callback](const QJsonObject& response) {
        if (response.contains("bar")) {
            AlpacaBar bar = parseBar(response["bar"].toObject());
            callback(bar);
            return;
        }
        AlpacaBar empty;
        callback(empty);
    });
}

void AlpacaMarketDataService::getBars(const QString& symbol,
                                       const QString& timeframe,
                                       int limit,
                                       const QString& start,
                                       const QString& end,
                                       std::function<void(const QVector<AlpacaBar>&)> callback) {
    QUrlQuery params;
    params.addQueryItem("timeframe", timeframe);
    params.addQueryItem("limit", QString::number(limit));

    if (!start.isEmpty()) params.addQueryItem("start", start);
    if (!end.isEmpty()) params.addQueryItem("end", end);

    sendRequest("/v2/stocks/" + symbol + "/bars", params, [callback](const QJsonObject& response) {
        QVector<AlpacaBar> bars;

        if (response.contains("bars")) {
            for (const QJsonValue& v : response["bars"].toArray()) {
                bars.append(parseBar(v.toObject()));
            }
        }

        callback(bars);
    });
}

void AlpacaMarketDataService::getLatestBars(const QStringList& symbols,
                                             std::function<void(const QMap<QString, AlpacaBar>&)> callback) {
    QUrlQuery params;
    params.addQueryItem("symbols", symbols.join(","));

    sendRequest("/v2/stocks/latest bars", params, [callback](const QJsonObject& response) {
        QMap<QString, AlpacaBar> bars;

        if (response.contains("bars")) {
            for (const QJsonValue& v : response["bars"].toArray()) {
                QJsonObject obj = v.toObject();
                QString symbol = obj["symbol"].toString();
                bars[symbol] = parseBar(obj);
            }
        }

        callback(bars);
    });
}

void AlpacaMarketDataService::getSnapshots(const QStringList& symbols,
                                           std::function<void(const QMap<QString, QJsonObject>&)> callback) {
    QUrlQuery params;
    params.addQueryItem("symbols", symbols.join(","));

    sendRequest("/v2/stocks/snapshots", params, [callback](const QJsonObject& response) {
        QMap<QString, QJsonObject> snapshots;

        if (response.contains("snapshots")) {
            QJsonObject snaps = response["snapshots"].toObject();
            for (auto it = snaps.constBegin(); it != snaps.constEnd(); ++it) {
                snapshots[it.key()] = it.value().toObject();
            }
        }

        callback(snapshots);
    });
}

void AlpacaMarketDataService::getMultiBars(const QStringList& symbols,
                                           const QString& timeframe,
                                           int limit,
                                           std::function<void(const QMap<QString, QVector<AlpacaBar>>&)> callback) {
    QUrlQuery params;
    params.addQueryItem("symbols", symbols.join(","));
    params.addQueryItem("timeframe", timeframe);
    params.addQueryItem("limit", QString::number(limit));

    sendRequest("/v2/stocks/bars", params, [callback](const QJsonObject& response) {
        QMap<QString, QVector<AlpacaBar>> bars;

        if (response.contains("bars")) {
            QJsonObject bars_obj = response["bars"].toObject();
            for (auto it = bars_obj.constBegin(); it != bars_obj.constEnd(); ++it) {
                QVector<AlpacaBar> symbol_bars;
                for (const QJsonValue& v : it.value().toArray()) {
                    symbol_bars.append(parseBar(v.toObject()));
                }
                bars[it.key()] = symbol_bars;
            }
        }

        callback(bars);
    });
}

void AlpacaMarketDataService::sendRequest(const QString& endpoint,
                                          const QUrlQuery& params,
                                          std::function<void(const QJsonObject&)> callback) {
    QString url_str = m_base_url + "/v2" + endpoint;
    if (!params.isEmpty()) {
        url_str += "?" + params.toString(QUrl::FullyEncoded);
    }

    QUrl url(url_str);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("APCA-API-KEY-ID", m_api_key.toUtf8());
    request.setRawHeader("APCA-API-KEY-SECRET", m_api_secret.toUtf8());

    QNetworkReply* reply = m_network_manager->get(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply, callback]() {
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Alpaca API Error:" << reply->errorString();
            emit errorOccurred(reply->errorString());
            reply->deleteLater();
            return;
        }

        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        reply->deleteLater();

        callback(doc.object());
    });
}

AlpacaQuote AlpacaMarketDataService::parseQuote(const QJsonObject& json) {
    AlpacaQuote quote;
    quote.symbol = json["S"].toString();
    quote.bid_price = json["bp"].toDouble(0);
    quote.bid_size = json["bs"].toInt(0);
    quote.ask_price = json["ap"].toDouble(0);
    quote.ask_size = json["as"].toInt(0);
    quote.last_price = json["lp"].toDouble(0);
    quote.last_size = json["ls"].toInt(0);
    quote.timestamp = json["t"].toVariant().toLongLong();
    return quote;
}

AlpacaBar AlpacaMarketDataService::parseBar(const QJsonObject& json) {
    AlpacaBar bar;
    bar.timestamp = json["t"].toVariant().toLongLong();
    bar.open = json["o"].toDouble(0);
    bar.high = json["h"].toDouble(0);
    bar.low = json["l"].toDouble(0);
    bar.close = json["c"].toDouble(0);
    bar.volume = json["v"].toDouble(0);
    bar.vwap = json["vw"].toDouble(0);
    return bar;
}

AlpacaTradingService::AlpacaTradingService(AlpacaEnvironment env, QObject* parent)
    : QObject(parent)
    , m_environment(env)
    , m_network_manager(new QNetworkAccessManager(this)) {

    m_base_url = getBaseUrl();
    m_data_base_url = getDataUrl();
}

QString AlpacaTradingService::getBaseUrl() const {
    switch (m_environment) {
        case AlpacaEnvironment::PAPER:
            return "https://paper-api.alpaca.markets";
        case AlpacaEnvironment::LIVE:
            return "https://api.alpaca.markets";
        default:
            return "https://paper-api.alpaca.markets";
    }
}

QString AlpacaTradingService::getDataUrl() const {
    switch (m_environment) {
        case AlpacaEnvironment::PAPER:
            return "https://data.alpaca.markets";
        case AlpacaEnvironment::LIVE:
            return "https://data.alpaca.markets";
        default:
            return "https://data.alpaca.markets";
    }
}

void AlpacaTradingService::configure(const QString& api_key, const QString& api_secret) {
    m_api_key = api_key;
    m_api_secret = api_secret;
    qDebug() << "Alpaca Trading configured for:" << getBaseUrl();
}

void AlpacaTradingService::getAccount(std::function<void(const AlpacaAccount&)> callback) {
    sendGetRequest("/v2/account", QUrlQuery(), [callback](const QJsonObject& response) {
        AlpacaAccount account = parseAccount(response);
        callback(account);
    });
}

void AlpacaTradingService::getPositions(std::function<void(const QVector<AlpacaPosition>&)> callback) {
    sendGetRequest("/v2/positions", QUrlQuery(), [callback](const QJsonObject& response) {
        QVector<AlpacaPosition> positions;

        if (response.contains("positions")) {
            for (const QJsonValue& v : response["positions"].toArray()) {
                positions.append(parsePosition(v.toObject()));
            }
        }

        callback(positions);
    });
}

void AlpacaTradingService::getPosition(const QString& symbol,
                                      std::function<void(const AlpacaPosition&)> callback) {
    sendGetRequest("/v2/positions/" + symbol, QUrlQuery(), [callback](const QJsonObject& response) {
        if (response.contains("symbol")) {
            AlpacaPosition pos = parsePosition(response);
            callback(pos);
        }
        else {
            AlpacaPosition empty;
            callback(empty);
        }
    });
}

void AlpacaTradingService::getOrders(const QString& status,
                                    int limit,
                                    std::function<void(const QVector<AlpacaOrder>&)> callback) {
    QUrlQuery params;
    if (!status.isEmpty()) params.addQueryItem("status", status);
    params.addQueryItem("limit", QString::number(limit));

    sendGetRequest("/v2/orders", params, [callback](const QJsonObject& response) {
        QVector<AlpacaOrder> orders;

        if (response.contains("orders")) {
            for (const QJsonValue& v : response["orders"].toArray()) {
                orders.append(parseOrder(v.toObject()));
            }
        }

        callback(orders);
    });
}

void AlpacaTradingService::getOrder(const QString& order_id,
                                   std::function<void(const AlpacaOrder&)> callback) {
    sendGetRequest("/v2/orders/" + order_id, QUrlQuery(), [callback](const QJsonObject& response) {
        AlpacaOrder order = parseOrder(response);
        callback(order);
    });
}

void AlpacaTradingService::placeOrder(const QString& symbol,
                                      OrderSide side,
                                      double quantity,
                                      OrderType type,
                                      OrderTimeInForce time_in_force,
                                      double limit_price,
                                      double stop_price,
                                      std::function<void(const AlpacaOrder&)> callback) {
    QJsonObject payload;
    payload["symbol"] = symbol;
    payload["qty"] = QString::number(quantity, 'f', 4);
    payload["side"] = side == OrderSide::BUY ? "buy" : "sell";

    switch (type) {
        case OrderType::MARKET: payload["type"] = "market"; break;
        case OrderType::LIMIT: payload["type"] = "limit"; break;
        case OrderType::STOP: payload["type"] = "stop"; break;
        case OrderType::STOP_LIMIT: payload["type"] = "stop_limit"; break;
    }

    switch (time_in_force) {
        case OrderTimeInForce::DAY: payload["time_in_force"] = "day"; break;
        case OrderTimeInForce::GTC: payload["time_in_force"] = "gtc"; break;
        case OrderTimeInForce::IOC: payload["time_in_force"] = "ioc"; break;
        case OrderTimeInForce::FOK: payload["time_in_force"] = "fok"; break;
    }

    if (limit_price > 0) payload["limit_price"] = QString::number(limit_price, 'f', 2);
    if (stop_price > 0) payload["stop_price"] = QString::number(stop_price, 'f', 2);

    payload["client_order_id"] = QDateTime::currentMSecsSinceEpoch();

    sendSignedRequest("POST", "/v2/orders", payload, [this, callback](const QJsonObject& response) {
        if (response.contains("id")) {
            AlpacaOrder order = parseOrder(response);
            emit orderPlaced(order);
            callback(order);
        }
        else {
            qWarning() << "Order placement failed:" << response;
            AlpacaOrder empty;
            empty.status = OrderStatus::REJECTED;
            emit errorOccurred(response["message"].toString());
            callback(empty);
        }
    });
}

void AlpacaTradingService::cancelOrder(const QString& order_id,
                                       std::function<void(bool)> callback) {
    sendSignedRequest("DELETE", "/v2/orders/" + order_id, QJsonObject(), [callback](const QJsonObject& response) {
        if (response.isEmpty()) {
            callback(true);
        }
        else {
            callback(false);
        }
    });
}

void AlpacaTradingService::cancelAllOrders(std::function<void(bool)> callback) {
    sendSignedRequest("DELETE", "/v2/orders", QJsonObject(), [callback](const QJsonObject& response) {
        callback(response.isEmpty());
    });
}

void AlpacaTradingService::closePosition(const QString& symbol,
                                         std::function<void(const AlpacaOrder&)> callback) {
    sendSignedRequest("DELETE", "/v2/positions/" + symbol, QJsonObject(), [callback](const QJsonObject& response) {
        AlpacaOrder order;
        if (response.contains("id")) {
            order = parseOrder(response);
        }
        callback(order);
    });
}

void AlpacaTradingService::closeAllPositions(std::function<void(const QVector<AlpacaOrder>&)> callback) {
    sendSignedRequest("DELETE", "/v2/positions", QJsonObject(), [callback](const QJsonObject& response) {
        QVector<AlpacaOrder> orders;

        if (response.contains("positions")) {
            for (const QJsonValue& v : response["positions"].toArray()) {
                orders.append(parseOrder(v.toObject()));
            }
        }

        callback(orders);
    });
}

void AlpacaTradingService::sendSignedRequest(const QString& method,
                                             const QString& endpoint,
                                             const QJsonObject& payload,
                                             std::function<void(const QJsonObject&)> callback) {
    QString timestamp = QString::number(QDateTime::currentMSecsSinceEpoch());
    QString body = payload.isEmpty() ? "" : QJsonDocument(payload).toJson(QJsonDocument::Compact);

    QString signature = generateSignature(method, endpoint, timestamp, body);

    QUrl url(m_base_url + endpoint);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("APCA-API-KEY-ID", m_api_key.toUtf8());
    request.setRawHeader("APCA-API-KEY-SECRET", m_api_secret.toUtf8());
    request.setRawHeader("APCA-API-REQUEST-TIMESTAMP", timestamp.toUtf8());
    request.setRawHeader("APCA-API-SIGNATURE", signature.toUtf8());

    QNetworkReply* reply = nullptr;

    if (method == "POST") {
        reply = m_network_manager->post(request, body.toUtf8());
    }
    else if (method == "DELETE") {
        reply = m_network_manager->deleteResource(request);
    }
    else {
        reply = m_network_manager->get(request);
    }

    connect(reply, &QNetworkReply::finished, this, [this, reply, callback]() {
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Alpaca Trading API Error:" << reply->errorString();
            emit errorOccurred(reply->errorString());
            reply->deleteLater();
            return;
        }

        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        reply->deleteLater();

        callback(doc.object());
    });
}

void AlpacaTradingService::sendGetRequest(const QString& endpoint,
                                          const QUrlQuery& params,
                                          std::function<void(const QJsonObject&)> callback) {
    QString url_str = m_base_url + endpoint;
    if (!params.isEmpty()) {
        url_str += "?" + params.toString(QUrl::FullyEncoded);
    }

    QUrl url(url_str);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("APCA-API-KEY-ID", m_api_key.toUtf8());
    request.setRawHeader("APCA-API-KEY-SECRET", m_api_secret.toUtf8());

    QNetworkReply* reply = m_network_manager->get(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply, callback]() {
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Alpaca API Error:" << reply->errorString();
            emit errorOccurred(reply->errorString());
            reply->deleteLater();
            return;
        }

        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        reply->deleteLater();

        callback(doc.object());
    });
}

QString AlpacaTradingService::generateSignature(const QString& method,
                                                const QString& endpoint,
                                                const QString& timestamp,
                                                const QString& body) {
    QString signature_data = timestamp + method + endpoint + body;

    QByteArray hmac_key = m_api_secret.toUtf8();
    QByteArray hmac_data = signature_data.toUtf8();

    QByteArray signature = QCryptographicHash::hmacSha256(hmac_data, hmac_data);
    return signature.toHex();
}

AlpacaAccount AlpacaTradingService::parseAccount(const QJsonObject& json) {
    AlpacaAccount account;
    account.id = json["id"].toString();
    account.account_number = json["account_number"].toString();
    account.status = json["status"].toString();
    account.currency = json["currency"].toString().toDouble();
    account.cash = json["cash"].toString().toDouble();
    account.portfolio_value = json["portfolio_value"].toString().toDouble();
    account.buying_power = json["buying_power"].toString().toDouble();
    account.day_trading_buying_power = json["day_trading_buying_power"].toString().toDouble();
    account.equity = json["equity"].toString().toDouble();
    account.last_equity = json["last_equity"].toString().toDouble();
    account.multiplier = json["multiplier"].toString().toDouble();
    account.pattern_day_trader = json["pattern_day_trader"].toBool();
    account.trading_blocked = json["trading_blocked"].toBool();
    account.transfers_blocked = json["transfers_blocked"].toBool();
    account.account_blocked = json["account_blocked"].toBool();
    account.created_at = QDateTime::fromString(json["created_at"].toString(), Qt::ISODate);
    account.updated_at = QDateTime::fromString(json["updated_at"].toString(), Qt::ISODate);
    return account;
}

AlpacaPosition AlpacaTradingService::parsePosition(const QJsonObject& json) {
    AlpacaPosition position;
    position.symbol = json["symbol"].toString();
    position.quantity = json["qty"].toString().toInt();
    position.avg_entry_price = json["avg_entry_price"].toString().toDouble();
    position.cost_basis = json["cost_basis"].toString().toDouble();
    position.market_value = json["market_value"].toString().toDouble();
    position.unrealized_pl = json["unrealized_pl"].toString().toDouble();
    position.unrealized_plpc = json["unrealized_plpc"].toString().toDouble();
    position.current_price = json["current_price"].toString().toDouble();
    position.change_today = json["change_today"].toString().toDouble();
    position.updated_at = QDateTime::fromString(json["updated_at"].toString(), Qt::ISODate);
    return position;
}

AlpacaOrder AlpacaTradingService::parseOrder(const QJsonObject& json) {
    AlpacaOrder order;
    order.id = json["id"].toString();
    order.client_order_id = json["client_order_id"].toString();
    order.symbol = json["symbol"].toString();
    order.side = json["side"].toString() == "buy" ? OrderSide::BUY : OrderSide::SELL;
    order.status = OrderStatus::UNKNOWN;

    QString type_str = json["type"].toString();
    if (type_str == "market") order.type = OrderType::MARKET;
    else if (type_str == "limit") order.type = OrderType::LIMIT;
    else if (type_str == "stop") order.type = OrderType::STOP;
    else if (type_str == "stop_limit") order.type = OrderType::STOP_LIMIT;

    QString tif_str = json["time_in_force"].toString();
    if (tif_str == "day") order.time_in_force = OrderTimeInForce::DAY;
    else if (tif_str == "gtc") order.time_in_force = OrderTimeInForce::GTC;
    else if (tif_str == "ioc") order.time_in_force = OrderTimeInForce::IOC;
    else if (tif_str == "fok") order.time_in_force = OrderTimeInForce::FOK;

    order.quantity = json["qty"].toString().toDouble();
    order.filled_quantity = json["filled_qty"].toString().toDouble();
    order.filled_avg_price = json["filled_avg_price"].toString().toDouble();
    order.limit_price = json["limit_price"].toString().toDouble();
    order.stop_price = json["stop_price"].toString().toDouble();
    order.submitted_at = json["submitted_at"].toString();
    order.filled_at = json["filled_at"].toString();
    order.canceled_at = json["canceled_at"].toString();
    order.expired_at = json["expired_at"].toString();

    return order;
}

AlpacaTradingManager* AlpacaTradingManager::s_instance = nullptr;

AlpacaTradingManager& AlpacaTradingManager::instance() {
    if (!s_instance) {
        s_instance = new AlpacaTradingManager();
    }
    return *s_instance;
}

AlpacaTradingManager::AlpacaTradingManager(QObject* parent)
    : QObject(parent)
    , m_market_data_service(new AlpacaMarketDataService(AlpacaEnvironment::PAPER, this))
    , m_trading_service(new AlpacaTradingService(AlpacaEnvironment::PAPER, this)) {}

void AlpacaTradingManager::initialize(AlpacaEnvironment env) {
    m_market_data_service = new AlpacaMarketDataService(env, this);
    m_trading_service = new AlpacaTradingService(env, this);

    qDebug() << "Alpaca Trading Manager initialized - Mode:" << (env == AlpacaEnvironment::PAPER ? "PAPER" : "LIVE");
}

void AlpacaTradingManager::configure(const QString& api_key, const QString& api_secret) {
    m_market_data_service->configure(api_key, api_secret);
    m_trading_service->configure(api_key, api_secret);

    qDebug() << "Alpaca configured with API key starting with:" << api_key.left(8) << "...";
}

void AlpacaTradingManager::executeSignal(const QString& symbol,
                                        const QString& signal_type,
                                        double quantity,
                                        double confidence,
                                        double target_price,
                                        double stop_loss,
                                        std::function<void(const QString&, bool, const QString&)> callback) {
    if (!isConfigured()) {
        callback("", false, "Alpaca not configured");
        return;
    }

    OrderSide side = (signal_type.contains("BUY") || signal_type.contains("SELL") && signal_type.contains("SHORT"))
                     ? OrderSide::SELL : OrderSide::BUY;

    OrderType order_type = OrderType::MARKET;
    double limit_price = 0;
    double stop_price = 0;

    if (signal_type == "LIMIT_BUY" || signal_type == "LIMIT_SELL") {
        order_type = OrderType::LIMIT;
        limit_price = target_price;
    }
    else if (signal_type == "STOP_BUY" || signal_type == "STOP_SELL") {
        order_type = OrderType::STOP;
        stop_price = stop_loss;
    }

    m_trading_service->placeOrder(symbol, side, quantity, order_type,
                                   OrderTimeInForce::GTC, limit_price, stop_price,
                                   [callback](const AlpacaOrder& order) {
        if (order.status == OrderStatus::UNKNOWN || order.id.isEmpty()) {
            callback("", false, "Order placement failed");
        }
        else {
            callback(order.id, true, "Order placed successfully");
            emit orderExecuted(order.id, true, "Order placed for " + order.symbol);
        }
    });
}

void AlpacaTradingManager::closePositionWithSignal(const QString& symbol,
                                                    std::function<void(bool, const QString&)> callback) {
    if (!isConfigured()) {
        callback(false, "Alpaca not configured");
        return;
    }

    m_trading_service->closePosition(symbol, [callback](const AlpacaOrder& order) {
        if (order.status == OrderStatus::UNKNOWN) {
            callback(false, "No position to close");
        }
        else {
            callback(true, "Position closed for " + symbol);
        }
    });
}

void AlpacaTradingManager::getAccountSummary(std::function<void(const QJsonObject&)> callback) {
    if (!isConfigured()) {
        callback(QJsonObject{{"error", "Not configured"}});
        return;
    }

    m_trading_service->getAccount([callback](const AlpacaAccount& account) {
        QJsonObject summary;
        summary["id"] = account.id;
        summary["cash"] = account.cash;
        summary["portfolio_value"] = account.portfolio_value;
        summary["equity"] = account.equity;
        summary["buying_power"] = account.buying_power;
        summary["status"] = account.status;
        callback(summary);
    });
}

void AlpacaTradingManager::getOpenPositions(std::function<void(const QJsonArray&)> callback) {
    if (!isConfigured()) {
        callback(QJsonArray());
        return;
    }

    m_trading_service->getPositions([callback](const QVector<AlpacaPosition>& positions) {
        QJsonArray arr;
        for (const auto& p : positions) {
            QJsonObject obj;
            obj["symbol"] = p.symbol;
            obj["qty"] = p.quantity;
            obj["avg_entry_price"] = p.avg_entry_price;
            obj["current_price"] = p.current_price;
            obj["market_value"] = p.market_value;
            obj["unrealized_pl"] = p.unrealized_pl;
            obj["unrealized_plpc"] = p.unrealized_plpc * 100;
            arr.append(obj);
        }
        callback(arr);
    });
}

void AlpacaTradingManager::getTradingHistory(int days,
                                             std::function<void(const QJsonArray&)> callback) {
    if (!isConfigured()) {
        callback(QJsonArray());
        return;
    }

    QString start = QDateTime::currentDateTime().addDays(-days).toString(Qt::ISODate);

    m_trading_service->getOrders("all", 100, [callback](const QVector<AlpacaOrder>& orders) {
        QJsonArray arr;
        for (const auto& o : orders) {
            QJsonObject obj;
            obj["id"] = o.id;
            obj["symbol"] = o.symbol;
            obj["side"] = o.side == OrderSide::BUY ? "buy" : "sell";
            obj["type"] = o.type == OrderType::MARKET ? "market" : "limit";
            obj["qty"] = o.quantity;
            obj["filled_qty"] = o.filled_quantity;
            obj["filled_avg_price"] = o.filled_avg_price;
            obj["status"] = o.status == OrderStatus::FILLED ? "filled" : "other";
            obj["submitted_at"] = o.submitted_at;
            arr.append(obj);
        }
        callback(arr);
    });
}

QString AlpacaTradingManager::generateClientOrderId(const QString& symbol, const QString& side) {
    return QString("FINCEPT_%1_%2_%3")
        .arg(symbol)
        .arg(side)
        .arg(QDateTime::currentMSecsSinceEpoch());
}

double AlpacaTradingManager::calculatePositionSize(double portfolio_value,
                                                   double risk_percent,
                                                   double entry,
                                                   double stop_loss) {
    if (entry <= 0 || stop_loss <= 0 || entry == stop_loss) return 0;

    double risk_amount = portfolio_value * (risk_percent / 100.0);
    double risk_per_share = qAbs(entry - stop_loss);

    return risk_amount / risk_per_share;
}

}