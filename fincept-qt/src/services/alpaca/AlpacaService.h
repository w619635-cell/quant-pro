#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QMap>
#include <QJsonObject>
#include <QJsonArray>
#include <QNetworkAccessManager>
#include <QDateTime>

namespace fincept::services::alpaca {

enum class AlpacaEnvironment {
    PAPER,
    LIVE
};

enum class OrderType {
    MARKET,
    LIMIT,
    STOP,
    STOP_LIMIT
};

enum class OrderSide {
    BUY,
    SELL
};

enum class OrderTimeInForce {
    DAY,
    GTC,
    IOC,
    FOK
};

enum class OrderStatus {
    PENDING,
    OPEN,
    FILLED,
    PARTIALLY_FILLED,
    CANCELED,
    EXPIRED,
    REJECTED,
    UNKNOWN
};

struct AlpacaAccount {
    QString id;
    QString account_number;
    QString status;
    double currency;
    double cash;
    double portfolio_value;
    double buying_power;
    double day_trading_buying_power;
    double equity;
    double last_equity;
    double multiplier;
    bool pattern_day_trader;
    bool trading_blocked;
    bool transfers_blocked;
    bool account_blocked;
    QDateTime created_at;
    QDateTime updated_at;
};

struct AlpacaPosition {
    QString symbol;
    int quantity;
    double avg_entry_price;
    double cost_basis;
    double market_value;
    double unrealized_pl;
    double unrealized_plpc;
    double current_price;
    double change_today;
    QDateTime updated_at;
};

struct AlpacaOrder {
    QString id;
    QString client_order_id;
    QString symbol;
    OrderSide side;
    OrderType type;
    OrderTimeInForce time_in_force;
    OrderStatus status;
    double quantity;
    double filled_quantity;
    double filled_avg_price;
    double limit_price;
    double stop_price;
    QString submitted_at;
    QString filled_at;
    QString canceled_at;
    QString expired_at;
};

struct AlpacaBar {
    qint64 timestamp;
    double open;
    double high;
    double low;
    double close;
    double volume;
    double vwap;
};

struct AlpacaQuote {
    QString symbol;
    double bid_price;
    double bid_size;
    double ask_price;
    double ask_size;
    double last_price;
    double last_size;
    qint64 timestamp;
};

struct AlpacaAsset {
    QString id;
    QString symbol;
    QString name;
    QString exchange;
    QString asset_class;
    bool tradable;
    bool shortable;
    bool easy_to_borrow;
    bool fractionable;
    QString status;
};

class AlpacaMarketDataService : public QObject {
    Q_OBJECT
public:
    explicit AlpacaMarketDataService(AlpacaEnvironment env = AlpacaEnvironment::PAPER,
                                      QObject* parent = nullptr);
    ~AlpacaMarketDataService() = default;

    void configure(const QString& api_key, const QString& api_secret);

    void getLatestQuote(const QString& symbol,
                       std::function<void(const AlpacaQuote&)> callback);

    void getLatestBar(const QString& symbol,
                     std::function<void(const AlpacaBar&)> callback);

    void getBars(const QString& symbol,
                const QString& timeframe,
                int limit,
                const QString& start = "",
                const QString& end = "",
                std::function<void(const QVector<AlpacaBar>&)> callback);

    void getLatestBars(const QStringList& symbols,
                      std::function<void(const QMap<QString, AlpacaBar>&)> callback);

    void getSnapshots(const QStringList& symbols,
                     std::function<void(const QMap<QString, QJsonObject>&)> callback);

    void getMultiBars(const QStringList& symbols,
                     const QString& timeframe,
                     int limit,
                     std::function<void(const QMap<QString, QVector<AlpacaBar>>&)> callback);

    bool isConfigured() const { return !m_api_key.isEmpty() && !m_api_secret.isEmpty(); }

signals:
    void quoteReceived(AlpacaQuote quote);
    void barReceived(AlpacaBar bar);
    void errorOccurred(QString error);

private:
    AlpacaEnvironment m_environment;
    QString m_api_key;
    QString m_api_secret;
    QString m_base_url;
    QNetworkAccessManager* m_network_manager;

    QString getBaseUrl() const;
    void sendRequest(const QString& endpoint,
                    const QUrlQuery& params,
                    std::function<void(const QJsonObject&)> callback);

    AlpacaQuote parseQuote(const QJsonObject& json);
    AlpacaBar parseBar(const QJsonObject& json);
};

class AlpacaTradingService : public QObject {
    Q_OBJECT
public:
    explicit AlpacaTradingService(AlpacaEnvironment env = AlpacaEnvironment::PAPER,
                                   QObject* parent = nullptr);
    ~AlpacaTradingService() = default;

