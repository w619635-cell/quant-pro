#include "BinanceDataFetcher.h"
#include <QNetworkRequest>
#include <QUrl>
#include <QUrlQuery>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QCryptographicHash>
#include <QDateTime>

namespace fincept::services::binance {

BinanceDataFetcher::BinanceDataFetcher(QObject* parent)
    : QObject(parent)
    , m_network_manager(new QNetworkAccessManager(this)) {}

void BinanceDataFetcher::fetchKlines(const QString& symbol, const QString& interval,
                                     int limit, QObject* receiver, const char* member) {
    QUrlQuery params;
    params.addQueryItem("symbol", symbol.toUpper());
    params.addQueryItem("interval", interval);
    params.addQueryItem("limit", QString::number(limit));

    connect(this, &BinanceDataFetcher::klinesFetched, receiver, member);
    sendRequest("/klines", params, receiver, member);
}

void BinanceDataFetcher::fetchTicker(const QString& symbol, QObject* receiver, const char* member) {
    QUrlQuery params;
    params.addQueryItem("symbol", symbol.toUpper());

    connect(this, &BinanceDataFetcher::tickerFetched, receiver, member);
    sendRequest("/ticker/24hr", params, receiver, member);
}

void BinanceDataFetcher::fetchAllTickers(QObject* receiver, const char* member) {
    QUrlQuery params;

    connect(this, &BinanceDataFetcher::allTickersFetched, receiver, member);
    sendRequest("/ticker/price", params, receiver, member);
}

void BinanceDataFetcher::fetchOrderBook(const QString& symbol, int limit,
                                        QObject* receiver, const char* member) {
    QUrlQuery params;
    params.addQueryItem("symbol", symbol.toUpper());
    params.addQueryItem("limit", QString::number(limit));

    connect(this, &BinanceDataFetcher::orderBookFetched, receiver, member);
    sendRequest("/depth", params, receiver, member);
}

QVector<ta::OHLCV> BinanceDataFetcher::parseKlinesToOHLCV(const QJsonArray& klines) {
    QVector<ta::OHLCV> candles;

    for (const QJsonValue& value : klines) {
        const QJsonArray& kline = value.toArray();

        ta::OHLCV candle;
        candle.timestamp = kline[0].toVariant().toLongLong();
        candle.open = kline[1].toString().toDouble();
        candle.high = kline[2].toString().toDouble();
        candle.low = kline[3].toString().toDouble();
        candle.close = kline[4].toString().toDouble();
        candle.volume = kline[5].toString().toDouble();

        candles.append(candle);
    }

    return candles;
}

QString BinanceDataFetcher::formatSymbol(const QString& symbol) {
    QString formatted = symbol.toUpper();
    if (!formatted.contains("USDT")) {
        formatted += "USDT";
    }
    return formatted;
}

void BinanceDataFetcher::sendRequest(const QString& endpoint, const QUrlQuery& params,
                                     QObject* receiver, const char* member) {
    QString url_str = m_base_url + endpoint;
    if (!params.isEmpty()) {
        url_str += "?" + params.toString(QUrl::FullyEncoded);
    }

    QUrl url(url_str);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QNetworkReply* reply = m_network_manager->get(request);

    if (receiver && member) {
        connect(reply, &QNetworkReply::finished, this, [this, reply, endpoint, receiver, member]() {
            if (reply->error() != QNetworkReply::NoError) {
                m_last_error = reply->errorString();
                emit errorOccurred(m_last_error);
                reply->deleteLater();
                return;
            }

            QByteArray data = reply->readAll();
            QJsonDocument doc = QJsonDocument::fromJson(data);

            if (endpoint == "/klines") {
                QJsonArray klines = doc.array();
                emit klinesFetched("", parseKlinesToOHLCV(klines));
            }
            else if (endpoint == "/ticker/24hr") {
                QJsonObject obj = doc.object();
                emit tickerFetched(obj["symbol"].toString(),
                                  obj["lastPrice"].toString().toDouble(),
                                  obj["priceChangePercent"].toString().toDouble());
            }
            else if (endpoint == "/ticker/price") {
                QJsonArray arr = doc.array();
                QVector<TickerPrice> tickers;
                for (const QJsonValue& v : arr) {
                    TickerPrice tp;
                    tp.symbol = v.toObject()["symbol"].toString();
                    tp.price = v.toObject()["price"].toString().toDouble();
                    tickers.append(tp);
                }
                emit allTickersFetched(tickers);
            }
            else if (endpoint == "/depth") {
                emit orderBookFetched("", doc.object());
            }

            reply->deleteLater();
        });
    }
}

void BinanceDataFetcher::onKlinesReplyFinished() {}

void BinanceDataFetcher::onTickerReplyFinished() {}

void BinanceDataFetcher::onAllTickersReplyFinished() {}

void BinanceDataFetcher::onOrderBookReplyFinished() {}

BinanceTradingService::BinanceTradingService(const QString& api_key, const QString& api_secret,
                                               QObject* parent)
    : QObject(parent)
    , m_api_key(api_key)
    , m_api_secret(api_secret)
    , m_network_manager(new QNetworkAccessManager(this)) {}

void BinanceTradingService::setCredentials(const QString& api_key, const QString& api_secret) {
    m_api_key = api_key;
    m_api_secret = api_secret;
}

void BinanceTradingService::placeMarketOrder(const QString& symbol, const QString& side,
                                              double quantity, QObject* receiver, const char* member) {
    QUrlQuery params;
    params.addQueryItem("symbol", symbol.toUpper());
    params.addQueryItem("side", side.toUpper());
    params.addQueryItem("type", "MARKET");
    params.addQueryItem("quantity", QString::number(quantity, 'f', 6));

    connect(this, &BinanceTradingService::orderPlaced, receiver, member);
    sendSignedRequest("/api/v3/order", params, receiver, member);
}

void BinanceTradingService::placeLimitOrder(const QString& symbol, const QString& side,
                                             double quantity, double price,
                                             QObject* receiver, const char* member) {
    QUrlQuery params;
    params.addQueryItem("symbol", symbol.toUpper());
    params.addQueryItem("side", side.toUpper());
    params.addQueryItem("type", "LIMIT");
    params.addQueryItem("quantity", QString::number(quantity, 'f', 6));
    params.addQueryItem("price", QString::number(price, 'f', 2));
    params.addQueryItem("timeInForce", "GTC");

    connect(this, &BinanceTradingService::orderPlaced, receiver, member);
    sendSignedRequest("/api/v3/order", params, receiver, member);
}

void BinanceTradingService::getBalance(const QString& asset, QObject* receiver, const char* member) {
    QUrlQuery params;
    params.addQueryItem("timestamp", QString::number(QDateTime::currentMSecsSinceEpoch()));

    connect(this, &BinanceTradingService::balanceFetched, receiver, member);
    sendSignedRequest("/api/v3/account", params, receiver, member);
}

void BinanceTradingService::getOpenOrders(const QString& symbol,
                                           QObject* receiver, const char* member) {
    QUrlQuery params;
    params.addQueryItem("timestamp", QString::number(QDateTime::currentMSecsSinceEpoch()));
    if (!symbol.isEmpty()) {
        params.addQueryItem("symbol", symbol.toUpper());
    }

    connect(this, &BinanceTradingService::ordersFetched, receiver, member);
    sendSignedRequest("/api/v3/openOrders", params, receiver, member);
}

void BinanceTradingService::cancelOrder(const QString& symbol, const QString& orderId,
                                         QObject* receiver, const char* member) {
    QUrlQuery params;
    params.addQueryItem("symbol", symbol.toUpper());
    params.addQueryItem("orderId", orderId);
    params.addQueryItem("timestamp", QString::number(QDateTime::currentMSecsSinceEpoch()));

    connect(this, &BinanceTradingService::orderCancelled, receiver, member);
    sendSignedRequest("/api/v3/order", params, receiver, member);
}

void BinanceTradingService::sendSignedRequest(const QString& endpoint, const QUrlQuery& params,
                                                QObject* receiver, const char* member) {
    if (m_api_key.isEmpty() || m_api_secret.isEmpty()) {
        emit errorOccurred("API credentials not configured");
        return;
    }

    QString query_string = params.toString(QUrl::FullyEncoded);
    QString signature = generateSignature(query_string);

    QString url_str = "https://api.binance.com" + endpoint + "?" + query_string + "&signature=" + signature;

    QUrl url(url_str);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("X-MBX-APIKEY", m_api_key.toUtf8());

    QNetworkReply* reply = m_network_manager->deleteResource(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply, receiver, member]() {
        if (reply->error() != QNetworkReply::NoError) {
            emit errorOccurred(reply->errorString());
            reply->deleteLater();
            return;
        }

        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);

        if (doc.isObject()) {
            emit orderPlaced(doc.object());
        } else if (doc.isArray()) {
            emit ordersFetched(doc.array());
        }

        reply->deleteLater();
    });
}

QString BinanceTradingService::generateSignature(const QString& query_string) {
    QByteArray hmac_key = m_api_secret.toUtf8();
    QByteArray hmac_data = query_string.toUtf8();

    QByteArray result = QCryptographicHash::hmac(hmac_data, hmac_key);
    return result.toHex();
}

}