#pragma once

#include "TechnicalIndicators.h"
#include "PatternRecognition.h"
#include <QObject>
#include <QString>
#include <QJsonObject>
#include <QDateTime>

namespace fincept::services::ta {

enum class SignalType {
    NONE,
    STRONG_BUY,
    BUY,
    STRONG_SELL,
    SELL,
    NEUTRAL
};

enum class SignalStrategy {
    MOMENTUM,
    MEAN_REVERSION,
    TREND_FOLLOWING,
    BREAKOUT,
    VOLATILITY,
    COMPOSITE
};

struct TradingSignal {
    SignalType type;
    QString symbol;
    double price;
    double confidence;
    double strength;
    QString strategy;
    QString trend;
    QString momentum;
    QStringList reasons;
    QMap<QString, double> indicator_values;
    QDateTime timestamp;
    double target_price;
    double stop_loss;
    double risk_reward_ratio;
    int holding_period_hours;
};

struct SignalConfig {
    double rsi_oversold = 30.0;
    double rsi_overbought = 70.0;
    double rsi_extreme_oversold = 20.0;
    double rsi_extreme_overbought = 80.0;

    double stoch_oversold = 20.0;
    double stoch_overbought = 80.0;

    double volume_threshold = 1.5;
    double volatility_threshold = 0.02;

    double min_confidence = 0.6;
    double strong_signal_threshold = 0.8;

    bool enable_momentum = true;
    bool enable_mean_reversion = true;
    bool enable_trend_following = true;
    bool enable_breakout = true;
    bool enable_volatility = true;
    bool enable_patterns = true;

    int lookback_period = 50;
    double position_size_percent = 10.0;
};

class SignalGenerator : public QObject {
    Q_OBJECT
public:
    explicit SignalGenerator(QObject* parent = nullptr);
    explicit SignalGenerator(const SignalConfig& config, QObject* parent = nullptr);

    void setConfig(const SignalConfig& config);
    SignalConfig getConfig() const { return m_config; }

    TradingSignal generateSignal(const QString& symbol,
                                  const QVector<OHLCV>& candles,
                                  double current_price);

    TradingSignal generateMomentumSignal(const IndicatorSet& indicators, double price);
    TradingSignal generateMeanReversionSignal(const IndicatorSet& indicators, double price);
    TradingSignal generateTrendFollowingSignal(const IndicatorSet& indicators, double price);
    TradingSignal generateBreakoutSignal(const IndicatorSet& indicators, double price, const QVector<OHLCV>& candles);
    TradingSignal generateVolatilitySignal(const IndicatorSet& indicators, double price);

    TradingSignal generateCompositeSignal(const QString& symbol,
                                           const QVector<OHLCV>& candles,
                                           double current_price);

    QVector<TradingSignal> scanMultipleSymbols(const QMap<QString, QVector<OHLCV>>& symbol_data);

    static QString signalTypeToString(SignalType type);
    static SignalType stringToSignalType(const QString& str);
    static QString signalToEmoji(SignalType type);

    QJsonObject signalToJson(const TradingSignal& signal);
    QString formatSignalMessage(const TradingSignal& signal);

private:
    SignalConfig m_config;

    double calculateSignalScore(const TradingSignal& signal);
    double calculateRSIScore(double rsi);
    double calculateMACDScore(double macd, double signal, double histogram);
    double calculateStochasticScore(double k, double d);
    double calculateVolumeScore(double volume_change);
    double calculateTrendScore(const IndicatorSet& indicators);
    double calculatePatternScore(const PatternResult& pattern);

    TradingSignal createSignal(SignalType type, const QString& symbol, double price,
                                double confidence, const QStringList& reasons);

    bool shouldUseStrategy(SignalStrategy strategy);
    double calculateRiskReward(const IndicatorSet& indicators, SignalType signal_type);
    int estimateHoldingPeriod(const IndicatorSet& indicators, SignalType signal_type);
};

}