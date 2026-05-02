#include "TelegramTradingNotifier.h"
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrl>
#include <QDebug>

namespace fincept::services::notifications {

TelegramTradingNotifier::TelegramTradingNotifier(QObject* parent)
    : QObject(parent)
    , m_network_manager(new QNetworkAccessManager(this))
    , m_auto_alert_timer(nullptr) {
    m_config = TelegramConfig();
}

TelegramTradingNotifier::TelegramTradingNotifier(const TelegramConfig& config, QObject* parent)
    : QObject(parent)
    , m_network_manager(new QNetworkAccessManager(this))
    , m_auto_alert_timer(nullptr)
    , m_config(config) {}

void TelegramTradingNotifier::setConfig(const TelegramConfig& config) {
    m_config = config;
}

void TelegramTradingNotifier::setCredentials(const QString& bot_token, const QString& chat_id) {
    m_config.bot_token = bot_token;
    m_config.chat_id = chat_id;
}

void TelegramTradingNotifier::sendSignalAlert(const ta::TradingSignal& signal) {
    if (!isConfigured()) {
        qWarning() << "Telegram not configured";
        return;
    }

    if (!m_config.enable_signals) return;

    QString message = formatSignalMessage(signal);
    sendRequest("sendMessage", {
        {"chat_id", m_config.chat_id},
        {"text", message},
        {"parse_mode", "MarkdownV2"}
    });
}

void TelegramTradingNotifier::sendDailySummary(const QJsonObject& summary) {
    if (!isConfigured()) return;
    if (!m_config.enable_daily_summary) return;

    QString message = formatDailySummary(summary);
    sendRequest("sendMessage", {
        {"chat_id", m_config.chat_id},
        {"text", message},
        {"parse_mode", "MarkdownV2"}
    });
}

void TelegramTradingNotifier::sendBacktestResult(const QString& symbol, const ta::BacktestResult& result) {
    if (!isConfigured()) return;
    if (!m_config.enable_backtest) return;

    QString message = formatBacktestResult(result);
    sendRequest("sendMessage", {
        {"chat_id", m_config.chat_id},
        {"text", message},
        {"parse_mode", "MarkdownV2"}
    });
}

void TelegramTradingNotifier::sendPriceAlert(const QString& symbol, double current_price,
                                              double target_price, const QString& direction) {
    if (!isConfigured()) return;
    if (!m_config.enable_alerts) return;

    QString emoji = direction == "LONG" ? "🟢" : "🔴";
    QString message = QString(
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "🎯 *PRICE ALERT* %1\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "📈 Symbol: `%2`\n"
        "💰 Current: `%3`\n"
        "🎯 Target: `%4`\n"
        "📊 Direction: %5\n"
        "⏰ %6\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
    ).arg(symbol).arg(symbol).arg(current_price, 0, 'f', 2)
     .arg(target_price, 0, 'f', 2).arg(direction)
     .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm"));

    sendRequest("sendMessage", {
        {"chat_id", m_config.chat_id},
        {"text", message},
        {"parse_mode", "MarkdownV2"}
    });
}

void TelegramTradingNotifier::sendCustomMessage(const QString& message, const QString& parse_mode) {
    if (!isConfigured()) return;

    sendRequest("sendMessage", {
        {"chat_id", m_config.chat_id},
        {"text", message},
        {"parse_mode", parse_mode}
    });
}

void TelegramTradingNotifier::startAutoAlerts(int interval_minutes) {
    if (m_auto_alert_timer) {
        m_auto_alert_timer->stop();
        delete m_auto_alert_timer;
    }

    m_auto_alert_timer = new QTimer(this);
    m_auto_alert_timer->setInterval(interval_minutes * 60 * 1000);

    connect(m_auto_alert_timer, &QTimer::timeout, this, [this]() {
        qDebug() << "Auto alert triggered - scanning market...";
    });

    m_auto_alert_timer->start();
    qDebug() << "Auto alerts started - interval:" << interval_minutes << "minutes";
}

void TelegramTradingNotifier::stopAutoAlerts() {
    if (m_auto_alert_timer) {
        m_auto_alert_timer->stop();
        qDebug() << "Auto alerts stopped";
    }
}

QString TelegramTradingNotifier::formatSignalMessage(const ta::TradingSignal& signal) {
    QString emoji = getSignalEmoji(signal.type);
    QString confidence = getConfidenceLevel(signal.confidence);

    QString message = QString(
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "%1 *TRADING SIGNAL* %2\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n"
        "📊 *Symbol:* `%4`\n"
        "💰 *Price:* `%5`\n"
        "🎯 *Confidence:* %6\n\n"
        "📈 *ANALYSIS*\n"
        "• Trend: %7\n"
        "• Momentum: %8\n"
        "• Strategy: %9\n\n"
        "💰 *RISK MANAGEMENT*\n"
        "• Target: `%10`\n"
        "• Stop Loss: `%11`\n"
        "• Risk/Reward: `1:%12`\n"
        "• Holding: `%13h`\n\n"
        "📋 *INDICATORS*\n"
    ).arg(emoji, ta::SignalGenerator::signalTypeToString(signal.type))
     .arg(signal.symbol).arg(signal.price, 0, 'f', 2).arg(confidence)
     .arg(signal.trend).arg(signal.momentum).arg(signal.strategy)
     .arg(signal.target_price, 0, 'f', 2).arg(signal.stop_loss, 0, 'f', 2)
     .arg(signal.risk_reward_ratio, 0, 'f', 1).arg(signal.holding_period_hours);

    for (auto it = signal.indicator_values.constBegin(); it != signal.indicator_values.constEnd(); ++it) {
        message += QString("• %1: `%2`\n").arg(it.key()).arg(it.value(), 0, 'f', 2);
    }

    if (!signal.reasons.isEmpty()) {
        message += "\n📋 *SIGNALS DETECTED*\n";
        for (const QString& reason : signal.reasons) {
            message += "• " + reason + "\n";
        }
    }

    message += "\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
    message += "⚠️ *DISCLAIMER:* Trading involves risk\n";
    message += "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━";

    return message;
}

QString TelegramTradingNotifier::formatBacktestResult(const ta::BacktestResult& result) {
    QString emoji = result.total_return_percent > 0 ? "🟢" : "🔴";

    QString message = QString(
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
        "📊 *BACKTEST RESULTS*\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n"
        "💰 *Performance*\n"
        "• Initial: `%1`\n"
        "• Final: `%2`\n"
        "• Return: %3%4\n\n"
        "📈 *Statistics*\n"
        "• Trades: `%5`\n"
        "• Win Rate: %6%\n"
        "• Profit Factor: `%7`\n\n"
        "⚠️ *Risk*\n"
        "• Max Drawdown: %8%\n"
        "• Sharpe Ratio: `%9`\n\n"
        "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
    ).arg(result.initial_capital, 0, 'f', 0)
     .arg(result.final_capital, 0, 'f', 0)
     .arg(emoji).arg(result.total_return_percent, 0, 'f', 2)
     .arg(result.total_trades).arg(result.win_rate, 0, 1)
     .arg(result.profit_factor, 0, 'f', 2)
     .arg(result.max_drawdown, 0, 'f', 2)
     .arg(result.sharpe_ratio, 0, 'f', 2);

    return message;
}

QString TelegramTradingNotifier::formatDailySummary(const QJsonObject& summary) {
    QString message = "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
    message += "📊 *DAILY MARKET SUMMARY*\n";
    message += "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n";

    if (summary.contains("top_signals")) {
        message += "🔥 *Top Signals*\n";
        QJsonArray signals = summary["top_signals"].toArray();
        for (int i = 0; i < qMin(3, signals.size()); ++i) {
            QJsonObject sig = signals[i].toObject();
            QString emoji = sig["type"].toString().contains("BUY") ? "🟢" : "🔴";
            message += QString("%1 %2 - %3 (%4%)\n")
                .arg(emoji)
                .arg(sig["symbol"].toString())
                .arg(sig["type"].toString())
                .arg(sig["confidence"].toDouble() * 100, 0, 'f', 0);
        }
    }

    message += "\n⏰ Updated: " + QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm");
    message += "\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━";

    return message;
}

void TelegramTradingNotifier::onNetworkReplyFinished() {}

void TelegramTradingNotifier::sendRequest(const QString& method, const QJsonObject& payload) {
    QString url = QString("https://api.telegram.org/bot%1/%2")
        .arg(m_config.bot_token).arg(method);

    QNetworkRequest request(QUrl(url));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonDocument doc(payload);
    QNetworkReply* reply = m_network_manager->post(request, doc.toJson());

    connect(reply, &QNetworkReply::finished, this, [this, reply, method]() {
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Telegram API error:" << reply->errorString();
            emit errorOccurred(reply->errorString());
            reply->deleteLater();
            return;
        }

        QByteArray response = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(response);
        QJsonObject result = doc.object();

        if (result["ok"].toBool()) {
            QString msg_id = result["result"]["message_id"].toString();
            qDebug() << "Telegram message sent successfully:" << msg_id;
            emit messageSent(true, msg_id);
        } else {
            QString error = result["description"].toString();
            qWarning() << "Telegram API error:" << error;
            emit errorOccurred(error);
        }

        reply->deleteLater();
    });
}

