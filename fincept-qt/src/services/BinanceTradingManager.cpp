#include "BinanceTradingManager.h"
#include <QDebug>
#include <QJsonArray>

namespace fincept::services {

BinanceTradingManager* BinanceTradingManager::s_instance = nullptr;

BinanceTradingManager& BinanceTradingManager::instance() {
    if (!s_instance) {
        s_instance = new BinanceTradingManager();
    }
    return *s_instance;
}

BinanceTradingManager::BinanceTradingManager(QObject* parent)
    : QObject(parent)
    , m_binance_fetcher(nullptr)
    , m_fusion_engine(nullptr)
    , m_scan_timer(nullptr) {}

void BinanceTradingManager::initialize(const BinanceTradingConfig& config) {
    m_config = config;

    qDebug() << "\n╔══════════════════════════════════════════════════════════════════╗";
    qDebug() << "║           💰 BINANCE TRADING MANAGER INITIALIZED                 ║";
    qDebug() << "╚══════════════════════════════════════════════════════════════════╝\n";

    m_binance_fetcher = new BinanceDataFetcher(this);

    m_fusion_engine = &ta::AdvancedFusionEngine::instance();

    ta::SignalConfig signal_config;
    signal_config.min_confidence = 0.65;
    signal_config.enable_momentum = true;
    signal_config.enable_mean_reversion = true;
    signal_config.enable_trend_following = true;
    signal_config.enable_breakout = true;
    signal_config.enable_patterns = true;

    ta::BacktestConfig backtest_config;
    backtest_config.initial_capital = 10000.0;
    backtest_config.position_size_percent = 10.0;

    notifications::TelegramConfig telegram_config;
    telegram_config.enable_signals = m_config.enable_trade_alerts;

    m_fusion_engine->initialize(signal_config, backtest_config, telegram_config);

    QString mode_str = "DATA_ONLY";
    if (m_config.mode == BinanceTradingMode::PAPER_TRADING) mode_str = "PAPER";
    else if (m_config.mode == BinanceTradingMode::LIVE_TRADING) mode_str = "LIVE";

    qDebug() << "Mode:" << mode_str;
    qDebug() << "Can Trade:" << (canTrade() ? "YES" : "NO (Read-Only)");
    qDebug() << "Whitelist:" << m_config.whitelist_symbols.join(", ");
    qDebug() << "Trade Alerts:" << (m_config.enable_trade_alerts ? "Enabled" : "Disabled");
    qDebug() << "═══════════════════════════════════════════════════════════════\n";
}

void BinanceTradingManager::startMarketScan(int interval_minutes) {
    if (m_scan_timer) {
        m_scan_timer->stop();
        delete m_scan_timer;
    }

    m_scan_timer = new QTimer(this);
    m_scan_timer->setInterval(interval_minutes * 60 * 1000);
    connect(m_scan_timer, &QTimer::timeout, this, &BinanceTradingManager::onScanTimerTriggered);
    m_scan_timer->start();

    qDebug() << "🔄 Market scan started - interval:" << interval_minutes << "minutes";

    onScanTimerTriggered();
}

void BinanceTradingManager::stopMarketScan() {
    if (m_scan_timer) {
        m_scan_timer->stop();
        qDebug() << "🛑 Market scan stopped";
    }
}

void BinanceTradingManager::analyzeSymbol(const QString& symbol) {
    QString binance_symbol = BinanceDataFetcher::formatSymbol(symbol);

    m_binance_fetcher->fetchKlines(binance_symbol, "1h", 100,
        this, [this, symbol](const QString&, QVector<ta::OHLCV> candles) {
            if (candles.size() >= 50) {
                this->processSymbolAnalysis(symbol, candles);
            }
        });

    m_binance_fetcher->fetchTicker(binance_symbol,
        this, [this, symbol](const QString&, double price, double change) {
            this->cachePrice(symbol, price);
            emit priceUpdated(symbol, price);
        });
}

void BinanceTradingManager::analyzeMultipleSymbols(const QStringList& symbols) {
    for (const QString& symbol : symbols) {
        analyzeSymbol(symbol);
    }
}

void BinanceTradingManager::getCurrentPrice(const QString& symbol, std::function<void(double)> callback) {
    if (m_cached_prices.contains(symbol)) {
        callback(m_cached_prices[symbol]);
        return;
    }

    QString binance_symbol = BinanceDataFetcher::formatSymbol(symbol);
    m_binance_fetcher->fetchTicker(binance_symbol,
        this, [this, symbol, callback](const QString&, double price, double) {
            cachePrice(symbol, price);
            callback(price);
        });
}

void BinanceTradingManager::getMultiplePrices(const QStringList& symbols, std::function<void(const QMap<QString, double>&)> callback) {
    QMap<QString, double> prices;

    for (const QString& symbol : symbols) {
        if (m_cached_prices.contains(symbol)) {
            prices[symbol] = m_cached_prices[symbol];
        }
    }

    if (prices.size() == symbols.size()) {
        callback(prices);
        return;
    }

    for (const QString& symbol : symbols) {
        QString binance_symbol = BinanceDataFetcher::formatSymbol(symbol);
        m_binance_fetcher->fetchTicker(binance_symbol,
            this, [this, symbol, callback, prices](const QString&, double price, double) mutable {
                cachePrice(symbol, price);
                prices[symbol] = price;

                if (prices.size() >= 10) {
                    callback(prices);
                }
            });
    }
}

void BinanceTradingManager::placeTestOrder(const QString& symbol, const QString& side, double quantity) {
    if (!canTrade()) {
        qDebug() << "⚠️ Cannot place order - Trading not enabled";
        qDebug() << "   Enable 'Trading' permission in Binance API";
        emit errorOccurred("Trading not enabled - requires Enable Trading permission");
        return;
    }

    qDebug() << "📝 Would place order: " << side << quantity << symbol;
}

QString BinanceTradingManager::getMarketSummary() {
    QString summary = "\n═══════════════════════════════════════════════════════════\n";
    summary += "                    📊 MARKET SUMMARY\n";
    summary += "═══════════════════════════════════════════════════════════\n\n";

    if (m_cached_prices.isEmpty()) {
        summary += "   No data available. Run market scan first.\n";
    } else {
        summary += "   Top Prices:\n";
        int count = 0;
        for (auto it = m_cached_prices.constBegin(); it != m_cached_prices.constEnd() && count < 5; ++it) {
            summary += QString("   %1: $%2\n").arg(it.key()).arg(it.value(), 0, 'f', 2);
            count++;
        }
    }

    summary += "\n   Recent Signals: " + QString::number(m_recent_signals.size()) + "\n";

    for (const auto& sig : m_recent_signals.takeLast(3)) {
        QString emoji = ta::SignalGenerator::signalToEmoji(sig.final_signal);
        summary += QString("   %1 %2: %3 (Conf: %4%)\n")
            .arg(emoji)
            .arg(sig.symbol)
            .arg(ta::SignalGenerator::signalTypeToString(sig.final_signal))
            .arg(sig.final_confidence * 100, 0, 'f', 0);
    }

    summary += "\n═══════════════════════════════════════════════════════════\n";
    return summary;
}

void BinanceTradingManager::onScanTimerTriggered() {
    qDebug() << "\n🔄 Running market scan...";

    QStringList default_symbols = {
        "BTCUSDT", "ETHUSDT", "BNBUSDT", "SOLUSDT", "XRPUSDT",
        "ADAUSDT", "DOGEUSDT", "AVAXUSDT", "DOTUSDT", "MATICUSDT"
    };

    if (!m_config.whitelist_symbols.isEmpty()) {
        default_symbols = m_config.whitelist_symbols;
    }

    analyzeMultipleSymbols(default_symbols);

    emit statusUpdated("Scanning market: " + default_symbols.join(", "));
}

void BinanceTradingManager::onPriceFetched(const QString& symbol, double price) {
    cachePrice(symbol, price);
    emit priceUpdated(symbol, price);
}

void BinanceTradingManager::onKlinesFetched(const QString& symbol, QVector<ta::OHLCV> candles) {
    if (candles.size() >= 50) {
        cacheCandles(symbol, candles);
        processSymbolAnalysis(symbol, candles);
    }
}

void BinanceTradingManager::processSymbolAnalysis(const QString& symbol, const QVector<ta::OHLCV>& candles) {
    ta::AdvancedSignal signal = m_fusion_engine->analyzeSymbol(symbol, candles);

    UnifiedTradingSignal unified;
    unified.symbol = symbol;
    unified.source = "Binance";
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

    double risk = qAbs(unified.price - unified.stop_loss) / unified.price * 100;
    double reward = qAbs(unified.target_price - unified.price) / unified.price * 100;
    unified.risk_reward_ratio = risk > 0 ? reward / risk : 2.0;

    unified.should_execute = shouldExecuteOrder(unified);
    unified.execution_note = canTrade() ? (unified.should_execute ? "Ready for execution" : "Signal rejected") : "Read-only mode";

    m_recent_signals.append(unified);

    if (m_recent_signals.size() > 50) {
        m_recent_signals.removeFirst();
    }

    emit signalGenerated(unified);

    if (unified.final_confidence >= 0.65 && unified.final_signal != ta::SignalType::NEUTRAL) {
        sendTradeAlert(unified);

        qDebug() << "\n" << ta::SignalGenerator::signalToEmoji(unified.final_signal)
                 << "Signal:" << ta::SignalGenerator::signalTypeToString(unified.final_signal)
                 << "|" << symbol
                 << "| Conf:" << unified.final_confidence * 100 << "%"
                 << "| Price:" << unified.price
                 << "| Target:" << unified.target_price
                 << "| SL:" << unified.stop_loss;
    }
}

UnifiedTradingSignal BinanceTradingManager::createSignal(const QString& symbol, const QVector<ta::OHLCV>& candles) {
    UnifiedTradingSignal signal;
    signal.symbol = symbol;
    return signal;
}

void BinanceTradingManager::sendTradeAlert(const UnifiedTradingSignal& signal) {
    if (!m_config.enable_trade_alerts) return;

    QString type_str = ta::SignalGenerator::signalTypeToString(signal.final_signal);
    QString emoji = ta::SignalGenerator::signalToEmoji(signal.final_signal);

    qDebug() << "\n" << emoji << "TRADE ALERT - " << signal.symbol;
    qDebug() << "   Signal: " << type_str;
    qDebug() << "   Price: $" << signal.price;
    qDebug() << "   Target: $" << signal.target_price;
    qDebug() << "   Stop: $" << signal.stop_loss;
    qDebug() << "   R/R: 1:" << signal.risk_reward_ratio;

    if (!canTrade()) {
        qDebug() << "   ⚠️ Execute manually - Trading not enabled";
    }
}

bool BinanceTradingManager::shouldExecuteOrder(const UnifiedTradingSignal& signal) {
    if (!canTrade()) return false;

    if (signal.final_confidence < 0.65) return false;
    if (signal.final_signal == ta::SignalType::NEUTRAL) return false;
    if (signal.risk_reward_ratio < 1.5) return false;

    return true;
}

void BinanceTradingManager::cachePrice(const QString& symbol, double price) {
    m_cached_prices[symbol] = price;
}

void BinanceTradingManager::cacheCandles(const QString& symbol, const QVector<ta::OHLCV>& candles) {
    m_candle_cache[symbol] = candles;
}

}