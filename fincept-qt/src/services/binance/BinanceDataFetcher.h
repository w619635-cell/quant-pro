#pragma once

#include "../technical_analysis/TechnicalIndicators.h"
#include <QObject>
#include <QString>
#include <QVector>
#include <QJsonArray>
#include <QNetworkAccessManager>
#include <QNetworkReply>

namespace fincept::services::binance {

struct BinanceKline {
    qint64 open_time;
    double open;
    double high;
    double low;
    double close;
    double volume;
    qint64 close_time;
};

struct TickerPrice {
    QString symbol;
    double price;
    double change_24h;
    double volume_24h;
};

class BinanceDataFetcher : public QObject {
    Q_OBJECT
public:
    explicit BinanceDataFetcher(QObject* parent = nullptr);
    ~BinanceDataFetcher() = default;

    void fetchKlines(const QString& symbol, const QString& interval,
                     int limit = 100, QObject* receiver = nullptr,
                     const char* member = nullptr);

    void fetchTicker(const QString& symbol, QObject* receiver = nullptr,
                     const char* member = nullptr);

    void fetchAllTickers(QObject* receiver = nullptr, const char* member = nullptr);

    void fetchOrderBook(const QString& symbol, int limit = 20,
                       QObject* receiver = nullptr, const char* member = nullptr);

    static QVector<ta::OHLCV> parseKlinesToOHLCV(const QJsonArray& klines);
    static QString formatSymbol(const QString& symbol);

    QString getLastError() const { return m_last_error; }

signals:
    void klinesFetched(const QString& symbol, QVector<ta::OHLCV> candles);
    void tickerFetched(const QString& symbol, double price, double change);
    void allTickersFetched(QVector<TickerPrice> tickers);
    void orderBookFetched(const QString& symbol, QJsonObject bidAsk);
    void errorOccurred(const QString& error);

private slots:
    void onKlinesReplyFinished();
    void onTickerReplyFinished();
    void onAllTickersReplyFinished();
    void onOrderBookReplyFinished();

private:
    QNetworkAccessManager* m_network_manager;
    QString m_base_url = "https://api.binance.com/api/v3";
    QString m_last_error;

    void sendRequest(const QString& endpoint, const QUrlQuery& params,
                    QObject* receiver, const char* member);

    static constexpr int klines_timeout = 10000;
    static constexpr int ticker_timeout = 5000;
};

class BinanceTradingService : public QObject {
    Q_OBJECT
public:
    explicit BinanceTradingService(const QString& api_key = "", const QString& api_secret = "",
                                   QObject* parent = nullptr);

    void setCredentials(const QString& api_key, const QString& api_secret);

    void placeMarketOrder(const QString& symbol, const QString& side, double quantity,
                         QObject* receiver = nullptr, const char* member = nullptr);

    void placeLimitOrder(const QString& symbol, const QString& side, double quantity,
                        double price, QObject* receiver = nullptr, const char* member = nullptr);

    void getBalance(const QString& asset, QObject* receiver = nullptr,
                   const char* member = nullptr);

    void getOpenOrders(const QString& symbol = "",
                      QObject* receiver = nullptr, const char* member = nullptr);

    void cancelOrder(const QString& symbol, const QString& orderId,
                    QObject* receiver = nullptr, const char* member = nullptr);

    bool isConfigured() const { return !m_api_key.isEmpty() && !m_api_secret.isEmpty(); }

signals:
    void orderPlaced(QJsonObject order_result);
    void balanceFetched(QJsonObject balance);
    void ordersFetched(QJsonArray orders);
    void orderCancelled(QString orderId);
    void errorOccurred(QString error);

private:
    QString m_api_key;
    QString m_api_secret;
    QNetworkAccessManager* m_network_manager;

    void sendSignedRequest(const QString& endpoint, const QUrlQuery& params,
                          QObject* receiver, const char* member);

    QString generateSignature(const QString& query_string);
};

}