QString TelegramTradingNotifier::escapeMarkdown(const QString& text) {
    QString escaped = text;
    escaped.replace("_", "\\_");
    escaped.replace("*", "\\*");
    escaped.replace("[", "\\[");
    escaped.replace("]", "\\]");
    escaped.replace("(", "\\(");
    escaped.replace(")", "\\)");
    escaped.replace("~", "\\~");
    escaped.replace("`", "\\`");
    return escaped;
}

QString TelegramTradingNotifier::getSignalEmoji(ta::SignalType type) {
    switch (type) {
        case ta::SignalType::STRONG_BUY: return "🟢🟢";
        case ta::SignalType::BUY: return "🟢";
        case ta::SignalType::STRONG_SELL: return "🔴🔴";
        case ta::SignalType::SELL: return "🔴";
        default: return "⚪";
    }
}

QString TelegramTradingNotifier::getConfidenceLevel(double confidence) {
    if (confidence >= 0.85) return "🔴🔴🔴 VERY HIGH";
    if (confidence >= 0.75) return "🟢🟢🟢 HIGH";
    if (confidence >= 0.60) return "🟢 MODERATE";
    if (confidence >= 0.45) return "⚪ LOW";
    return "⚪ VERY LOW";
}

SignalAlertManager* SignalAlertManager::s_instance = nullptr;

