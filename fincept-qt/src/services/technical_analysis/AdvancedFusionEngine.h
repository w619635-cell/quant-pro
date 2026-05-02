#pragma once

#include "TechnicalIndicators.h"
#include "AdvancedIndicators.h"
#include "PatternRecognition.h"
#include "SignalGenerator.h"
#include "BacktestEngine.h"

#include <QObject>
#include <QString>
#include <QVector>
#include <QMap>
#include <QJsonObject>
#include <QJsonArray>

namespace fincept::services {

struct AdvancedSignal {
    ta::SignalType base_signal;
    ta::SignalType refined_signal;

    double overall_confidence;
    double technical_score;
    double pattern_score;
    double structure_score;
    double momentum_score;
    double divergence_score;
    double volume_score;

    QString primary_strategy;
    QString market_regime;
    QStringList confirmations;
    QStringList warnings;

    ta::OHLCV current_candle;
    double entry_price;
    double take_profit_1;
    double take_profit_2;
    double take_profit_3;
    double stop_loss;
    double risk_percentage;

    int confidence_level;
    QString risk_assessment;
    double expected_value;

    QDateTime signal_time;
    int valid_until_minutes;
};

struct MultiTimeframeAnalysis {
    QString symbol;
    QString primary_timeframe;
    QString secondary_timeframe;

    AdvancedSignal primary_signal;
    AdvancedSignal secondary_signal;

    bool alignment;
    double alignment_score;
    QString recommendation;
};

struct MarketContext {
    QString regime;
    double volatility_index;
    double liquidity_score;
    double trend_strength;
    double momentum_strength;
    QMap<QString, double> support_levels;
    QMap<QString, double> resistance_levels;
};

class AdvancedFusionEngine : public QObject {
    Q_OBJECT
public:
    static AdvancedFusionEngine& instance();

    void initialize(
        const ta::SignalConfig& signal_config = ta::SignalConfig(),
        const ta::BacktestConfig& backtest_config = ta::BacktestConfig(),
        const notifications::TelegramConfig& telegram_config = notifications::TelegramConfig()
    );

    AdvancedSignal analyzeSymbol(const QString& symbol, const QVector<ta::OHLCV>& candles);

    MultiTimeframeAnalysis analyzeMultiTimeframe(
        const QString& symbol,
        const QVector<ta::OHLCV>& primary_data,
        const QVector<ta::OHLCV>& secondary_data
    );

    QVector<AdvancedSignal> scanMarket(
        const QMap<QString, QVector<ta::OHLCV>>& market_data,
        const QString& timeframe = "1h"
    );

    MarketContext analyzeMarketContext(const QVector<ta::OHLCV>& candles);

    QJsonObject generateComprehensiveReport(const AdvancedSignal& signal);
    QString generateTradingPlan(const AdvancedSignal& signal);

    void setConfidenceThreshold(double threshold) { m_confidence_threshold = threshold; }
    double getConfidenceThreshold() const { return m_confidence_threshold; }

    void enableTelegramAlerts(bool enabled);
    void sendSignalToTelegram(const AdvancedSignal& signal);

    ta::BacktestResult runAdvancedBacktest(
        const QString& symbol,
        const QVector<ta::OHLCV>& historical_data
    );

signals:
    void advancedSignalGenerated(AdvancedSignal signal);
    void scanCompleted(QVector<AdvancedSignal> signals);
    void telegramAlertSent(bool success);

private:
    explicit AdvancedFusionEngine(QObject* parent = nullptr);
    ~AdvancedFusionEngine() = default;

    static AdvancedFusionEngine* s_instance;

    ta::SignalGenerator* m_signal_generator;
    ta::BacktestEngine* m_backtest_engine;
    notifications::TelegramTradingNotifier* m_telegram_notifier;

    ta::SignalConfig m_signal_config;
    ta::BacktestConfig m_backtest_config;
    notifications::TelegramConfig m_telegram_config;

    double m_confidence_threshold = 0.70;

    AdvancedSignal createAdvancedSignal(
        const QString& symbol,
        const QVector<ta::OHLCV>& candles,
        const ta::IndicatorSet& indicators,
        const ta::IchimokuCloud& ichimoku,
        const ta::SupertrendResult& supertrend,
        const ta::DivergenceResult& divergence,
        const ta::MarketStructure& structure,
        const QVector<ta::PatternResult>& patterns
    );

    double calculateOverallConfidence(
        const ta::IndicatorSet& indicators,
        const ta::IchimokuCloud& ichimoku,
        const ta::SupertrendResult& supertrend,
        const ta::DivergenceResult& divergence,
        const ta::MarketStructure& structure,
        const QVector<ta::PatternResult>& patterns
    );

    ta::SignalType refineSignalWithMultiFactor(
        const ta::SignalType base_type,
        const ta::IndicatorSet& indicators,
        const ta::IchimokuCloud& ichimoku,
        const ta::SupertrendResult& supertrend,
        const ta::DivergenceResult& divergence,
        const ta::MarketStructure& structure,
        double confidence
    );

    void calculateTakeProfitLevels(
        const ta::OHLCV& candle,
        const ta::IndicatorSet& indicators,
        double& tp1, double& tp2, double& tp3,
        double& stop_loss
    );

    double calculateExpectedValue(
        const AdvancedSignal& signal,
        const ta::IndicatorSet& indicators
    );

    int assessRiskLevel(const AdvancedSignal& signal, const MarketContext& context);

    QString formatAdvancedSignalMessage(const AdvancedSignal& signal);
};

}