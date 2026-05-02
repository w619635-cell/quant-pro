#pragma once

#include "SignalGenerator.h"
#include "BacktestEngine.h"
#include <QObject>
#include <QString>
#include <QVector>
#include <QMap>
#include <QJsonObject>
#include <QJsonArray>
#include <QTimer>
#include <QDateTime>

namespace fincept::services {

class PredictionService : public QObject {
    Q_OBJECT
public:
    static PredictionService& instance();

    void initialize(const ta::SignalConfig& signal_config = ta::SignalConfig(),
                   const ta::BacktestConfig& backtest_config = ta::BacktestConfig());

    ta::TradingSignal analyzeSymbol(const QString& symbol, const QVector<ta::OHLCV>& candles);

    QVector<ta::TradingSignal> scanMarket(const QMap<QString, QVector<ta::OHLCV>>& market_data);

    ta::BacktestResult backtestStrategy(const QString& symbol,
                                        const QVector<ta::OHLCV>& historical_data,
                                        const QString& start_date = "",
                                        const QString& end_date = "");

    QString generateTradingPlan(const ta::TradingSignal& signal);

    QJsonObject getMarketSummary();

    void setUpdateInterval(int minutes);
    void startAutoScan();
    void stopAutoScan();

    QString getLastSignalMessage() const { return m_last_signal_message; }

signals:
    void signalGenerated(ta::TradingSignal signal);
    void scanCompleted(QVector<ta::TradingSignal> signals);
    void backtestCompleted(ta::BacktestResult result);
    void errorOccurred(QString error);

private:
    explicit PredictionService(QObject* parent = nullptr);
    ~PredictionService() = default;

    static PredictionService* s_instance;

    ta::SignalGenerator* m_signal_generator;
    ta::BacktestEngine* m_backtest_engine;

    ta::SignalConfig m_signal_config;
    ta::BacktestConfig m_backtest_config;

    QTimer* m_scan_timer;
    QString m_last_signal_message;
    QDateTime m_last_scan_time;

    void logSignal(const ta::TradingSignal& signal);
    QString formatConfidence(double confidence);
    QString formatRecommendation(ta::SignalType type);
};

}