SignalAlertManager& SignalAlertManager::instance() {
    if (!s_instance) {
        s_instance = new SignalAlertManager();
    }
    return *s_instance;
}

SignalAlertManager::SignalAlertManager(QObject* parent)
    : QObject(parent)
    , m_telegram_notifier(nullptr)
    , m_min_confidence(0.7) {
    m_config = TelegramConfig();
}

void SignalAlertManager::initialize(const TelegramConfig& config) {
    m_config = config;
    m_watchlist = config.watchlist_symbols;

    if (m_telegram_notifier) delete m_telegram_notifier;
    m_telegram_notifier = new TelegramTradingNotifier(config, this);

    qDebug() << "SignalAlertManager initialized";
}

void SignalAlertManager::setPredictionService(void* service) {
    qDebug() << "Prediction service connected";
}

void SignalAlertManager::checkAndSendAlerts(const QVector<ta::TradingSignal>& signals) {
    for (const auto& signal : signals) {
        processNewSignal(signal);
    }
}

void SignalAlertManager::processNewSignal(const ta::TradingSignal& signal) {
    if (!shouldSendAlert(signal)) return;

    createAlertFromSignal(signal);

    if (m_telegram_notifier && m_telegram_notifier->isConfigured()) {
        m_telegram_notifier->sendSignalAlert(signal);
        emit alertSentToTelegram(m_active_alerts.last(), true);
    }

    emit alertTriggered(m_active_alerts.last());
}

void SignalAlertManager::addToWatchlist(const QString& symbol) {
    if (!m_watchlist.contains(symbol)) {
        m_watchlist.append(symbol);
    }
}

void SignalAlertManager::removeFromWatchlist(const QString& symbol) {
    m_watchlist.removeAll(symbol);
}

bool SignalAlertManager::shouldSendAlert(const ta::TradingSignal& signal) {
    if (signal.type == ta::SignalType::NEUTRAL) return false;
    if (signal.confidence < m_min_confidence) return false;

    if (!m_watchlist.isEmpty() && !m_watchlist.contains(signal.symbol)) {
        return false;
    }

    if (!m_active_alerts.isEmpty()) {
        const auto& last = m_active_alerts.last();
        if (last.symbol == signal.symbol && last.alert_type == ta::SignalGenerator::signalTypeToString(signal.type)) {
            QDateTime last_time = QDateTime::fromString(last.timestamp, Qt::ISODate);
            if (last_time.secsTo(QDateTime::currentDateTime()) < 3600) {
                return false;
            }
        }
    }

    return true;
}

void SignalAlertManager::createAlertFromSignal(const ta::TradingSignal& signal) {
    TradingAlert alert;
    alert.symbol = signal.symbol;
    alert.alert_type = ta::SignalGenerator::signalTypeToString(signal.type);
    alert.price = signal.price;
    alert.target = signal.target_price;
    alert.stop_loss = signal.stop_loss;
    alert.confidence = signal.confidence;
    alert.timestamp = QDateTime::currentDateTime().toString(Qt::ISODate);

    m_active_alerts.append(alert);
}

}