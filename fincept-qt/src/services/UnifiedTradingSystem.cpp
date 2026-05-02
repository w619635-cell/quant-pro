#include "UnifiedTradingSystem.h"
#include <QDebug>
#include <QJsonArray>

namespace fincept::services {

UnifiedTradingSystem* UnifiedTradingSystem::s_instance = nullptr;

UnifiedTradingSystem& UnifiedTradingSystem::instance() {
    if (!s_instance) {
        s_instance = new UnifiedTradingSystem();
    }
    return *s_instance;
}

UnifiedTradingSystem::UnifiedTradingSystem(QObject* parent)
    : QObject(parent)
    , m_fusion_engine(nullptr)
    , m_binance_fetcher(nullptr)
    , m_alpaca_manager(nullptr)
    , m_ai_service(nullptr)
    , m_ai_enhancer(nullptr)
    , m_telegram_notifier(nullptr)
    , m_scan_timer(nullptr) {}

void UnifiedTradingSystem::initialize(const TradingConfig& config) {
    m_config = config;

    qDebug() << "\n╔══════════════════════════════════════════════════════════════════╗";
    qDebug() << "║        🔗 UNIFIED TRADING SYSTEM INITIALIZING...                  ║";
    qDebug() << "╚══════════════════════════════════════════════════════════════════╝\n";

    m_fusion_engine = &ta::AdvancedFusionEngine::instance();
    ta::SignalConfig signal_config;
    signal_config.min_confidence = m_config.min_confidence_threshold;
    signal_config.enable_momentum = true;
    signal_config.enable_mean_reversion = true;
    signal_config.enable_trend_following = true;
    signal_config.enable_breakout = true;
    signal_config.enable_patterns = true;

    ta::BacktestConfig backtest_config;
    backtest_config.initial_capital = 10000.0;
    backtest_config.position_size_percent = m_config.max_position_size_percent;

    notifications::TelegramConfig telegram_config;
    telegram_config.bot_token = m_config.telegram_bot_token;
    telegram_config.chat_id = m_config.telegram_chat_id;
    telegram_config.enable_signals = m_config.enable_telegram_alerts;
    telegram_config.min_confidence_threshold = m_config.min_confidence_threshold;

    m_fusion_engine->initialize(signal_config, backtest_config, telegram_config);

    m_binance_fetcher = new BinanceDataFetcher(this);

    m_alpaca_manager = &alpaca::AlpacaTradingManager::instance();
    m_alpaca_manager->initialize(m_config.alpaca_env);
    m_alpaca_manager->configure(m_config.alpaca_key, m_config.alpaca_secret);

    if (m_config.enable_ai_enhancement && !m_config.openai_key.isEmpty()) {
        m_ai_service = &ai::AIIntegrationService::instance();
        m_ai_service->initialize(ai::LLMProvider::OPENAI);
        m_ai_service->configure(ai::LLMProvider::OPENAI, m_config.openai_key);

        m_ai_enhancer = &ai::SignalAIEnhancer::instance();
        m_ai_enhancer->initialize(m_ai_service);
    }

    if (m_config.enable_telegram_alerts && !m_config.telegram_bot_token.isEmpty()) {
        m_telegram_notifier = new notifications::TelegramTradingNotifier(telegram_config, this);
    }

    m_scan_timer = new QTimer(this);
    m_scan_timer->setInterval(m_config.scan_interval_minutes * 60 * 1000);
    connect(m_scan_timer, &QTimer::timeout, this, &UnifiedTradingSystem::onTimerTriggered);

    qDebug() << "✓ Unified Trading System initialized successfully!";
    qDebug() << "  • Alpaca:" << (m_alpaca_manager->isConfigured() ? "Configured" : "Not configured");
    qDebug() << "  • AI Enhancement:" << (m_config.enable_ai_enhancement ? "Enabled" : "Disabled");
    qDebug() << "  • Telegram Alerts:" << (m_config.enable_telegram_alerts ? "Enabled" : "Disabled");
    qDebug() << "  • Auto Trading:" << (m_config.enable_auto_trading ? "ENABLED" : "Disabled (manual mode)");
    qDebug() << "╚══════════════════════════════════════════════════════════════════╝\n";
}

void UnifiedTradingSystem::start() {
    qDebug() << "🚀 Starting Unified Trading System...";
    m_scan_timer->start();
    emit statusUpdated("Running - Market scanning active");
}

void UnifiedTradingSystem::stop() {
    qDebug() << "🛑 Stopping Unified Trading System...";
    m_scan_timer->stop();
    emit statusUpdated("Stopped");
}

void UnifiedTradingSystem::analyzeSymbol(const QString& symbol) {
    QString binance_symbol = BinanceDataFetcher::formatSymbol(symbol);

    m_binance_fetcher->fetchKlines(binance_symbol, "1h", 100,
        this, [this, symbol](const QString&, QVector<ta::OHLCV> candles) {
        if (candles.size() >= 50) {
            this->onTimerTriggered();
        }
    });
}

void UnifiedTradingSystem::analyzeSymbolWithAI(const QString& symbol) {
    QString binance_symbol = BinanceDataFetcher::formatSymbol(symbol);

    m_binance_fetcher->fetchKlines(binance_symbol, "1h", 100,
        this, [this, symbol](const QString&, QVector<ta::OHLCV> candles) {
        if (candles.size() >= 50) {
            ta::AdvancedSignal signal = m_fusion_engine->analyzeSymbol(symbol, candles);

            QJsonObject technical_data;
            technical_data["signal"] = ta::SignalGenerator::signalTypeToString(signal.base_signal);
            technical_data["confidence"] = signal.overall_confidence;
            technical_data["price"] = signal.entry_price;
            technical_data["target"] = signal.take_profit_1;
            technical_data["stop_loss"] = signal.stop_loss;
            technical_data["market_regime"] = signal.market_regime;
            technical_data["risk_assessment"] = signal.risk_assessment;

            technical_data["RSI"] = 50.0;
            technical_data["MACD"] = 0.0;
            technical_data["ADX"] = 25.0;

            this->performAIEnhancement(symbol, technical_data);
        }
    });
}

void UnifiedTradingSystem::executeSignal(const UnifiedTradingSignal& signal) {
    if (!m_alpaca_manager->isConfigured()) {
        qWarning() << "Alpaca not configured - cannot execute signal";
        emit errorOccurred("Alpaca not configured");
        return;
    }

    if (!shouldExecuteTrade(signal)) {
        qDebug() << "Signal rejected for execution:" << signal.execution_note;
        return;
    }

    double position_size = calculatePositionSize(
        10000.0,
        signal.final_confidence,
        m_config.max_risk_per_trade_percent
    );

    QString side = determineExecutionSide(signal.final_signal);

    m_alpaca_manager->executeSignal(
        signal.symbol,
        side,
        position_size,
        signal.final_confidence,
        signal.target_price,
        signal.stop_loss,
        [this, signal](const QString& order_id, bool success, const QString& message) {
            emit orderExecuted(order_id, success, message);

            if (success && m_config.enable_telegram_alerts && m_telegram_notifier) {
                QString alert_msg = QString(
                    "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
                    "🚀 *ORDER EXECUTED*\n"
                    "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n"
                    "Symbol: %1\n"
                    "Side: %2\n"
                    "Confidence: %3%\n"
                    "Entry: %4\n"
                    "Target: %5\n"
                    "Stop: %6\n"
                    "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
                ).arg(signal.symbol).arg(side)
                 .arg(signal.final_confidence * 100, 0, 'f', 0)
                 .arg(signal.price, 0, 'f', 2)
                 .arg(signal.target_price, 0, 'f', 2)
                 .arg(signal.stop_loss, 0, 'f', 2);

                m_telegram_notifier->sendCustomMessage(alert_msg);
            }
        }
    );
}

void UnifiedTradingSystem::runMarketScan() {
    qDebug() << "\n🔍 Running Market Scan...";

    QStringList symbols = {
        "BTCUSDT", "ETHUSDT", "BNBUSDT", "SOLUSDT", "XRPUSDT",
        "ADAUSDT", "DOGEUSDT", "AVAXUSDT", "DOTUSDT", "MATICUSDT"
    };

    for (const QString& symbol : symbols) {
        QString binance_symbol = BinanceDataFetcher::formatSymbol(symbol);
        m_binance_fetcher->fetchKlines(binance_symbol, "1h", 100,
            this, [this, symbol](const QString&, QVector<ta::OHLCV> candles) {
                if (candles.size() >= 50) {
                    ta::AdvancedSignal signal = this->m_fusion_engine->analyzeSymbol(symbol, candles);

                    UnifiedTradingSignal unified;
                    unified.symbol = symbol;
                    unified.source = "Market Scan";
                    unified.base_signal = signal.base_signal;
                    unified.final_signal = signal.refined_signal;
                    unified.technical_confidence = signal.overall_confidence;
                    unified.final_confidence = signal.overall_confidence;
                    unified.price = signal.entry_price;
                    unified.target_price = signal.take_profit_1;
                    unified.stop_loss = signal.stop_loss;
                    unified.market_regime = signal.market_regime;
                    unified.confirmations = signal.confirmations;
                    unified.warnings = signal.warnings;
                    unified.generated_at = QDateTime::currentDateTime();

                    this->m_recent_signals.append(unified);

                    if (unified.final_confidence >= m_config.min_confidence_threshold &&
                        unified.final_signal != ta::SignalType::NEUTRAL) {
                        emit this->signalGenerated(unified);

                        if (m_config.enable_telegram_alerts) {
                            this->sendTelegramAlert(unified);
                        }

                        if (m_config.enable_auto_trading) {
                            this->executeSignal(unified);
                        }
                    }
                }
            });
    }
}

void UnifiedTradingSystem::runFullAnalysisWithExecution() {
    runMarketScan();
}

void UnifiedTradingSystem::getAccountStatus(std::function<void(const QJsonObject&)> callback) {
    m_alpaca_manager->getAccountSummary(callback);
}

void UnifiedTradingSystem::getOpenPositions(std::function<void(const QJsonArray&)> callback) {
    m_alpaca_manager->getOpenPositions(callback);
}

void UnifiedTradingSystem::setAutoTrading(bool enabled) {
    m_config.enable_auto_trading = enabled;
    qDebug() << "Auto Trading:" << (enabled ? "ENABLED" : "DISABLED");
}

void UnifiedTradingSystem::onTimerTriggered() {
    runMarketScan();
}

void UnifiedTradingSystem::onAIAnalysisComplete(const ai::AIAnalysisResponse& response) {
    qDebug() << "AI Analysis completed - Enhanced confidence:" << response.adjusted_confidence;
}

void UnifiedTradingSystem::onAlpacaOrderComplete(QString order_id, bool success, QString message) {
    qDebug() << "Order" << order_id << ":" << (success ? "SUCCESS" : "FAILED") << message;
}

void UnifiedTradingSystem::setupConnections() {
    connect(m_binance_fetcher, &BinanceDataFetcher::errorOccurred,
            this, &UnifiedTradingSystem::errorOccurred);

    if (m_ai_service) {
        connect(m_ai_service, &ai::AIIntegrationService::errorOccurred,
                this, &UnifiedTradingSystem::errorOccurred);
    }
}

void UnifiedTradingSystem::configureServices() {
    qDebug() << "All services configured";
}

UnifiedTradingSignal UnifiedTradingSystem::createUnifiedSignal(
    const QString& symbol,
    const QVector<ta::OHLCV>& candles,
    const ai::AIAnalysisResponse& ai_response) {

    UnifiedTradingSignal signal;
    signal.symbol = symbol;
    signal.source = "Unified Analysis";

    ta::AdvancedSignal technical = m_fusion_engine->analyzeSymbol(symbol, candles);

    signal.base_signal = technical.base_signal;
    signal.technical_confidence = technical.overall_confidence;
    signal.price = technical.entry_price;
    signal.target_price = technical.take_profit_1;
    signal.stop_loss = technical.stop_loss;
    signal.market_regime = technical.market_regime;
    signal.confirmations = technical.confirmations;
    signal.warnings = technical.warnings;
    signal.technical_data = m_fusion_engine->generateComprehensiveReport(technical);

    if (m_config.enable_ai_enhancement && m_ai_service) {
        signal.ai_enhanced_signal = ta::SignalGenerator::stringToSignalType(
            ai_response.recommendation);
        signal.ai_confidence = ai_response.adjusted_confidence;

        signal.ai_analysis["analysis"] = ai_response.analysis;
        signal.ai_analysis["reasoning"] = ai_response.reasoning;
        signal.ai_analysis["risk_assessment"] = ai_response.risk_assessment;

        for (const QString& conf : ai_response.confirmations) {
            if (!signal.confirmations.contains(conf)) {
                signal.confirmations.append(conf);
            }
        }
        for (const QString& warn : ai_response.warnings) {
            if (!signal.warnings.contains(warn)) {
                signal.warnings.append(warn);
            }
        }

        signal.final_confidence = (signal.technical_confidence + signal.ai_confidence) / 2.0;
        signal.final_signal = signal.ai_confidence > signal.technical_confidence ?
                             signal.ai_enhanced_signal : signal.base_signal;
    }
    else {
        signal.final_confidence = signal.technical_confidence;
        signal.final_signal = signal.base_signal;
    }

    double risk = qAbs(signal.price - signal.stop_loss) / signal.price * 100;
    double reward = qAbs(signal.target_price - signal.price) / signal.price * 100;
    signal.risk_reward_ratio = risk > 0 ? reward / risk : 2.0;

    signal.should_execute = shouldExecuteTrade(signal);
    signal.execution_note = signal.should_execute ? "Approved" : "Rejected - check warnings";

    signal.generated_at = QDateTime::currentDateTime();

    return signal;
}

void UnifiedTradingSystem::fetchAndAnalyzeSymbol(const QString& symbol) {
    QString binance_symbol = BinanceDataFetcher::formatSymbol(symbol);

    m_binance_fetcher->fetchKlines(binance_symbol, "1h", 100,
        this, [this, symbol](const QString&, QVector<ta::OHLCV> candles) {
            if (candles.size() < 50) return;

            if (this->m_config.enable_ai_enhancement && this->m_ai_service) {
                this->performAIEnhancement(symbol, QJsonObject());
            }
            else {
                ta::AdvancedSignal signal = this->m_fusion_engine->analyzeSymbol(symbol, candles);
                UnifiedTradingSignal unified = this->createUnifiedSignal(symbol, candles, ai::AIAnalysisResponse());
                this->logSignal(unified);
                emit this->signalGenerated(unified);
            }
        });
}

void UnifiedTradingSystem::performAIEnhancement(const QString& symbol, const QJsonObject& technical_analysis) {
    if (!m_ai_service) return;

    ai::AIAnalysisRequest request;
    request.symbol = symbol;
    request.market_data_summary = "Analyzing trading opportunity";
    request.current_signal = "Need analysis";
    request.confidence = 0.5;

    m_ai_service->analyzeMarket(request, [this, symbol](const ai::AIAnalysisResponse& response) {
        QString binance_symbol = BinanceDataFetcher::formatSymbol(symbol);
        this->m_binance_fetcher->fetchKlines(binance_symbol, "1h", 100,
            this, [this, symbol, response](const QString&, QVector<ta::OHLCV> candles) {
                if (candles.size() >= 50) {
                    UnifiedTradingSignal unified = this->createUnifiedSignal(symbol, candles, response);
                    this->logSignal(unified);
                    emit this->signalGenerated(unified);

                    if (unified.should_execute && this->m_config.enable_auto_trading) {
                        this->executeSignal(unified);
                    }
                }
            });
    });
}

bool UnifiedTradingSystem::shouldExecuteTrade(const UnifiedTradingSignal& signal) {
    if (signal.final_confidence < m_config.min_confidence_threshold) {
        signal.execution_note = "Confidence below threshold";
        return false;
    }

    if (signal.final_signal == ta::SignalType::NEUTRAL) {
        signal.execution_note = "Neutral signal";
        return false;
    }

    if (!signal.warnings.isEmpty()) {
        int high_risk_warnings = 0;
        for (const QString& warn : signal.warnings) {
            if (warn.contains("High volatility") || warn.contains("extreme")) {
                high_risk_warnings++;
            }
        }
        if (high_risk_warnings > 1) {
            signal.execution_note = "Too many high-risk warnings";
            return false;
        }
    }

    if (signal.risk_reward_ratio < 1.5) {
        signal.execution_note = "Risk/Reward ratio too low";
        return false;
    }

    return true;
}

void UnifiedTradingSystem::sendTelegramAlert(const UnifiedTradingSignal& signal) {
    if (!m_telegram_notifier || !m_telegram_notifier->isConfigured()) return;

    ta::TradingSignal ta_signal;
    ta_signal.type = signal.final_signal;
    ta_signal.symbol = signal.symbol;
    ta_signal.price = signal.price;
    ta_signal.confidence = signal.final_confidence;
    ta_signal.target_price = signal.target_price;
    ta_signal.stop_loss = signal.stop_loss;
    ta_signal.strategy = signal.source;
    ta_signal.trend = signal.market_regime;

    m_telegram_notifier->sendSignalAlert(ta_signal);
}

double UnifiedTradingSystem::calculatePositionSize(double portfolio_value,
                                                    double confidence,
                                                    double risk_percent) {
    double base_size = portfolio_value * (m_config.max_position_size_percent / 100.0);
    double confidence_multiplier = 0.5 + (confidence * 0.5);
    double risk_multiplier = risk_percent / m_config.max_risk_per_trade_percent;

    return base_size * confidence_multiplier * risk_multiplier;
}

QString UnifiedTradingSystem::determineExecutionSide(const ta::SignalType& signal_type) {
    switch (signal_type) {
        case ta::SignalType::STRONG_BUY:
        case ta::SignalType::BUY:
            return "MARKET_BUY";
        case ta::SignalType::STRONG_SELL:
        case ta::SignalType::SELL:
            return "MARKET_SELL";
        default:
            return "NONE";
    }
}

void UnifiedTradingSystem::logSignal(const UnifiedTradingSignal& signal) {
    QString type_str = ta::SignalGenerator::signalTypeToString(signal.final_signal);
    QString emoji = ta::SignalGenerator::signalToEmoji(signal.final_signal);

    qDebug() << "\n" << emoji << "Signal Generated:" << type_str
             << "for" << signal.symbol
             << "| Conf:" << signal.final_confidence * 100 << "%"
             << "| Price:" << signal.price
             << "| Target:" << signal.target_price
             << "| SL:" << signal.stop_loss;
}

QString UnifiedTradingSystem::formatSignalForDisplay(const UnifiedTradingSignal& signal) {
    QString output;

    output += "═══════════════════════════════════════════════════════════\n";
    output += "  " + signal.symbol + " - " + ta::SignalGenerator::signalTypeToString(signal.final_signal) + "\n";
    output += "═══════════════════════════════════════════════════════════\n\n";

    output += "Confidence: " + QString::number(signal.final_confidence * 100, 'f', 1) + "%\n";
    output += "Entry: " + QString::number(signal.price, 'f', 2) + "\n";
    output += "Target: " + QString::number(signal.target_price, 'f', 2) + "\n";
    output += "Stop Loss: " + QString::number(signal.stop_loss, 'f', 2) + "\n";
    output += "Risk/Reward: 1:" + QString::number(signal.risk_reward_ratio, 'f', 1) + "\n\n";

    if (!signal.confirmations.isEmpty()) {
        output += "Confirmations:\n";
        for (const QString& conf : signal.confirmations) {
            output += "  ✓ " + conf + "\n";
        }
        output += "\n";
    }

    if (!signal.warnings.isEmpty()) {
        output += "Warnings:\n";
        for (const QString& warn : signal.warnings) {
            output += "  ⚠️ " + warn + "\n";
        }
        output += "\n";
    }

    output += "Execution: " + signal.execution_note + "\n";
    output += "═══════════════════════════════════════════════════════════\n";

    return output;
}

TradingSession::TradingSession(QObject* parent)
    : QObject(parent)
    , m_entry_price(0)
    , m_position_size(0)
    , m_stop_loss(0)
    , m_target(0)
    , m_is_active(false)
    , m_current_pnl(0)
    , m_pnl_percent(0) {}

void TradingSession::startSession(const QString& symbol,
                                  const UnifiedTradingSignal& signal,
                                  double position_size) {
    m_symbol = symbol;
    m_entry_price = signal.price;
    m_position_size = position_size;
    m_stop_loss = signal.stop_loss;
    m_target = signal.target_price;
    m_is_active = true;
    m_entry_time = QDateTime::currentDateTime();
    m_entry_reason = ta::SignalGenerator::signalTypeToString(signal.final_signal);

    qDebug() << "Trading session started for" << symbol << "at" << m_entry_price;
}

void TradingSession::addTakeProfitLevel(double price, double percent_to_close) {
    m_take_profit_levels.append({price, percent_to_close});
}

void TradingSession::updateStopLoss(double new_stop_loss) {
    m_stop_loss = new_stop_loss;
    qDebug() << "Stop loss updated to" << m_stop_loss;
}

void TradingSession::closePosition(double reason_code) {
    closeWithReason(QString("Reason: %1").arg(reason_code));
}

bool TradingSession::isActive() const {
    return m_is_active;
}

QString TradingSession::getSymbol() const {
    return m_symbol;
}

double TradingSession::getEntryPrice() const {
    return m_entry_price;
}

double TradingSession::getCurrentPnL() const {
    return m_current_pnl;
}

double TradingSession::getPnLPercent() const {
    return m_pnl_percent;
}

TradingSession::SessionMetrics TradingSession::getMetrics() const {
    SessionMetrics metrics;
    metrics.entry_price = m_entry_price;
    metrics.current_price = m_entry_price;
    metrics.position_size = m_position_size;
    metrics.stop_loss = m_stop_loss;
    metrics.target = m_target;
    metrics.realized_pnl = m_current_pnl;
    metrics.unrealized_pnl = m_current_pnl;
    metrics.holding_minutes = m_entry_time.secsTo(QDateTime::currentDateTime()) / 60;
    metrics.status = m_is_active ? "ACTIVE" : "CLOSED";
    metrics.entry_time = m_entry_time.toString(Qt::ISODate);
    return metrics;
}

void TradingSession::updatePnL(double current_price) {
    m_current_pnl = (current_price - m_entry_price) * m_position_size;
    m_pnl_percent = m_entry_price > 0 ? ((current_price - m_entry_price) / m_entry_price) * 100 : 0;

    emit pnlUpdated(m_current_pnl);

    for (const auto& tp : m_take_profit_levels) {
        if (current_price >= tp.first && m_is_active) {
            emit takeProfitHit(tp.first);
        }
    }

    if (m_is_active && current_price <= m_stop_loss) {
        closeWithReason("Stop Loss Hit");
        emit stopLossHit();
    }

    if (m_is_active && current_price >= m_target) {
        closeWithReason("Target Reached");
        emit takeProfitHit(m_target);
    }
}

void TradingSession::closeWithReason(const QString& reason) {
    if (!m_is_active) return;

    m_is_active = false;
    qDebug() << "Position closed for" << m_symbol << "- PnL:" << m_current_pnl << reason;

    emit positionClosed(m_current_pnl, reason);
}

}