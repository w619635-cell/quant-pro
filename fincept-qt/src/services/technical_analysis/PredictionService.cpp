#include "PredictionService.h"
#include <QDebug>

namespace fincept::services {

PredictionService* PredictionService::s_instance = nullptr;

PredictionService& PredictionService::instance() {
    if (!s_instance) {
        s_instance = new PredictionService();
    }
    return *s_instance;
}

PredictionService::PredictionService(QObject* parent)
    : QObject(parent)
    , m_signal_generator(nullptr)
    , m_backtest_engine(nullptr)
    , m_scan_timer(nullptr) {
    m_signal_config = ta::SignalConfig();
    m_backtest_config = ta::BacktestConfig();
}

void PredictionService::initialize(const ta::SignalConfig& signal_config,
                                    const ta::BacktestConfig& backtest_config) {
    m_signal_config = signal_config;
    m_backtest_config = backtest_config;

    if (m_signal_generator) delete m_signal_generator;
    m_signal_generator = new ta::SignalGenerator(m_signal_config, this);

    if (m_backtest_engine) delete m_backtest_engine;
    m_backtest_engine = new ta::BacktestEngine(m_backtest_config, this);

    qDebug() << "PredictionService initialized with signal config and backtest config";
}

ta::TradingSignal PredictionService::analyzeSymbol(const QString& symbol,
                                                     const QVector<ta::OHLCV>& candles) {
    if (!m_signal_generator) {
        qWarning() << "SignalGenerator not initialized";
        ta::TradingSignal empty;
        empty.type = ta::SignalType::NEUTRAL;
        return empty;
    }

    if (candles.isEmpty()) {
        qWarning() << "No candle data for" << symbol;
        ta::TradingSignal empty;
        empty.type = ta::SignalType::NEUTRAL;
        empty.symbol = symbol;
        return empty;
    }

    double current_price = candles.last().close;
    ta::TradingSignal signal = m_signal_generator->generateCompositeSignal(symbol, candles, current_price);

    logSignal(signal);
    emit signalGenerated(signal);

    return signal;
}

QVector<ta::TradingSignal> PredictionService::scanMarket(const QMap<QString, QVector<ta::OHLCV>>& market_data) {
    if (!m_signal_generator) {
        qWarning() << "SignalGenerator not initialized";
        return {};
    }

    QVector<ta::TradingSignal> signals = m_signal_generator->scanMultipleSymbols(market_data);

    m_last_scan_time = QDateTime::currentDateTime();

    qDebug() << "Market scan completed. Found" << signals.size() << "signals";

    emit scanCompleted(signals);

    return signals;
}

ta::BacktestResult PredictionService::backtestStrategy(const QString& symbol,
                                                        const QVector<ta::OHLCV>& historical_data,
                                                        const QString& start_date,
                                                        const QString& end_date) {
    if (!m_signal_generator || !m_backtest_engine) {
        qWarning() << "Services not initialized";
        ta::BacktestResult empty;
        return empty;
    }

    ta::BacktestResult result = m_backtest_engine->runBacktest(
        symbol, historical_data, m_signal_generator, start_date, end_date);

    qDebug() << "Backtest for" << symbol << "- Return:" << result.total_return_percent << "%";

    emit backtestCompleted(result);

    return result;
}

QString PredictionService::generateTradingPlan(const ta::TradingSignal& signal) {
    QString plan;

    plan += "═══════════════════════════════════════════════════════\n";
    plan += "           📊 PLAN DE TRADING - " + signal.symbol + "\n";
    plan += "═══════════════════════════════════════════════════════\n\n";

    QString recommendation = formatRecommendation(signal.type);
    plan += "🎯 RECOMANDARE: " + recommendation + "\n";
    plan += "   Încredere: " + formatConfidence(signal.confidence) + "\n";
    plan += "   Strategie: " + signal.strategy + "\n\n";

    plan += "📈 ANALIZA TEHNICA:\n";
    plan += "   • Trend: " + signal.trend + "\n";
    plan += "   • Momentum: " + signal.momentum + "\n";
    plan += "   • Putere: " + QString::number(signal.strength * 100, 'f', 1) + "%\n\n";

    if (signal.type != ta::SignalType::NEUTRAL) {
        plan += "💰 GESTIONARE RISC:\n";
        plan += "   • Preț actual: " + QString::number(signal.price, 'f', 2) + "\n";
        plan += "   • Target: " + QString::number(signal.target_price, 'f', 2);
        plan += " (+" + QString::number((signal.target_price - signal.price) / signal.price * 100, 'f', 1) + "%)\n";
        plan += "   • Stop Loss: " + QString::number(signal.stop_loss, 'f', 2);
        plan += " (" + QString::number((signal.stop_loss - signal.price) / signal.price * 100, 'f', 1) + "%)\n";
        plan += "   • Risk/Reward: 1:" + QString::number(signal.risk_reward_ratio, 'f', 1) + "\n";
        plan += "   • Perioadă estimată: " + QString::number(signal.holding_period_hours) + " ore\n\n";
    }

    if (!signal.reasons.isEmpty()) {
        plan += "📋 INDICATORI CHEIE:\n";
        for (const QString& reason : signal.reasons) {
            plan += "   ✓ " + reason + "\n";
        }
        plan += "\n";
    }

    plan += "⚠️ DISCLAIMER:\n";
    plan += "Acest plan este generat automat pe baza analizei tehnice.\n";
    plan += "Nu reprezintă sfat financiar. Trading-ul implică risc.\n";
    plan += "Testează întotdeauna pe paper trading înainte de real.\n";
    plan += "═══════════════════════════════════════════════════════\n";

    m_last_signal_message = plan;

    return plan;
}

QJsonObject PredictionService::getMarketSummary() {
    QJsonObject summary;

    summary["timestamp"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    summary["service"] = "PredictionService v1.0";
    summary["status"] = m_signal_generator ? "active" : "inactive";

    QJsonObject config;
    config["rsi_oversold"] = m_signal_config.rsi_oversold;
    config["rsi_overbought"] = m_signal_config.rsi_overbought;
    config["min_confidence"] = m_signal_config.min_confidence;
    config["strategies_enabled"] = QJsonArray({
        m_signal_config.enable_momentum ? "momentum" : "",
        m_signal_config.enable_mean_reversion ? "mean_reversion" : "",
        m_signal_config.enable_trend_following ? "trend_following" : "",
        m_signal_config.enable_breakout ? "breakout" : "",
        m_signal_config.enable_patterns ? "patterns" : ""
    });

    summary["config"] = config;

    if (m_last_scan_time.isValid()) {
        summary["last_scan"] = m_last_scan_time.toString(Qt::ISODate);
    }

    return summary;
}

void PredictionService::setUpdateInterval(int minutes) {
    if (m_scan_timer) {
        m_scan_timer->setInterval(minutes * 60 * 1000);
    }
}

void PredictionService::startAutoScan() {
    if (!m_scan_timer) {
        m_scan_timer = new QTimer(this);
        connect(m_scan_timer, &QTimer::timeout, this, [this]() {
            emit scanCompleted({});
        });
    }
    m_scan_timer->start(15 * 60 * 1000);
    qDebug() << "Auto scan started - interval: 15 minutes";
}

void PredictionService::stopAutoScan() {
    if (m_scan_timer) {
        m_scan_timer->stop();
        qDebug() << "Auto scan stopped";
    }
}

void PredictionService::logSignal(const ta::TradingSignal& signal) {
    qDebug() << "Signal generated for" << signal.symbol << ":"
             << ta::SignalGenerator::signalTypeToString(signal.type)
             << "confidence:" << signal.confidence;
}

QString PredictionService::formatConfidence(double confidence) {
    if (confidence >= 0.8) return "Foarte Ridicată (" + QString::number(confidence * 100, 'f', 0) + "%)";
    if (confidence >= 0.6) return "Ridicată (" + QString::number(confidence * 100, 'f', 0) + "%)";
    if (confidence >= 0.4) return "Moderată (" + QString::number(confidence * 100, 'f', 0) + "%)";
    return "Scăzută (" + QString::number(confidence * 100, 'f', 0) + "%)";
}

QString PredictionService::formatRecommendation(ta::SignalType type) {
    switch (type) {
        case ta::SignalType::STRONG_BUY: return "🟢🟢 CUMPĂRĂ URGENT";
        case ta::SignalType::BUY: return "🟢 CUMPĂRĂ";
        case ta::SignalType::STRONG_SELL: return "🔴🔴 VÂNDĂ URGENT";
        case ta::SignalType::SELL: return "🔴 VÂNDĂ";
        default: return "⚪ AȘTEAPTĂ";
    }
}

}