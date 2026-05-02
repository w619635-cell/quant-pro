#include "SignalGenerator.h"
#include <algorithm>

namespace fincept::services::ta {

SignalGenerator::SignalGenerator(QObject* parent)
    : QObject(parent) {}

SignalGenerator::SignalGenerator(const SignalConfig& config, QObject* parent)
    : QObject(parent), m_config(config) {}

void SignalGenerator::setConfig(const SignalConfig& config) {
    m_config = config;
}

double SignalGenerator::calculateRSIScore(double rsi) {
    if (rsi < m_config.rsi_extreme_oversold) return 1.0;
    if (rsi < m_config.rsi_oversold) return 0.8;
    if (rsi < 40) return 0.4;
    if (rsi > m_config.rsi_extreme_overbought) return -1.0;
    if (rsi > m_config.rsi_overbought) return -0.8;
    if (rsi > 60) return -0.4;
    return 0.0;
}

double SignalGenerator::calculateMACDScore(double macd, double signal, double histogram) {
    double score = 0.0;

    if (histogram > 0) score += 0.4;
    else score -= 0.4;

    if (macd > signal) score += 0.3;
    else score -= 0.3;

    double hist_normalized = qAbs(histogram) / 100.0;
    if (hist_normalized > 0.5) {
        if (histogram > 0) score += 0.3;
        else score -= 0.3;
    }

    return qBound(-1.0, score, 1.0);
}

double SignalGenerator::calculateStochasticScore(double k, double d) {
    double score = 0.0;

    if (k < m_config.stoch_oversold) score += 0.5;
    else if (k > m_config.stoch_overbought) score -= 0.5;

    if (d < m_config.stoch_oversold) score += 0.3;
    else if (d > m_config.stoch_overbought) score -= 0.3;

    if (k < d && k < m_config.stoch_oversold) score += 0.2;
    else if (k > d && k > m_config.stoch_overbought) score -= 0.2;

    return qBound(-1.0, score, 1.0);
}

double SignalGenerator::calculateVolumeScore(double volume_change) {
    if (volume_change > m_config.volume_threshold * 100) return 0.5;
    if (volume_change > 50) return 0.3;
    if (volume_change > 20) return 0.1;
    if (volume_change < -50) return -0.3;
    if (volume_change < -20) return -0.1;
    return 0.0;
}

double SignalGenerator::calculateTrendScore(const IndicatorSet& indicators) {
    double score = 0.0;

    if (indicators.ema_9 > indicators.ema_21) score += 0.3;
    else score -= 0.3;

    if (indicators.ema_21 > indicators.ema_50) score += 0.2;
    else score -= 0.2;

    if (indicators.sma_20 > indicators.sma_50) score += 0.2;
    else score -= 0.2;

    if (indicators.price_change > 2.0) score += 0.2;
    else if (indicators.price_change < -2.0) score -= 0.2;

    if (indicators.adx > 25) {
        if (indicators.ema_9 > indicators.ema_21) score += 0.1;
    }

    return qBound(-1.0, score, 1.0);
}

double SignalGenerator::calculatePatternScore(const PatternResult& pattern) {
    if (pattern.type == PatternType::NONE) return 0.0;

    double base_score = 0.0;

    if (pattern.direction.contains("BULLISH")) base_score = 0.7;
    else if (pattern.direction.contains("BEARISH")) base_score = -0.7;
    else return 0.2;

    if (pattern.direction.contains("STRONG")) base_score *= 1.2;

    base_score *= pattern.confidence;

    return base_score;
}

bool SignalGenerator::shouldUseStrategy(SignalStrategy strategy) {
    switch (strategy) {
        case SignalStrategy::MOMENTUM: return m_config.enable_momentum;
        case SignalStrategy::MEAN_REVERSION: return m_config.enable_mean_reversion;
        case SignalStrategy::TREND_FOLLOWING: return m_config.enable_trend_following;
        case SignalStrategy::BREAKOUT: return m_config.enable_breakout;
        case SignalStrategy::VOLATILITY: return m_config.enable_volatility;
        case SignalStrategy::COMPOSITE: return true;
        default: return false;
    }
}

double SignalGenerator::calculateRiskReward(const IndicatorSet& indicators, SignalType signal_type) {
    double atr_factor = indicators.atr;

    if (signal_type == SignalType::STRONG_BUY || signal_type == SignalType::BUY) {
        double target_distance = atr_factor * 2.0;
        double stop_distance = atr_factor * 1.0;
        if (stop_distance > 0) return target_distance / stop_distance;
    }
    else if (signal_type == SignalType::STRONG_SELL || signal_type == SignalType::SELL) {
        double target_distance = atr_factor * 2.0;
        double stop_distance = atr_factor * 1.0;
        if (stop_distance > 0) return target_distance / stop_distance;
    }

    return 2.0;
}

int SignalGenerator::estimateHoldingPeriod(const IndicatorSet& indicators, SignalType signal_type) {
    int base_hours = 24;

    if (indicators.adx > 40) base_hours = 48;
    else if (indicators.adx > 25) base_hours = 36;

    if (indicators.rsi < 30 || indicators.rsi > 70) base_hours += 12;

    if (indicators.volatility > 3.0) base_hours = base_hours / 2;
    else if (indicators.volatility < 1.0) base_hours = base_hours * 2;

    if (signal_type == SignalType::STRONG_BUY || signal_type == SignalType::STRONG_SELL) {
        base_hours = base_hours * 2;
    }

    return base_hours;
}

TradingSignal SignalGenerator::createSignal(SignalType type, const QString& symbol, double price,
                                              double confidence, const QStringList& reasons) {
    TradingSignal signal;
    signal.type = type;
    signal.symbol = symbol;
    signal.price = price;
    signal.confidence = confidence;
    signal.timestamp = QDateTime::currentDateTime();
    signal.reasons = reasons;

    return signal;
}

TradingSignal SignalGenerator::generateMomentumSignal(const IndicatorSet& indicators, double price) {
    TradingSignal signal;
    signal.type = SignalType::NEUTRAL;
    signal.symbol = "";
    signal.price = price;

    QStringList reasons;

    double rsi_score = calculateRSIScore(indicators.rsi);
    double stoch_score = calculateStochasticScore(indicators.stoch_k, indicators.stoch_d);
    double macd_score = calculateMACDScore(indicators.macd, indicators.macd_signal, indicators.macd_histogram);

    double total_score = (rsi_score * 0.4 + stoch_score * 0.3 + macd_score * 0.3);

    if (total_score > 0.7) {
        signal.type = SignalType::STRONG_BUY;
        signal.confidence = qMin(1.0, total_score);
        signal.strategy = "MOMENTUM";
        reasons << "RSI: " + QString::number(indicators.rsi, 'f', 1);
        reasons << "Stoch: " + QString::number(indicators.stoch_k, 'f', 1);
        reasons << "MACD Histogram: " + QString::number(indicators.macd_histogram, 'f', 4);
    }
    else if (total_score > 0.3) {
        signal.type = SignalType::BUY;
        signal.confidence = total_score;
        signal.strategy = "MOMENTUM";
        reasons << "Momentum pozitiv";
    }
    else if (total_score < -0.7) {
        signal.type = SignalType::STRONG_SELL;
        signal.confidence = qMin(1.0, qAbs(total_score));
        signal.strategy = "MOMENTUM";
        reasons << "RSI: " + QString::number(indicators.rsi, 'f', 1);
        reasons << "Stoch: " + QString::number(indicators.stoch_k, 'f', 1);
    }
    else if (total_score < -0.3) {
        signal.type = SignalType::SELL;
        signal.confidence = qAbs(total_score);
        signal.strategy = "MOMENTUM";
        reasons << "Momentum negativ";
    }

    signal.reasons = reasons;
    signal.trend = TechnicalIndicators::determineTrend(indicators);
    signal.momentum = TechnicalIndicators::determineMomentum(indicators);
    signal.strength = TechnicalIndicators::calculateStrength(indicators);

    signal.indicator_values["RSI"] = indicators.rsi;
    signal.indicator_values["MACD"] = indicators.macd;
    signal.indicator_values["StochK"] = indicators.stoch_k;
    signal.indicator_values["StochD"] = indicators.stoch_d;
    signal.indicator_values["ADX"] = indicators.adx;

    signal.risk_reward_ratio = calculateRiskReward(indicators, signal.type);
    signal.holding_period_hours = estimateHoldingPeriod(indicators, signal.type);

    if (signal.type == SignalType::BUY || signal.type == SignalType::STRONG_BUY) {
        signal.target_price = price * (1 + indicators.atr / price * 2);
        signal.stop_loss = price * (1 - indicators.atr / price);
    }
    else if (signal.type == SignalType::SELL || signal.type == SignalType::STRONG_SELL) {
        signal.target_price = price * (1 - indicators.atr / price * 2);
        signal.stop_loss = price * (1 + indicators.atr / price);
    }

    return signal;
}

TradingSignal SignalGenerator::generateMeanReversionSignal(const IndicatorSet& indicators, double price) {
    TradingSignal signal;
    signal.type = SignalType::NEUTRAL;
    signal.price = price;

    QStringList reasons;

    bool oversold = indicators.rsi < m_config.rsi_oversold || indicators.stoch_k < m_config.stoch_oversold;
    bool overbought = indicators.rsi > m_config.rsi_overbought || indicators.stoch_k > m_config.stoch_overbought;

    bool at_lower_band = price < indicators.bollinger_lower;
    bool at_upper_band = price > indicators.bollinger_upper;

    if (oversold && at_lower_band && indicators.cci < -100) {
        signal.type = SignalType::BUY;
        signal.confidence = 0.75;
        signal.strategy = "MEAN_REVERSION";
        reasons << "RSI oversold: " + QString::number(indicators.rsi, 'f', 1);
        reasons << "Sub Bollinger Lower";
        reasons << "CCI: " + QString::number(indicators.cci, 'f', 1);
    }
    else if (overbought && at_upper_band && indicators.cci > 100) {
        signal.type = SignalType::SELL;
        signal.confidence = 0.75;
        signal.strategy = "MEAN_REVERSION";
        reasons << "RSI overbought: " + QString::number(indicators.rsi, 'f', 1);
        reasons << "Peste Bollinger Upper";
        reasons << "CCI: " + QString::number(indicators.cci, 'f', 1);
    }
    else if (indicators.rsi < m_config.rsi_extreme_oversold) {
        signal.type = SignalType::STRONG_BUY;
        signal.confidence = 0.85;
        signal.strategy = "MEAN_REVERSION";
        reasons << "RSI extrem oversold";
    }
    else if (indicators.rsi > m_config.rsi_extreme_overbought) {
        signal.type = SignalType::STRONG_SELL;
        signal.confidence = 0.85;
        signal.strategy = "MEAN_REVERSION";
        reasons << "RSI extrem overbought";
    }

    signal.reasons = reasons;
    signal.trend = TechnicalIndicators::determineTrend(indicators);

    signal.risk_reward_ratio = calculateRiskReward(indicators, signal.type);
    signal.holding_period_hours = 24;

    return signal;
}

TradingSignal SignalGenerator::generateTrendFollowingSignal(const IndicatorSet& indicators, double price) {
    TradingSignal signal;
    signal.type = SignalType::NEUTRAL;
    signal.price = price;

    QStringList reasons;

    double trend_score = calculateTrendScore(indicators);

    bool strong_uptrend = indicators.ema_9 > indicators.ema_21 && indicators.ema_21 > indicators.ema_50 &&
                         indicators.adx > 25 && indicators.macd_histogram > 0;
    bool strong_downtrend = indicators.ema_9 < indicators.ema_21 && indicators.ema_21 < indicators.ema_50 &&
                           indicators.adx > 25 && indicators.macd_histogram < 0;

    if (strong_uptrend && trend_score > 0.6) {
        signal.type = SignalType::STRONG_BUY;
        signal.confidence = 0.8;
        signal.strategy = "TREND_FOLLOWING";
        reasons << "Uptrend puternic";
        reasons << "EMA 9>21>50";
        reasons << "ADX: " + QString::number(indicators.adx, 'f', 1);
    }
    else if (strong_downtrend && trend_score < -0.6) {
        signal.type = SignalType::STRONG_SELL;
        signal.confidence = 0.8;
        signal.strategy = "TREND_FOLLOWING";
        reasons << "Downtrend puternic";
        reasons << "EMA 9<21<50";
        reasons << "ADX: " + QString::number(indicators.adx, 'f', 1);
    }
    else if (trend_score > 0.3) {
        signal.type = SignalType::BUY;
        signal.confidence = trend_score;
        signal.strategy = "TREND_FOLLOWING";
        reasons << "Trend pozitiv";
    }
    else if (trend_score < -0.3) {
        signal.type = SignalType::SELL;
        signal.confidence = qAbs(trend_score);
        signal.strategy = "TREND_FOLLOWING";
        reasons << "Trend negativ";
    }

    signal.reasons = reasons;
    signal.trend = TechnicalIndicators::determineTrend(indicators);

    signal.risk_reward_ratio = calculateRiskReward(indicators, signal.type);
    signal.holding_period_hours = 48;

    return signal;
}

TradingSignal SignalGenerator::generateBreakoutSignal(const IndicatorSet& indicators, double price,
                                                       const QVector<OHLCV>& candles) {
    TradingSignal signal;
    signal.type = SignalType::NEUTRAL;
    signal.price = price;

    if (candles.size() < 20) return signal;

    QStringList reasons;

    double highest_20 = 0, lowest_20 = 0;
    for (int i = candles.size() - 20; i < (int)candles.size(); ++i) {
        if (candles[i].high > highest_20) highest_20 = candles[i].high;
        if (lowest_20 == 0 || candles[i].low < lowest_20) lowest_20 = candles[i].low;
    }

    bool breakout_up = price > highest_20 && indicators.volume_change > 50 && indicators.adx > 20;
    bool breakout_down = price < lowest_20 && indicators.volume_change > 50 && indicators.adx > 20;

    if (breakout_up) {
        signal.type = SignalType::STRONG_BUY;
        signal.confidence = 0.85;
        signal.strategy = "BREAKOUT";
        reasons << "Breakout sus din range 20 zile";
        reasons << "Volum: +" + QString::number(indicators.volume_change, 'f', 1) + "%";
        reasons << "ADX: " + QString::number(indicators.adx, 'f', 1);
    }
    else if (breakout_down) {
        signal.type = SignalType::STRONG_SELL;
        signal.confidence = 0.85;
        signal.strategy = "BREAKOUT";
        reasons << "Breakout jos din range 20 zile";
        reasons << "Volum: +" + QString::number(indicators.volume_change, 'f', 1) + "%";
        reasons << "ADX: " + QString::number(indicators.adx, 'f', 1);
    }

    signal.reasons = reasons;

    signal.risk_reward_ratio = calculateRiskReward(indicators, signal.type);
    signal.holding_period_hours = 72;

    return signal;
}

TradingSignal SignalGenerator::generateVolatilitySignal(const IndicatorSet& indicators, double price) {
    TradingSignal signal;
    signal.type = SignalType::NEUTRAL;
    signal.price = price;

    QStringList reasons;

    if (indicators.volatility > 5.0) {
        signal.type = SignalType::NEUTRAL;
        signal.strategy = "VOLATILITY";
        signal.confidence = 0.3;
        reasons << "Volatilitate ridicată: " + QString::number(indicators.volatility, 'f', 1) + "%";
        reasons << "Așteaptă stabilizare";
    }
    else if (indicators.volatility < 1.0 && indicators.atr > 0) {
        signal.type = SignalType::NEUTRAL;
        signal.strategy = "VOLATILITY";
        signal.confidence = 0.5;
        reasons << "Volatilitate scăzută - posibilă mișcare iminentă";
    }

    signal.reasons = reasons;
    return signal;
}

TradingSignal SignalGenerator::generateCompositeSignal(const QString& symbol,
                                                         const QVector<OHLCV>& candles,
                                                         double current_price) {
    if (candles.size() < 50) {
        TradingSignal signal;
        signal.type = SignalType::NEUTRAL;
        signal.symbol = symbol;
        signal.price = current_price;
        signal.confidence = 0.0;
        signal.reasons << "Date insuficiente pentru analiză";
        return signal;
    }

    IndicatorSet indicators = TechnicalIndicators::calculateAll(candles);

    QVector<TradingSignal> signals;

    if (shouldUseStrategy(SignalStrategy::MOMENTUM)) {
        signals.append(generateMomentumSignal(indicators, current_price));
    }
    if (shouldUseStrategy(SignalStrategy::MEAN_REVERSION)) {
        TradingSignal mr = generateMeanReversionSignal(indicators, current_price);
        if (mr.type != SignalType::NEUTRAL) signals.append(mr);
    }
    if (shouldUseStrategy(SignalStrategy::TREND_FOLLOWING)) {
        signals.append(generateTrendFollowingSignal(indicators, current_price));
    }
    if (shouldUseStrategy(SignalStrategy::BREAKOUT)) {
        TradingSignal bo = generateBreakoutSignal(indicators, current_price, candles);
        if (bo.type != SignalType::NEUTRAL) signals.append(bo);
    }

    PatternResult pattern = PatternRecognition::detectPattern(candles);
    if (m_config.enable_patterns && pattern.type != PatternType::NONE) {
        TradingSignal pattern_signal;
        pattern_signal.type = SignalType::NEUTRAL;
        pattern_signal.symbol = symbol;
        pattern_signal.price = current_price;

        double pattern_score = calculatePatternScore(pattern);

        if (pattern_score > 0.5) {
            pattern_signal.type = SignalType::BUY;
            pattern_signal.confidence = qAbs(pattern_score);
            pattern_signal.strategy = "PATTERN";
            pattern_signal.reasons << pattern.name;
            pattern_signal.reasons << pattern.description;
        }
        else if (pattern_score < -0.5) {
            pattern_signal.type = SignalType::SELL;
            pattern_signal.confidence = qAbs(pattern_score);
            pattern_signal.strategy = "PATTERN";
            pattern_signal.reasons << pattern.name;
            pattern_signal.reasons << pattern.description;
        }

        if (pattern_signal.type != SignalType::NEUTRAL) {
            signals.append(pattern_signal);
        }
    }

    int buy_count = 0, sell_count = 0;
    double total_confidence = 0.0;
    QStringList all_reasons;
    QMap<QString, double> all_indicators;

    for (const auto& s : signals) {
        if (s.type == SignalType::STRONG_BUY || s.type == SignalType::BUY) buy_count++;
        if (s.type == SignalType::STRONG_SELL || s.type == SignalType::SELL) sell_count++;
        total_confidence += s.confidence;
        all_reasons.append(s.reasons);
        for (auto it = s.indicator_values.constBegin(); it != s.indicator_values.constEnd(); ++it) {
            all_indicators[it.key()] = it.value();
        }
    }

    TradingSignal final_signal;
    final_signal.symbol = symbol;
    final_signal.price = current_price;
    final_signal.timestamp = QDateTime::currentDateTime();
    final_signal.indicator_values = all_indicators;

    if (buy_count > sell_count + 1) {
        if (buy_count >= 3) {
            final_signal.type = SignalType::STRONG_BUY;
        }
        else {
            final_signal.type = SignalType::BUY;
        }
        final_signal.confidence = qMin(1.0, (double)buy_count / signals.size());
    }
    else if (sell_count > buy_count + 1) {
        if (sell_count >= 3) {
            final_signal.type = SignalType::STRONG_SELL;
        }
        else {
            final_signal.type = SignalType::SELL;
        }
        final_signal.confidence = qMin(1.0, (double)sell_count / signals.size());
    }
    else {
        final_signal.type = SignalType::NEUTRAL;
        final_signal.confidence = 0.3;
    }

    final_signal.strategy = "COMPOSITE";
    final_signal.trend = TechnicalIndicators::determineTrend(indicators);
    final_signal.momentum = TechnicalIndicators::determineMomentum(indicators);
    final_signal.strength = TechnicalIndicators::calculateStrength(indicators);

    final_signal.reasons = all_reasons;

    final_signal.risk_reward_ratio = calculateRiskReward(indicators, final_signal.type);
    final_signal.holding_period_hours = estimateHoldingPeriod(indicators, final_signal.type);

    if (final_signal.type == SignalType::STRONG_BUY || final_signal.type == SignalType::BUY) {
        final_signal.target_price = current_price * (1 + indicators.atr / current_price * 2);
        final_signal.stop_loss = current_price * (1 - indicators.atr / current_price);
    }
    else if (final_signal.type == SignalType::STRONG_SELL || final_signal.type == SignalType::SELL) {
        final_signal.target_price = current_price * (1 - indicators.atr / current_price * 2);
        final_signal.stop_loss = current_price * (1 + indicators.atr / current_price);
    }

    return final_signal;
}

TradingSignal SignalGenerator::generateSignal(const QString& symbol,
                                              const QVector<OHLCV>& candles,
                                              double current_price) {
    return generateCompositeSignal(symbol, candles, current_price);
}

QVector<TradingSignal> SignalGenerator::scanMultipleSymbols(const QMap<QString, QVector<OHLCV>>& symbol_data) {
    QVector<TradingSignal> results;

    for (auto it = symbol_data.constBegin(); it != symbol_data.constEnd(); ++it) {
        const QString& symbol = it.key();
        const QVector<OHLCV>& candles = it.value();

        if (candles.isEmpty()) continue;

        double current_price = candles.last().close;
        TradingSignal signal = generateCompositeSignal(symbol, candles, current_price);

        if (signal.type != SignalType::NEUTRAL && signal.confidence >= m_config.min_confidence) {
            results.append(signal);
        }
    }

    std::sort(results.begin(), results.end(), [](const TradingSignal& a, const TradingSignal& b) {
        return a.confidence > b.confidence;
    });

    return results;
}

QString SignalGenerator::signalTypeToString(SignalType type) {
    switch (type) {
        case SignalType::STRONG_BUY: return "STRONG_BUY";
        case SignalType::BUY: return "BUY";
        case SignalType::STRONG_SELL: return "STRONG_SELL";
        case SignalType::SELL: return "SELL";
        default: return "NEUTRAL";
    }
}

SignalType SignalGenerator::stringToSignalType(const QString& str) {
    if (str == "STRONG_BUY") return SignalType::STRONG_BUY;
    if (str == "BUY") return SignalType::BUY;
    if (str == "STRONG_SELL") return SignalType::STRONG_SELL;
    if (str == "SELL") return SignalType::SELL;
    return SignalType::NEUTRAL;
}

QString SignalGenerator::signalToEmoji(SignalType type) {
    switch (type) {
        case SignalType::STRONG_BUY: return "🟢🟢";
        case SignalType::BUY: return "🟢";
        case SignalType::STRONG_SELL: return "🔴🔴";
        case SignalType::SELL: return "🔴";
        default: return "⚪";
    }
}

QJsonObject SignalGenerator::signalToJson(const TradingSignal& signal) {
    QJsonObject obj;
    obj["type"] = signalTypeToString(signal.type);
    obj["symbol"] = signal.symbol;
    obj["price"] = signal.price;
    obj["confidence"] = signal.confidence;
    obj["strength"] = signal.strength;
    obj["strategy"] = signal.strategy;
    obj["trend"] = signal.trend;
    obj["momentum"] = signal.momentum;
    obj["reasons"] = QJsonArray::fromStringList(signal.reasons);
    obj["target_price"] = signal.target_price;
    obj["stop_loss"] = signal.stop_loss;
    obj["risk_reward_ratio"] = signal.risk_reward_ratio;
    obj["holding_period_hours"] = signal.holding_period_hours;
    obj["timestamp"] = signal.timestamp.toString(Qt::ISODate);

    QJsonObject indicators;
    for (auto it = signal.indicator_values.constBegin(); it != signal.indicator_values.constEnd(); ++it) {
        indicators[it.key()] = it.value();
    }
    obj["indicators"] = indicators;

    return obj;
}

QString SignalGenerator::formatSignalMessage(const TradingSignal& signal) {
    QString emoji = signalToEmoji(signal.type);
    QString type_str = signalTypeToString(signal.type);

    QString message = QString("\n%1 %2 %3\n").arg(emoji, type_str, signal.symbol);
    message += QString("💰 Preț: %1\n").arg(signal.price, 0, 'f', 2);
    message += QString("📊 Încredere: %1%\n").arg(signal.confidence * 100, 0, 'f', 1);
    message += QString("📈 Trend: %1 | Momentum: %2\n").arg(signal.trend, signal.momentum);
    message += QString("🎯 Target: %1 | Stop Loss: %2\n").arg(signal.target_price, 0, 'f', 2).arg(signal.stop_loss, 0, 'f', 2);
    message += QString("⚖️ Risk/Reward: %1 | Durată: %2h\n").arg(signal.risk_reward_ratio, 0, 'f', 2).arg(signal.holding_period_hours);

    if (!signal.reasons.isEmpty()) {
        message += "\n📋 Motivare:\n";
        for (const QString& reason : signal.reasons) {
            message += "  • " + reason + "\n";
        }
    }

    return message;
}

}