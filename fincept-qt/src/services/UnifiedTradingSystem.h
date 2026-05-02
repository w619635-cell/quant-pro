#pragma once

#include "technical_analysis/AdvancedFusionEngine.h"
#include "technical_analysis/SignalGenerator.h"
#include "binance/BinanceDataFetcher.h"
#include "alpaca/AlpacaService.h"
#include "ai/AIIntegrationService.h"
#include "notifications/TelegramTradingNotifier.h"

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QMap>
#include <QJsonObject>
#include <QTimer>
#include <QDateTime>

namespace fincept::services {

struct TradingConfig {
    QString alpaca_key;
    QString alpaca_secret;
    AlpacaEnvironment alpaca_env = AlpacaEnvironment::PAPER;

    QString openai_key;
    QString anthropic_key;

    QString telegram_bot_token;
    QString telegram_chat_id;

    double max_position_size_percent = 10.0;
    double max_risk_per_trade_percent = 2.0;
    double min_confidence_threshold = 0.70;

    bool enable_ai_enhancement = true;
    bool enable_auto_trading = false;
    bool enable_telegram_alerts = true;

    int scan_interval_minutes = 60;
    int max_positions = 3;
};

struct UnifiedTradingSignal {
    QString symbol;
    QString source;

    ta::SignalType base_signal;
    ta::SignalType ai_enhanced_signal;
    ta::SignalType final_signal;

    double technical_confidence;
    double ai_confidence;
    double final_confidence;

    double price;
    double target_price;
    double stop_loss;
    double risk_reward_ratio;

    QString market_regime;
    QStringList confirmations;
    QStringList warnings;

    QJsonObject technical_data;
    QJsonObject ai_analysis;
    QJsonObject alpaca_data;

    bool should_execute;
    QString execution_note;

    QDateTime generated_at;
};

class UnifiedTradingSystem : public QObject {
    Q_OBJECT
public:
    static UnifiedTradingSystem& instance();

    void initialize(const TradingConfig& config);

    void start();
    void stop();

    void analyzeSymbol(const QString& symbol);
    void analyzeSymbolWithAI(const QString& symbol);
    void executeSignal(const UnifiedTradingSignal& signal);

    void runMarketScan();
    void runFullAnalysisWithExecution();

    void getAccountStatus(std::function<void(const QJsonObject&)> callback);
    void getOpenPositions(std::function<void(const QJsonArray&)> callback);

    void setAutoTrading(bool enabled);
    bool isAutoTradingEnabled() const { return m_config.enable_auto_trading; }

    QVector<UnifiedTradingSignal> getRecentSignals() const { return m_recent_signals; }
    TradingConfig getConfig() const { return m_config; }

signals:
    void signalGenerated(UnifiedTradingSignal signal);
    void orderExecuted(QString order_id, bool success, QString message);
    void scanCompleted(QVector<UnifiedTradingSignal> signals);
    void errorOccurred(QString error);
    void statusUpdated(QString status);

private slots:
    void onTimerTriggered();
    void onAIAnalysisComplete(const ai::AIAnalysisResponse& response);
    void onAlpacaOrderComplete(QString order_id, bool success, QString message);

private:
    explicit UnifiedTradingSystem(QObject* parent = nullptr);
    ~UnifiedTradingSystem() = default;

    static UnifiedTradingSystem* s_instance;

    TradingConfig m_config;

    ta::AdvancedFusionEngine* m_fusion_engine;
    BinanceDataFetcher* m_binance_fetcher;
    alpaca::AlpacaTradingManager* m_alpaca_manager;
    ai::AIIntegrationService* m_ai_service;
    ai::SignalAIEnhancer* m_ai_enhancer;
    notifications::TelegramTradingNotifier* m_telegram_notifier;

    QTimer* m_scan_timer;

    QVector<UnifiedTradingSignal> m_recent_signals;
    QMap<QString, QVector<ta::OHLCV>> m_market_cache;

    void setupConnections();
    void configureServices();

    UnifiedTradingSignal createUnifiedSignal(const QString& symbol,
                                             const QVector<ta::OHLCV>& candles,
                                             const ai::AIAnalysisResponse& ai_response);

    void fetchAndAnalyzeSymbol(const QString& symbol);
    void performAIEnhancement(const QString& symbol, const QJsonObject& technical_analysis);

    bool shouldExecuteTrade(const UnifiedTradingSignal& signal);
    void sendTelegramAlert(const UnifiedTradingSignal& signal);

    double calculatePositionSize(double portfolio_value, double confidence, double risk_percent);
    QString determineExecutionSide(const ta::SignalType& signal_type);

    void logSignal(const UnifiedTradingSignal& signal);
    QString formatSignalForDisplay(const UnifiedTradingSignal& signal);
};

class TradingSession : public QObject {
    Q_OBJECT
public:
    explicit TradingSession(QObject* parent = nullptr);
    ~TradingSession() = default;

    void startSession(const QString& symbol,
                     const UnifiedTradingSignal& signal,
                     double position_size);

    void addTakeProfitLevel(double price, double percent_to_close);
    void updateStopLoss(double new_stop_loss);
    void closePosition(double reason_code);

    bool isActive() const { return m_is_active; }
    QString getSymbol() const { return m_symbol; }
    double getEntryPrice() const { return m_entry_price; }
    double getCurrentPnL() const { return m_current_pnl; }
    double getPnLPercent() const { return m_pnl_percent; }

    struct SessionMetrics {
        double entry_price;
        double current_price;
        double position_size;
        double stop_loss;
        double target;
        double realized_pnl;
        double unrealized_pnl;
        int holding_minutes;
        QString status;
        QString entry_time;
    };

    SessionMetrics getMetrics() const;

signals:
    void stopLossHit();
    void takeProfitHit(double level);
    void positionClosed(double pnl, QString reason);
    void pnlUpdated(double pnl);

private:
    QString m_symbol;
    double m_entry_price;
    double m_position_size;
    double m_stop_loss;
    double m_target;
    bool m_is_active;
    double m_current_pnl;
    double m_pnl_percent;
    QDateTime m_entry_time;
    QString m_entry_reason;

    QVector<QPair<double, double>> m_take_profit_levels;

    void updatePnL(double current_price);
    void closeWithReason(const QString& reason);
};

}