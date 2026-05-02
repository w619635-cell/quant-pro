#pragma once

#include "binance/BinanceDataFetcher.h"
#include "technical_analysis/AdvancedFusionEngine.h"
#include "UnifiedTradingSystem.h"

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QMap>
#include <QTimer>

namespace fincept::services {

enum class BinanceTradingMode {
    DATA_ONLY,       // Doar citire date, semnale
    PAPER TRADING,   // Simulate trading
    LIVE_TRADING     // Requiere Enable Trading permission
};

struct BinanceTradingConfig {
    QString api_key;
    QString api_secret;
    BinanceTradingMode mode = BinanceTradingMode::DATA_ONLY;
    QStringList whitelist_symbols;
    double max_slippage_percent = 0.5;
    bool enable_trade_alerts = true;
};

class BinanceTradingManager : public QObject {
    Q_OBJECT
public:
    static BinanceTradingManager& instance();

    void initialize(const BinanceTradingConfig& config);

    void startMarketScan(int interval_minutes = 15);
    void stopMarketScan();

    void analyzeSymbol(const QString& symbol);
    void analyzeMultipleSymbols(const QStringList& symbols);

    void getCurrentPrice(const QString& symbol, std::function<void(double)> callback);
    void getMultiplePrices(const QStringList& symbols, std::function<void(const QMap<QString, double>&)> callback);

    void placeTestOrder(const QString& symbol, const QString& side, double quantity);

    BinanceTradingMode getMode() const { return m_config.mode; }
    bool canTrade() const { return m_config.mode == BinanceTradingMode::LIVE_TRADING; }

    QVector<UnifiedTradingSignal> getRecentSignals() const { return m_recent_signals; }
    QMap<QString, double> getCachedPrices() const { return m_cached_prices; }

    QString getMarketSummary();

signals:
    void signalGenerated(UnifiedTradingSignal signal);
    void priceUpdated(QString symbol, double price);
    void orderExecuted(QString order_id, QString symbol, QString side, double qty);
    void errorOccurred(QString error);
    void statusUpdated(QString status);

private slots:
    void onScanTimerTriggered();
    void onPriceFetched(const QString& symbol, double price);
    void onKlinesFetched(const QString& symbol, QVector<ta::OHLCV> candles);

private:
    explicit BinanceTradingManager(QObject* parent = nullptr);
    ~BinanceTradingManager() = default;

    static BinanceTradingManager* s_instance;

    BinanceTradingConfig m_config;
    BinanceDataFetcher* m_binance_fetcher;
    ta::AdvancedFusionEngine* m_fusion_engine;

    QTimer* m_scan_timer;
    QVector<UnifiedTradingSignal> m_recent_signals;
    QMap<QString, double> m_cached_prices;
    QMap<QString, QVector<ta::OHLCV>> m_candle_cache;

    void processSymbolAnalysis(const QString& symbol, const QVector<ta::OHLCV>& candles);
    UnifiedTradingSignal createSignal(const QString& symbol, const QVector<ta::OHLCV>& candles);
    void sendTradeAlert(const UnifiedTradingSignal& signal);
    bool shouldExecuteOrder(const UnifiedTradingSignal& signal);

    void cachePrice(const QString& symbol, double price);
    void cacheCandles(const QString& symbol, const QVector<ta::OHLCV>& candles);
};

}