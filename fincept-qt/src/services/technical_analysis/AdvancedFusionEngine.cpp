#include "AdvancedFusionEngine.h"
#include <algorithm>
#include <QDebug>

namespace fincept::services {

AdvancedFusionEngine* AdvancedFusionEngine::s_instance = nullptr;

AdvancedFusionEngine& AdvancedFusionEngine::instance() {
    if (!s_instance) {
        s_instance = new AdvancedFusionEngine();
    }
    return *s_instance;
}

AdvancedFusionEngine::AdvancedFusionEngine(QObject* parent)
    : QObject(parent)
    , m_signal_generator(nullptr)
    , m_backtest_engine(nullptr)
    , m_telegram_notifier(nullptr) {
    m_signal_config = ta::SignalConfig();
    m_backtest_config = ta::BacktestConfig();
    m_telegram_config = notifications::TelegramConfig();
}

void AdvancedFusionEngine::initialize(
    const ta::SignalConfig& signal_config,
    const ta::BacktestConfig& backtest_config,
    const notifications::TelegramConfig& telegram_config
) {
    m_signal_config = signal_config;
    m_backtest_config = backtest_config;
    m_telegram_config = telegram_config;

    if (m_signal_generator) delete m_signal_generator;
    m_signal_generator = new ta::SignalGenerator(m_signal_config, this);

    if (m_backtest_engine) delete m_backtest_engine;
    m_backtest_engine = new ta::BacktestEngine(m_backtest_config, this);

    if (!m_telegram_config.bot_token.isEmpty() && !m_telegram_config.chat_id.isEmpty()) {
        if (m_telegram_notifier) delete m_telegram_notifier;
        m_telegram_notifier = new notifications::TelegramTradingNotifier(m_telegram_config, this);
    }

    qDebug() << "AdvancedFusionEngine initialized - Maximum Performance Mode";
}

AdvancedSignal AdvancedFusionEngine::analyzeSymbol(const QString& symbol,
                                                     const QVector<ta::OHLCV>& candles) {
    if (!m_signal_generator || candles.size() < 50) {
        AdvancedSignal empty;
        empty.base_signal = ta::SignalType::NEUTRAL;
        empty.refined_signal = ta::SignalType::NEUTRAL;
        return empty;
    }

    ta::IndicatorSet indicators = ta::TechnicalIndicators::calculateAll(candles);

    ta::IchimokuCloud ichimoku = ta::AdvancedIndicators::calculateIchimoku(candles, 9, 26, 52);

    ta::SupertrendResult supertrend = ta::AdvancedIndicators::calculateSupertrend(candles, 10, 3.0);

    QVector<double> closes;
    for (const auto& c : candles) closes.append(c.close);

    QVector<double> rsi_series = ta::TechnicalIndicators::calculateRSISeries(closes, 14);
    ta::DivergenceResult divergence = ta::AdvancedIndicators::detectRSIDivergence(closes, rsi_series, 20);

    QVector<double> macd_hist;
    double macd, signal, hist;
    ta::TechnicalIndicators::calculateMACD(closes, macd, signal, hist);
    for (int i = qMax(0, (int)closes.size() - 20); i < (int)closes.size(); ++i) {
        macd_hist.append(hist);
    }
    ta::DivergenceResult macd_div = ta::AdvancedIndicators::detectMACDDivergence(closes, macd_hist, 20);

    if (macd_div.strength > divergence.strength) divergence = macd_div;

    ta::MarketStructure structure = ta::AdvancedIndicators::detectMarketStructure(candles, closes, 20);

    QVector<ta::PatternResult> patterns = ta::PatternRecognition::analyzeRecentPatterns(candles, 5);

    AdvancedSignal advanced = createAdvancedSignal(
        symbol, candles, indicators, ichimoku, supertrend,
        divergence, structure, patterns
    );

    advanced.refined_signal = refineSignalWithMultiFactor(
        advanced.base_signal, indicators, ichimoku, supertrend,
        divergence, structure, advanced.overall_confidence
    );

    advanced.overall_confidence = calculateOverallConfidence(
        indicators, ichimoku, supertrend, divergence, structure, patterns
    );

    advanced.expected_value = calculateExpectedValue(advanced, indicators);
    advanced.confidence_level = (int)(advanced.overall_confidence * 100);

    calculateTakeProfitLevels(
        candles.last(), indicators,
        advanced.take_profit_1, advanced.take_profit_2, advanced.take_profit_3,
        advanced.stop_loss
    );

    advanced.risk_assessment = assessRiskLevel(advanced, analyzeMarketContext(candles)) == 1 ? "LOW" :
                               assessRiskLevel(advanced, analyzeMarketContext(candles)) == 2 ? "MEDIUM" : "HIGH";

    advanced.signal_time = QDateTime::currentDateTime();
    advanced.valid_until_minutes = (indicators.adx > 30) ? 120 : 60;

    emit advancedSignalGenerated(advanced);

    if (advanced.overall_confidence >= m_confidence_threshold && m_telegram_notifier) {
        sendSignalToTelegram(advanced);
    }

    return advanced;
}

MultiTimeframeAnalysis AdvancedFusionEngine::analyzeMultiTimeframe(
    const QString& symbol,
    const QVector<ta::OHLCV>& primary_data,
    const QVector<ta::OHLCV>& secondary_data
) {
    MultiTimeframeAnalysis mtf;
    mtf.symbol = symbol;
    mtf.primary_timeframe = "1h";
    mtf.secondary_timeframe = "4h";

    mtf.primary_signal = analyzeSymbol(symbol, primary_data);
    mtf.secondary_signal = analyzeSymbol(symbol, secondary_data);

    int aligned_count = 0;
    if (mtf.primary_signal.base_signal == mtf.secondary_signal.base_signal) aligned_count += 2;
    if (mtf.primary_signal.market_regime == mtf.secondary_signal.market_regime) aligned_count += 1;

    mtf.alignment_score = (double)aligned_count / 3.0;
    mtf.alignment = mtf.alignment_score >= 0.66;

    if (mtf.alignment && mtf.primary_signal.overall_confidence >= 0.7) {
        mtf.recommendation = "STRONG_CONFIRM - ENTER";
    }
    else if (mtf.alignment_score >= 0.5) {
        mtf.recommendation = "WEAK_CONFIRM - WAIT";
    }
    else {
        mtf.recommendation = "NO_ALIGNMENT - AVOID";
    }

    return mtf;
}

QVector<AdvancedSignal> AdvancedFusionEngine::scanMarket(
    const QMap<QString, QVector<ta::OHLCV>>& market_data,
    const QString& timeframe
) {
    QVector<AdvancedSignal> signals;

    for (auto it = market_data.constBegin(); it != market_data.constEnd(); ++it) {
        const QString& symbol = it.key();
        const QVector<ta::OHLCV>& candles = it.value();

        if (candles.size() >= 50) {
            AdvancedSignal signal = analyzeSymbol(symbol, candles);
            signal.entry_price = candles.last().close;
            signals.append(signal);
        }
    }

    std::sort(signals.begin(), signals.end(), [](const AdvancedSignal& a, const AdvancedSignal& b) {
        return a.overall_confidence > b.overall_confidence;
    });

    emit scanCompleted(signals);
    return signals;
}

MarketContext AdvancedFusionEngine::analyzeMarketContext(const QVector<ta::OHLCV>& candles) {
    MarketContext context;

    if (candles.size() < 50) {
        context.regime = "UNKNOWN";
        return context;
    }

    ta::IndicatorSet indicators = ta::TechnicalIndicators::calculateAll(candles);
    ta::IchimokuCloud ichimoku = ta::AdvancedIndicators::calculateIchimoku(candles, 9, 26, 52);
    ta::SupertrendResult supertrend = ta::AdvancedIndicators::calculateSupertrend(candles, 10, 3.0);

    context.regime = ta::AdvancedIndicators::determineMarketRegime(indicators, ichimoku, supertrend);
    context.volatility_index = indicators.volatility;
    context.trend_strength = (indicators.adx / 100.0);
    context.momentum_strength = qAbs(indicators.rsi - 50) / 50.0;

    QVector<double> volumes;
    for (const auto& c : candles) volumes.append(c.volume);
    double avg_volume = 0;
    for (double v : volumes) avg_volume += v;
    avg_volume /= volumes.size();
    context.liquidity_score = qMin(1.0, volumes.last() / avg_volume);

    QMap<QString, double> sr = ta::AdvancedIndicators::calculateSupportResistance(candles, 20);
    for (auto it = sr.constBegin(); it != sr.constEnd(); ++it) {
        if (it.key().startsWith("R")) context.resistance_levels[it.key()] = it.value();
        else context.support_levels[it.key()] = it.value();
    }

    return context;
}

QJsonObject AdvancedFusionEngine::generateComprehensiveReport(const AdvancedSignal& signal) {
    QJsonObject report;

    report["symbol"] = signal.symbol;
    report["base_signal"] = ta::SignalGenerator::signalTypeToString(signal.base_signal);
    report["refined_signal"] = ta::SignalGenerator::signalTypeToString(signal.refined_signal);
    report["confidence"] = signal.overall_confidence;
    report["confidence_level"] = signal.confidence_level;
    report["expected_value"] = signal.expected_value;
    report["risk_assessment"] = signal.risk_assessment;

    QJsonObject scores;
    scores["technical"] = signal.technical_score;
    scores["pattern"] = signal.pattern_score;
    scores["structure"] = signal.structure_score;
    scores["momentum"] = signal.momentum_score;
    scores["divergence"] = signal.divergence_score;
    scores["volume"] = signal.volume_score;
    report["score_breakdown"] = scores;

    report["market_regime"] = signal.market_regime;
    report["primary_strategy"] = signal.primary_strategy;
    report["signal_time"] = signal.signal_time.toString(Qt::ISODate);

    QJsonObject levels;
    levels["entry"] = signal.entry_price;
    levels["tp1"] = signal.take_profit_1;
    levels["tp2"] = signal.take_profit_2;
    levels["tp3"] = signal.take_profit_3;
    levels["stop_loss"] = signal.stop_loss;
    report["price_levels"] = levels;

    report["confirmations"] = QJsonArray::fromStringList(signal.confirmations);
    report["warnings"] = QJsonArray::fromStringList(signal.warnings);

    return report;
}

QString AdvancedFusionEngine::generateTradingPlan(const AdvancedSignal& signal) {
    QString plan;

    QString signal_type = ta::SignalGenerator::signalTypeToString(signal.refined_signal);
    QString emoji = ta::SignalGenerator::signalToEmoji(signal.refined_signal);
    QString confidence_str = signal.overall_confidence >= 0.8 ? "🔴🔴🔴 VERY HIGH" :
                             signal.overall_confidence >= 0.7 ? "🟢🟢 HIGH" :
                             signal.overall_confidence >= 0.6 ? "🟢 MODERATE" : "⚪ LOW";

    plan += "═══════════════════════════════════════════════════════════════\n";
    plan += "         🏆 ADVANCED TRADING SIGNAL - " + signal.symbol + "\n";
    plan += "═══════════════════════════════════════════════════════════════\n\n";

    plan += emoji + " SIGNAL: " + signal_type + "\n";
    plan += "🎯 Confidence: " + confidence_str + "\n";
    plan += "📊 Strategy: " + signal.primary_strategy + "\n";
    plan += "🏷️ Market Regime: " + signal.market_regime + "\n\n";

    plan += "═══════════════════════════════════════════════════════════════\n";
    plan += "                    💰 PRICE LEVELS\n";
    plan += "═══════════════════════════════════════════════════════════════\n\n";
    plan += "📍 Entry: " + QString::number(signal.entry_price, 'f', 2) + "\n";
    plan += "🎯 TP1 (33%): " + QString::number(signal.take_profit_1, 'f', 2) +
            " (+" + QString::number((signal.take_profit_1 - signal.entry_price) / signal.entry_price * 100, 'f', 2) + "%)\n";
    plan += "🎯 TP2 (66%): " + QString::number(signal.take_profit_2, 'f', 2) +
            " (+" + QString::number((signal.take_profit_2 - signal.entry_price) / signal.entry_price * 100, 'f', 2) + "%)\n";
    plan += "🎯 TP3 (100%): " + QString::number(signal.take_profit_3, 'f', 2) +
            " (+" + QString::number((signal.take_profit_3 - signal.entry_price) / signal.entry_price * 100, 'f', 2) + "%)\n";
    plan += "🛡️ Stop Loss: " + QString::number(signal.stop_loss, 'f', 2) +
            " (" + QString::number((signal.stop_loss - signal.entry_price) / signal.entry_price * 100, 'f', 2) + "%)\n\n";

    double risk = (signal.entry_price - signal.stop_loss) / signal.entry_price * 100;
    double reward = (signal.take_profit_1 - signal.entry_price) / signal.entry_price * 100;
    plan += "⚖️ Risk/Reward: 1:" + QString::number(reward / risk, 'f', 2) + "\n";
    plan += "📈 Expected Value: " + QString::number(signal.expected_value * 100, 'f', 2) + "%\n\n";

    plan += "═══════════════════════════════════════════════════════════════\n";
    plan += "                    📊 SCORE BREAKDOWN\n";
    plan += "═══════════════════════════════════════════════════════════════\n\n";
    plan += "Technical: " + QString::number(signal.technical_score * 100, 'f', 1) + "%\n";
    plan += "Pattern: " + QString::number(signal.pattern_score * 100, 'f', 1) + "%\n";
    plan += "Structure: " + QString::number(signal.structure_score * 100, 'f', 1) + "%\n";
    plan += "Momentum: " + QString::number(signal.momentum_score * 100, 'f', 1) + "%\n";
    plan += "Divergence: " + QString::number(signal.divergence_score * 100, 'f', 1) + "%\n";
    plan += "Volume: " + QString::number(signal.volume_score * 100, 'f', 1) + "%\n\n";

    if (!signal.confirmations.isEmpty()) {
        plan += "═══════════════════════════════════════════════════════════════\n";
        plan += "                    ✅ CONFIRMATIONS\n";
        plan += "═══════════════════════════════════════════════════════════════\n\n";
        for (const QString& conf : signal.confirmations) {
            plan += "✓ " + conf + "\n";
        }
        plan += "\n";
    }

    if (!signal.warnings.isEmpty()) {
        plan += "═══════════════════════════════════════════════════════════════\n";
        plan += "                    ⚠️ WARNINGS\n";
        plan += "═══════════════════════════════════════════════════════════════\n\n";
        for (const QString& warn : signal.warnings) {
            plan += "⚠️ " + warn + "\n";
        }
        plan += "\n";
    }

    plan += "═══════════════════════════════════════════════════════════════\n";
    plan += "                    ⚠️ DISCLAIMER\n";
    plan += "═══════════════════════════════════════════════════════════════\n\n";
    plan += "This signal is generated using advanced technical analysis.\n";
    plan += "Past performance does not guarantee future results.\n";
    plan += "Always use proper risk management and paper trade first.\n";
    plan += "Only trade with money you can afford to lose.\n\n";
    plan += "Valid until: " + signal.signal_time.addSecs(signal.valid_until_minutes * 60).toString("yyyy-MM-dd HH:mm") + "\n";
    plan += "═══════════════════════════════════════════════════════════════\n";

    return plan;
}

void AdvancedFusionEngine::enableTelegramAlerts(bool enabled) {
    m_telegram_config.enable_signals = enabled;
}

void AdvancedFusionEngine::sendSignalToTelegram(const AdvancedSignal& signal) {
    if (m_telegram_notifier && m_telegram_notifier->isConfigured()) {
        ta::TradingSignal base_signal;
        base_signal.type = signal.refined_signal;
        base_signal.symbol = signal.symbol;
        base_signal.price = signal.entry_price;
        base_signal.confidence = signal.overall_confidence;
        base_signal.target_price = signal.take_profit_1;
        base_signal.stop_loss = signal.stop_loss;
        base_signal.strategy = signal.primary_strategy;
        base_signal.trend = signal.market_regime;
        base_signal.momentum = signal.market_regime;

        m_telegram_notifier->sendSignalAlert(base_signal);
    }
}

ta::BacktestResult AdvancedFusionEngine::runAdvancedBacktest(
    const QString& symbol,
    const QVector<ta::OHLCV>& historical_data
) {
    if (!m_signal_generator || !m_backtest_engine) {
        ta::BacktestResult empty;
        return empty;
    }

    return m_backtest_engine->runBacktest(symbol, historical_data, m_signal_generator);
}

AdvancedSignal AdvancedFusionEngine::createAdvancedSignal(
    const QString& symbol,
    const QVector<ta::OHLCV>& candles,
    const ta::IndicatorSet& indicators,
    const ta::IchimokuCloud& ichimoku,
    const ta::SupertrendResult& supertrend,
    const ta::DivergenceResult& divergence,
    const ta::MarketStructure& structure,
    const QVector<ta::PatternResult>& patterns
) {
    AdvancedSignal signal;
    signal.symbol = symbol;
    signal.current_candle = candles.last();
    signal.entry_price = candles.last().close;

    ta::TradingSignal base = m_signal_generator->generateCompositeSignal(symbol, candles, candles.last().close);
    signal.base_signal = base.type;

    signal.technical_score = (indicators.rsi - 50) / 50.0;
    signal.technical_score = qBound(-1.0, signal.technical_score, 1.0);

    if (!patterns.isEmpty()) {
        double max_conf = 0;
        for (const auto& p : patterns) {
            if (p.confidence > max_conf) max_conf = p.confidence;
        }
        signal.pattern_score = (patterns.last().direction.contains("BULLISH") ? 1 : -1) * max_conf;
    } else {
        signal.pattern_score = 0;
    }

    signal.structure_score = structure.confirmation_level * (structure.structure_type.contains("UPTREND") ? 1 : -1);

    signal.momentum_score = (indicators.rsi - 50) / 50.0 + indicators.macd_histogram / 100.0;
    signal.momentum_score = qBound(-1.0, signal.momentum_score, 1.0);

    signal.divergence_score = divergence.bullish_divergence ? divergence.strength :
                              divergence.bearish_divergence ? -divergence.strength : 0;

    signal.volume_score = indicators.volume_change > 50 ? 0.5 :
                         indicators.volume_change > 20 ? 0.3 : 0.0;

    signal.market_regime = ta::AdvancedIndicators::determineMarketRegime(indicators, ichimoku, supertrend);

    signal.primary_strategy = "MULTI_FACTOR_FUSION";

    signal.confirmations.clear();
    signal.warnings.clear();

    if (ichimoku.cloud_strength > 0.7) {
        signal.confirmations.append("Ichimoku Cloud: " + ichimoku.trend_direction);
    }

    if (supertrend.is_uptrend) {
        signal.confirmations.append("Supertrend: Uptrend");
    }

    if (divergence.bullish_divergence) {
        signal.confirmations.append("Bullish Divergence Detected");
    }

    if (structure.is_bos) {
        signal.confirmations.append("Break of Structure Confirmed");
    }

    if (indicators.adx < 20) {
        signal.warnings.append("Low trend strength (ADX < 20)");
    }

    if (indicators.volatility > 5.0) {
        signal.warnings.append("High volatility - use smaller position size");
    }

    if (indicators.rsi > 75 || indicators.rsi < 25) {
        signal.warnings.append("RSI in extreme zone");
    }

    return signal;
}

double AdvancedFusionEngine::calculateOverallConfidence(
    const ta::IndicatorSet& indicators,
    const ta::IchimokuCloud& ichimoku,
    const ta::SupertrendResult& supertrend,
    const ta::DivergenceResult& divergence,
    const ta::MarketStructure& structure,
    const QVector<ta::PatternResult>& patterns
) {
    double confidence = 0.5;

    confidence += (indicators.rsi - 50) / 100.0 * 0.15;
    confidence += indicators.macd_histogram / 200.0 * 0.15;

    if (ichimoku.cloud_strength > 0.5) {
        if (ichimoku.trend_direction.contains("BULLISH")) confidence += 0.15;
        else confidence -= 0.15;
    }

    if (supertrend.is_uptrend) confidence += 0.1;
    else confidence -= 0.1;

    if (divergence.bullish_divergence) confidence += 0.15;
    else if (divergence.bearish_divergence) confidence -= 0.15;

    if (structure.is_bos && structure.confirmation_level > 0.7) {
        confidence += 0.1;
    }

    if (!patterns.isEmpty()) {
        double pattern_conf = 0;
        for (const auto& p : patterns) {
            if (p.direction.contains("BULLISH")) pattern_conf += p.confidence;
            else pattern_conf -= p.confidence;
        }
        confidence += pattern_conf * 0.1;
    }

    if (indicators.adx > 30) confidence *= 1.1;
    else if (indicators.adx < 15) confidence *= 0.9;

    return qBound(0.0, confidence, 1.0);
}

ta::SignalType AdvancedFusionEngine::refineSignalWithMultiFactor(
    const ta::SignalType base_type,
    const ta::IndicatorSet& indicators,
    const ta::IchimokuCloud& ichimoku,
    const ta::SupertrendResult& supertrend,
    const ta::DivergenceResult& divergence,
    const ta::MarketStructure& structure,
    double confidence
) {
    int bullish_factors = 0;
    int bearish_factors = 0;

    if (base_type == ta::SignalType::BUY || base_type == ta::SignalType::STRONG_BUY) bullish_factors += 2;
    if (base_type == ta::SignalType::SELL || base_type == ta::SignalType::STRONG_SELL) bearish_factors += 2;

    if (ichimoku.trend_direction.contains("BULLISH")) bullish_factors += 2;
    else if (ichimoku.trend_direction.contains("BEARISH")) bearish_factors += 2;

    if (supertrend.is_uptrend) bullish_factors += 1;
    else bearish_factors += 1;

    if (divergence.bullish_divergence) bullish_factors += 3;
    if (divergence.bearish_divergence) bearish_factors += 3;

    if (structure.is_bos && structure.structure_type.contains("UPTREND")) bullish_factors += 2;
    if (structure.is_bos && structure.structure_type.contains("DOWNTREND")) bearish_factors += 2;

    if (indicators.adx > 30) {
        if (bullish_factors > bearish_factors) bullish_factors += 1;
        else bearish_factors += 1;
    }

    if (bullish_factors > bearish_factors + 1) {
        return confidence > 0.75 ? ta::SignalType::STRONG_BUY : ta::SignalType::BUY;
    }
    else if (bearish_factors > bullish_factors + 1) {
        return confidence > 0.75 ? ta::SignalType::STRONG_SELL : ta::SignalType::SELL;
    }

    return base_type;
}

void AdvancedFusionEngine::calculateTakeProfitLevels(
    const ta::OHLCV& candle,
    const ta::IndicatorSet& indicators,
    double& tp1, double& tp2, double& tp3,
    double& stop_loss
) {
    double atr = indicators.atr;
    double price = candle.close;

    double rr_1 = 1.5;
    double rr_2 = 3.0;
    double rr_3 = 5.0;
    double sl_rr = 1.0;

    bool uptrend = indicators.ema_9 > indicators.ema_21;

    if (uptrend) {
        tp1 = price + (atr * rr_1);
        tp2 = price + (atr * rr_2);
        tp3 = price + (atr * rr_3);
        stop_loss = price - (atr * sl_rr);

        if (price < indicators.bollinger_lower) {
            stop_loss = indicators.bollinger_lower - (atr * 0.5);
        }
    }
    else {
        tp1 = price - (atr * rr_1);
        tp2 = price - (atr * rr_2);
        tp3 = price - (atr * rr_3);
        stop_loss = price + (atr * sl_rr);

        if (price > indicators.bollinger_upper) {
            stop_loss = indicators.bollinger_upper + (atr * 0.5);
        }
    }
}

double AdvancedFusionEngine::calculateExpectedValue(
    const AdvancedSignal& signal,
    const ta::IndicatorSet& indicators
) {
    double win_rate = signal.overall_confidence;

    double avg_win = (signal.take_profit_1 - signal.entry_price) / signal.entry_price;
    double avg_loss = (signal.entry_price - signal.stop_loss) / signal.entry_price;

    double expected_value = (win_rate * avg_win) - ((1 - win_rate) * avg_loss);

    if (indicators.adx > 35) expected_value *= 1.2;
    if (indicators.volatility > 4.0) expected_value *= 0.8;

    return expected_value;
}

int AdvancedFusionEngine::assessRiskLevel(const AdvancedSignal& signal, const MarketContext& context) {
    int risk_score = 0;

    if (signal.overall_confidence >= 0.8) risk_score -= 2;
    else if (signal.overall_confidence >= 0.6) risk_score -= 1;

    if (context.volatility_index > 5.0) risk_score += 2;
    else if (context.volatility_index > 3.0) risk_score += 1;

    if (context.trend_strength > 0.7) risk_score -= 1;

    if (signal.warnings.size() > 2) risk_score += 2;
    else if (signal.warnings.size() > 0) risk_score += 1;

    if (risk_score <= -1) return 1;
    if (risk_score >= 2) return 3;
    return 2;
}

QString AdvancedFusionEngine::formatAdvancedSignalMessage(const AdvancedSignal& signal) {
    return generateTradingPlan(signal);
}

}