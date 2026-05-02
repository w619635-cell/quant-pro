#pragma once

#include "../technical_analysis/SignalGenerator.h"
#include <QObject>
#include <QString>
#include <QNetworkAccessManager>
#include <QJsonObject>
#include <QTimer>

namespace fincept::services::notifications {

struct TelegramConfig {
    QString bot_token;
    QString chat_id;
    bool enable_signals = true;
    bool enable_backtest = true;
    bool enable_daily_summary = true;
    bool enable_alerts = true;
    double min_confidence_threshold = 0.7;
    QStringList watchlist_symbols;
    int scan_interval_minutes = 60;
};

struct TradingAlert {
    QString symbol;
    QString alert_type;
    double price;
    double target;
    double stop_loss;
    double confidence;
    QString timestamp;
};

class TelegramTradingNotifier : public QObject {
    Q_OBJECT
public:
    explicit TelegramTradingNotifier(QObject* parent = nullptr);
    explicit TelegramTradingNotifier(const TelegramConfig& config, QObject* parent = nullptr);

    void setConfig(const TelegramConfig& config);
    TelegramConfig getConfig() const { return m_config; }

    void setCredentials(const QString& bot_token, const QString& chat_id);
    bool isConfigured() const { return !m_config.bot_token.isEmpty() && !m_config.chat_id.isEmpty(); }

    void sendSignalAlert(const ta::TradingSignal& signal);
    void sendDailySummary(const QJsonObject& summary);
    void sendBacktestResult(const QString& symbol, const ta::BacktestResult& result);
    void sendPriceAlert(const QString& symbol, double current_price, double target_price, const QString& direction);
    void sendCustomMessage(const QString& message, const QString& parse_mode = "Markdown");

    void startAutoAlerts(int interval_minutes = 60);
    void stopAutoAlerts();

    QString formatSignalMessage(const ta::TradingSignal& signal);
    QString formatBacktestResult(const ta::BacktestResult& result);
    QString formatDailySummary(const QJsonObject& summary);

signals:
    void messageSent(bool success, QString message_id);
    void errorOccurred(QString error);

private slots:
    void onNetworkReplyFinished();

private:
    TelegramConfig m_config;
    QNetworkAccessManager* m_network_manager;
    QTimer* m_auto_alert_timer;

    void sendRequest(const QString& method, const QJsonObject& payload);
    QString escapeMarkdown(const QString& text);
    QString getSignalEmoji(ta::SignalType type);
    QString getConfidenceLevel(double confidence);
};

class SignalAlertManager : public QObject {
    Q_OBJECT
public:
    static SignalAlertManager& instance();

    void initialize(const TelegramConfig& config);
    void setPredictionService(void* service);

    void checkAndSendAlerts(const QVector<ta::TradingSignal>& signals);
    void processNewSignal(const ta::TradingSignal& signal);

    void addToWatchlist(const QString& symbol);
    void removeFromWatchlist(const QString& symbol);
    QStringList getWatchlist() const { return m_watchlist; }

    void setMinConfidence(double confidence) { m_min_confidence = confidence; }

    QVector<TradingAlert> getActiveAlerts() const { return m_active_alerts; }
    void clearAlertHistory() { m_active_alerts.clear(); }

signals:
    void alertTriggered(TradingAlert alert);
    void alertSentToTelegram(TradingAlert alert, bool success);

private:
    explicit SignalAlertManager(QObject* parent = nullptr);
    ~SignalAlertManager() = default;

    static SignalAlertManager* s_instance;

    TelegramConfig m_config;
    TelegramTradingNotifier* m_telegram_notifier;
    QStringList m_watchlist;
    QVector<TradingAlert> m_active_alerts;
    double m_min_confidence = 0.7;

    void createAlertFromSignal(const ta::TradingSignal& signal);
    bool shouldSendAlert(const ta::TradingSignal& signal);
};

}