    void configure(const QString& api_key, const QString& api_secret);

    void getAccount(std::function<void(const AlpacaAccount&)> callback);

    void getPositions(std::function<void(const QVector<AlpacaPosition>&)> callback);

    void getPosition(const QString& symbol,
                    std::function<void(const AlpacaPosition&)> callback);

    void getOrders(const QString& status = "",
                  int limit = 100,
                  std::function<void(const QVector<AlpacaOrder>&)> callback);

    void getOrder(const QString& order_id,
                 std::function<void(const AlpacaOrder&)> callback);

    void placeOrder(const QString& symbol,
                   OrderSide side,
                   double quantity,
                   OrderType type = OrderType::MARKET,
                   OrderTimeInForce time_in_force = OrderTimeInForce::DAY,
                   double limit_price = 0,
                   double stop_price = 0,
                   std::function<void(const AlpacaOrder&)> callback);

    void cancelOrder(const QString& order_id,
                    std::function<void(bool)> callback);

    void cancelAllOrders(std::function<void(bool)> callback);

    void closePosition(const QString& symbol,
                      std::function<void(const AlpacaOrder&)> callback);

    void closeAllPositions(std::function<void(const QVector<AlpacaOrder>&)> callback);

    bool isConfigured() const { return !m_api_key.isEmpty() && !m_api_secret.isEmpty(); }
    AlpacaEnvironment getEnvironment() const { return m_environment; }

signals:
    void orderPlaced(AlpacaOrder order);
    void orderFilled(AlpacaOrder order);
    void orderCanceled(AlpacaOrder order);
    void accountUpdated(AlpacaAccount account);
    void errorOccurred(QString error);

private:
    AlpacaEnvironment m_environment;
    QString m_api_key;
    QString m_api_secret;
    QString m_base_url;
    QString m_data_base_url;
    QNetworkAccessManager* m_network_manager;

    QString getBaseUrl() const;
    QString getDataUrl() const;

    void sendSignedRequest(const QString& method,
                          const QString& endpoint,
                          const QJsonObject& payload,
                          std::function<void(const QJsonObject&)> callback);

    void sendGetRequest(const QString& endpoint,
                       const QUrlQuery& params,
                       std::function<void(const QJsonObject&)> callback);

    QString generateSignature(const QString& method,
                             const QString& endpoint,
                             const QString& timestamp,
                             const QString& body = "");

    AlpacaAccount parseAccount(const QJsonObject& json);
    AlpacaPosition parsePosition(const QJsonObject& json);
    AlpacaOrder parseOrder(const QJsonObject& json);
};

class AlpacaTradingManager : public QObject {
    Q_OBJECT
public:
    static AlpacaTradingManager& instance();

    void initialize(AlpacaEnvironment env = AlpacaEnvironment::PAPER);

    void configure(const QString& api_key, const QString& api_secret);

    void executeSignal(const QString& symbol,
                      const QString& signal_type,
                      double quantity,
                      double confidence,
                      double target_price,
                      double stop_loss,
                      std::function<void(const QString& order_id, bool success, const QString& message)> callback);

    void closePositionWithSignal(const QString& symbol,
                                 std::function<void(bool success, const QString& message)> callback);

    void getAccountSummary(std::function<void(const QJsonObject&)> callback);

    void getOpenPositions(std::function<void(const QJsonArray&)> callback);

    void getTradingHistory(int days,
                          std::function<void(const QJsonArray&)> callback);

    bool isPaperTrading() const { return m_trading_service->getEnvironment() == AlpacaEnvironment::PAPER; }
    bool isConfigured() const { return m_trading_service->isConfigured() && m_market_data_service->isConfigured(); }

signals:
    void orderExecuted(QString order_id, bool success, QString message);
    void positionUpdated(QString symbol, QJsonObject position);
    void accountUpdated(QJsonObject account);
    void errorOccurred(QString error);

private:
    explicit AlpacaTradingManager(QObject* parent = nullptr);
    ~AlpacaTradingManager() = default;

    static AlpacaTradingManager* s_instance;

    AlpacaMarketDataService* m_market_data_service;
    AlpacaTradingService* m_trading_service;

    QString generateClientOrderId(const QString& symbol, const QString& side);
    double calculatePositionSize(double portfolio_value, double risk_percent, double entry, double stop_loss);
};

}