#include "TechnicalIndicators.h"
#include <algorithm>
#include <numeric>

namespace fincept::services::ta {

TechnicalIndicators::TechnicalIndicators(QObject* parent)
    : QObject(parent) {}

double TechnicalIndicators::calculateRSI(const QVector<double>& prices, int period) {
    if (prices.size() < period + 1) return 50.0;

    QVector<double> changes;
    for (int i = 1; i < prices.size(); ++i) {
        changes.append(prices[i] - prices[i - 1]);
    }

    double gain = 0.0, loss = 0.0;
    for (int i = changes.size() - period; i < changes.size(); ++i) {
        if (changes[i] > 0) gain += changes[i];
        else loss -= changes[i];
    }

    gain /= period;
    loss /= period;

    if (loss == 0) return 100.0;
    double rs = gain / loss;
    return 100.0 - (100.0 / (1.0 + rs));
}

QVector<double> TechnicalIndicators::calculateRSISeries(const QVector<double>& prices, int period) {
    QVector<double> rsi_values;

    if (prices.size() < period + 1) return rsi_values;

    QVector<double> changes;
    for (int i = 1; i < prices.size(); ++i) {
        changes.append(prices[i] - prices[i - 1]);
    }

    double avgGain = 0.0, avgLoss = 0.0;
    for (int i = 0; i < period; ++i) {
        if (changes[i] > 0) avgGain += changes[i];
        else avgLoss -= changes[i];
    }
    avgGain /= period;
    avgLoss /= period;

    for (int i = period; i < changes.size(); ++i) {
        if (i == period) {
            rsi_values.append(avgLoss == 0 ? 100.0 : 100.0 - (100.0 / (1.0 + avgGain / avgLoss)));
        } else {
            double gain = changes[i] > 0 ? changes[i] : 0.0;
            double loss = changes[i] < 0 ? -changes[i] : 0.0;

            avgGain = (avgGain * (period - 1) + gain) / period;
            avgLoss = (avgLoss * (period - 1) + loss) / period;

            double rs = avgLoss == 0 ? 100.0 : avgGain / avgLoss;
            rsi_values.append(100.0 - (100.0 / (1.0 + rs)));
        }
    }

    return rsi_values;
}

void TechnicalIndicators::calculateMACD(const QVector<double>& prices,
                                         double& macd, double& signal, double& histogram,
                                         int fast, int slow, int signal_period) {
    if (prices.size() < slow + signal_period) {
        macd = signal = histogram = 0.0;
        return;
    }

    QVector<double> fast_ema, slow_ema;

    double multiplier_fast = 2.0 / (fast + 1);
    double multiplier_slow = 2.0 / (slow + 1);

    fast_ema.append(prices[0]);
    slow_ema.append(prices[0]);

    for (int i = 1; i < prices.size(); ++i) {
        fast_ema.append(prices[i] * multiplier_fast + fast_ema[i-1] * (1 - multiplier_fast));
        slow_ema.append(prices[i] * multiplier_slow + slow_ema[i-1] * (1 - multiplier_slow));
    }

    QVector<double> macd_line;
    for (int i = 0; i < fast_ema.size(); ++i) {
        macd_line.append(fast_ema[i] - slow_ema[i]);
    }

    double multiplier_signal = 2.0 / (signal_period + 1);
    signal = macd_line[0];
    for (int i = 1; i < macd_line.size(); ++i) {
        signal = macd_line[i] * multiplier_signal + signal * (1 - multiplier_signal);
    }

    macd = macd_line.last();
    histogram = macd - signal;
}

double TechnicalIndicators::calculateEMA(const QVector<double>& prices, int period) {
    if (prices.size() < period) return 0.0;

    double multiplier = 2.0 / (period + 1);
    double ema = prices[0];

    for (int i = 1; i < prices.size(); ++i) {
        ema = prices[i] * multiplier + ema * (1 - multiplier);
    }

    return ema;
}

double TechnicalIndicators::calculateSMA(const QVector<double>& prices, int period) {
    if (prices.size() < period) return 0.0;

    double sum = 0.0;
    for (int i = prices.size() - period; i < prices.size(); ++i) {
        sum += prices[i];
    }
    return sum / period;
}

void TechnicalIndicators::calculateBollingerBands(const QVector<double>& prices,
                                                   double& upper, double& middle, double& lower,
                                                   int period, double stdDev) {
    if (prices.size() < period) {
        upper = middle = lower = 0.0;
        return;
    }

    middle = calculateSMA(prices, period);

    QVector<double> recent_prices;
    for (int i = prices.size() - period; i < prices.size(); ++i) {
        recent_prices.append(prices[i]);
    }

    double sd = calculateStdDev(recent_prices);

    upper = middle + (stdDev * sd);
    lower = middle - (stdDev * sd);
}

void TechnicalIndicators::calculateStochastic(const QVector<double>& highs,
                                               const QVector<double>& lows,
                                               const QVector<double>& closes,
                                               double& k, double& d,
                                               int period) {
    if (closes.size() < period) {
        k = d = 50.0;
        return;
    }

    double highest = highs[closes.size() - period];
    double lowest = lows[closes.size() - period];

    for (int i = closes.size() - period; i < closes.size(); ++i) {
        if (highs[i] > highest) highest = highs[i];
        if (lows[i] < lowest) lowest = lows[i];
    }

    double current_close = closes.last();
    k = (current_close - lowest) / (highest - lowest) * 100.0;

    double sumK = 0.0;
    int start = qMax(0, closes.size() - period);
    for (int i = start; i < closes.size(); ++i) {
        double h = highs[i];
        double l = lows[i];
        double c = closes[i];
        double local_highest = h;
        double local_lowest = l;
        for (int j = qMax(0, i - period + 1); j <= i; ++j) {
            if (highs[j] > local_highest) local_highest = highs[j];
            if (lows[j] < local_lowest) local_lowest = lows[j];
        }
        double local_k = (c - local_lowest) / (local_highest - local_lowest) * 100.0;
        sumK += local_k;
    }
    d = sumK / period;
}

double TechnicalIndicators::calculateATR(const QVector<OHLCV>& data, int period) {
    if (data.size() < period + 1) return 0.0;

    QVector<double> tr;
    for (int i = 1; i < data.size(); ++i) {
        double high_low = data[i].high - data[i].low;
        double high_close = qAbs(data[i].high - data[i-1].close);
        double low_close = qAbs(data[i].low - data[i-1].close);
        tr.append(qMax(high_low, qMax(high_close, low_close)));
    }

    double sum = 0.0;
    for (int i = 0; i < period; ++i) {
        sum += tr[i];
    }
    return sum / period;
}

double TechnicalIndicators::calculateADX(const QVector<double>& highs,
                                         const QVector<double>& lows,
                                         const QVector<double>& closes,
                                         int period) {
    if (closes.size() < period + 1) return 0.0;

    QVector<double> plus_dm, minus_dm, tr;

    for (int i = 1; i < closes.size(); ++i) {
        double high_diff = highs[i] - highs[i-1];
        double low_diff = lows[i-1] - lows[i];

        double pdm = (high_diff > low_diff && high_diff > 0) ? high_diff : 0.0;
        double mdm = (low_diff > high_diff && low_diff > 0) ? low_diff : 0.0;

        plus_dm.append(pdm);
        minus_dm.append(mdm);

        double high_low = highs[i] - lows[i];
        double high_close = qAbs(highs[i] - closes[i-1]);
        double low_close = qAbs(lows[i] - closes[i-1]);
        tr.append(qMax(high_low, qMax(high_close, low_close)));
    }

    double plus_di = 0.0, minus_di = 0.0, adx = 0.0;

    for (int i = period; i < tr.size(); ++i) {
        double sum_tr = 0, sum_pdm = 0, sum_mdm = 0;
        for (int j = i - period; j <= i; ++j) {
            sum_tr += tr[j];
            sum_pdm += plus_dm[j];
            sum_mdm += minus_dm[j];
        }

        double smoothed_pdm = sum_pdm / period;
        double smoothed_mdm = sum_mdm / period;
        double smoothed_tr = sum_tr / period;

        double pi = smoothed_tr > 0 ? (smoothed_pdm / smoothed_tr) * 100 : 0;
        double mi = smoothed_tr > 0 ? (smoothed_mdm / smoothed_tr) * 100 : 0;

        double dx = qAbs(pi - mi) / (pi + mi) * 100;

        if (i >= period * 2) {
            adx = (adx * (period - 1) + dx) / period;
        } else {
            adx = dx;
        }

        if (i == tr.size() - 1) {
            plus_di = pi;
            minus_di = mi;
        }
    }

    return adx;
}

double TechnicalIndicators::calculateCCI(const QVector<double>& highs,
                                          const QVector<double>& lows,
                                          const QVector<double>& closes,
                                          int period) {
    if (closes.size() < period) return 0.0;

    QVector<double> typical_prices;
    for (int i = closes.size() - period; i < closes.size(); ++i) {
        typical_prices.append((highs[i] + lows[i] + closes[i]) / 3.0);
    }

    double sma = 0.0;
    for (double tp : typical_prices) sma += tp;
    sma /= period;

    double mean_deviation = 0.0;
    for (double tp : typical_prices) {
        mean_deviation += qAbs(tp - sma);
    }
    mean_deviation /= period;

    double tp = (highs.last() + lows.last() + closes.last()) / 3.0;

    if (mean_deviation == 0) return 0.0;
    return (tp - sma) / (0.015 * mean_deviation);
}

double TechnicalIndicators::calculateWilliamsR(const QVector<double>& highs,
                                                const QVector<double>& lows,
                                                const QVector<double>& closes,
                                                int period) {
    if (closes.size() < period) return -50.0;

    double highest = highs[closes.size() - period];
    double lowest = lows[closes.size() - period];

    for (int i = closes.size() - period; i < closes.size(); ++i) {
        if (highs[i] > highest) highest = highs[i];
        if (lows[i] < lowest) lowest = lows[i];
    }

    double close = closes.last();
    return ((highest - close) / (highest - lowest)) * -100.0;
}

double TechnicalIndicators::calculateMFI(const QVector<double>& highs,
                                          const QVector<double>& lows,
                                          const QVector<double>& closes,
                                          const QVector<double>& volumes,
                                          int period) {
    if (closes.size() < period) return 50.0;

    double positive_mf = 0.0, negative_mf = 0.0;

    for (int i = closes.size() - period; i < closes.size(); ++i) {
        double typical_price = (highs[i] + lows[i] + closes[i]) / 3.0;
        double money_flow = typical_price * volumes[i];

        if (i > closes.size() - period) {
            double prev_typical = (highs[i-1] + lows[i-1] + closes[i-1]) / 3.0;
            if (typical_price > prev_typical) positive_mf += money_flow;
            else negative_mf += money_flow;
        }
    }

    if (negative_mf == 0) return 100.0;
    double money_ratio = positive_mf / negative_mf;
    return 100.0 - (100.0 / (1.0 + money_ratio));
}

double TechnicalIndicators::calculateOBV(const QVector<double>& closes,
                                         const QVector<double>& volumes) {
    if (closes.size() < 2) return volumes.last();

    double obv = volumes[0];
    for (int i = 1; i < closes.size(); ++i) {
        if (closes[i] > closes[i-1]) obv += volumes[i];
        else if (closes[i] < closes[i-1]) obv -= volumes[i];
    }
    return obv;
}

double TechnicalIndicators::calculateVolatility(const QVector<double>& prices, int period) {
    if (prices.size() < period) return 0.0;

    QVector<double> returns;
    for (int i = 1; i < prices.size(); ++i) {
        if (prices[i-1] != 0) {
            returns.append((prices[i] - prices[i-1]) / prices[i-1]);
        }
    }

    if (returns.size() < 2) return 0.0;

    double mean = 0.0;
    for (double r : returns) mean += r;
    mean /= returns.size();

    double variance = 0.0;
    for (double r : returns) {
        variance += (r - mean) * (r - mean);
    }
    variance /= returns.size();

    return sqrt(variance) * sqrt(252) * 100.0;
}

double TechnicalIndicators::calculateStdDev(const QVector<double>& values) {
    if (values.isEmpty()) return 0.0;

    double mean = 0.0;
    for (double v : values) mean += v;
    mean /= values.size();

    double variance = 0.0;
    for (double v : values) {
        variance += (v - mean) * (v - mean);
    }
    variance /= values.size();

    return sqrt(variance);
}

double TechnicalIndicators::calculateWilderEMA(const QVector<double>& values, int period) {
    if (values.size() < period) return 0.0;

    double multiplier = 1.0 / period;
    double ema = 0.0;

    for (int i = 0; i < period; ++i) {
        ema += values[i];
    }
    ema /= period;

    for (int i = period; i < values.size(); ++i) {
        ema = values[i] * multiplier + ema * (1 - multiplier);
    }

    return ema;
}

IndicatorSet TechnicalIndicators::calculateAll(const QVector<OHLCV>& data) {
    IndicatorSet set;
    set = {};

    if (data.size() < 50) return set;

    QVector<double> closes, highs, lows, volumes;
    for (const auto& d : data) {
        closes.append(d.close);
        highs.append(d.high);
        lows.append(d.low);
        volumes.append(d.volume);
    }

    set.rsi = calculateRSI(closes, 14);

    QVector<double> rsi_series = calculateRSISeries(closes, 14);
    set.rsi_prev = rsi_series.size() > 1 ? rsi_series[rsi_series.size() - 2] : set.rsi;

    calculateMACD(closes, set.macd, set.macd_signal, set.macd_histogram, 12, 26, 9);

    set.ema_9 = calculateEMA(closes, 9);
    set.ema_21 = calculateEMA(closes, 21);
    set.ema_50 = calculateEMA(closes, 50);

    set.sma_20 = calculateSMA(closes, 20);
    set.sma_50 = calculateSMA(closes, 50);

    calculateBollingerBands(closes, set.bollinger_upper, set.bollinger_middle, set.bollinger_lower, 20, 2.0);

    calculateStochastic(highs, lows, closes, set.stoch_k, set.stoch_d, 14);

    set.atr = calculateATR(data, 14);

    set.adx = calculateADX(highs, lows, closes, 14);

    set.cci = calculateCCI(highs, lows, closes, 20);

    set.willr = calculateWilliamsR(highs, lows, closes, 14);

    set.mfi = calculateMFI(highs, lows, closes, volumes, 14);

    set.obv = calculateOBV(closes, volumes);

    set.price_change = ((closes.last() - closes[closes.size() - 2]) / closes[closes.size() - 2]) * 100.0;

    set.volume_change = ((volumes.last() - volumes[volumes.size() - 2]) / volumes[volumes.size() - 2]) * 100.0;

    set.volatility = calculateVolatility(closes, 20);

    QVector<double> hist;
    for (int i = qMax(0, (int)closes.size() - 20); i < (int)closes.size(); ++i) {
        hist.append(closes[i]);
    }
    set.histogram = hist;

    return set;
}

QString TechnicalIndicators::determineTrend(const IndicatorSet& indicators) {
    int bullish_signals = 0;
    int bearish_signals = 0;

    if (indicators.ema_9 > indicators.ema_21) bullish_signals += 2;
    else bearish_signals += 2;

    if (indicators.ema_21 > indicators.ema_50) bullish_signals += 1;
    else bearish_signals += 1;

    if (indicators.sma_20 > indicators.sma_50) bullish_signals += 1;
    else bearish_signals += 1;

    if (indicators.price_change > 0) bullish_signals += 2;
    else bearish_signals += 2;

    if (indicators.macd_histogram > 0) bullish_signals += 1;
    else bearish_signals += 1;

    if (bullish_signals > bearish_signals + 1) return "BULLISH";
    if (bearish_signals > bullish_signals + 1) return "BEARISH";
    return "NEUTRAL";
}

QString TechnicalIndicators::determineMomentum(const IndicatorSet& indicators) {
    int positive = 0, negative = 0;

    if (indicators.rsi > 50) positive++; else negative++;
    if (indicators.rsi > 70) positive++; else if (indicators.rsi < 30) negative++;
    if (indicators.macd_histogram > 0) positive++; else negative++;
    if (indicators.stoch_k > 50) positive++; else negative++;
    if (indicators.adx > 25) {
        if (indicators.macd_histogram > 0) positive++; else negative++;
    }

    if (positive > negative + 1) return "STRONG_BULLISH";
    if (negative > positive + 1) return "STRONG_BEARISH";
    if (positive > negative) return "MODERATE_BULLISH";
    if (negative > positive) return "MODERATE_BEARISH";
    return "NEUTRAL";
}

double TechnicalIndicators::calculateStrength(const IndicatorSet& indicators) {
    double strength = 0.0;
    double max_strength = 10.0;

    strength += (indicators.rsi - 50) / 50.0;

    if (indicators.adx > 25) strength += 0.5;
    if (indicators.adx > 40) strength += 0.5;

    if (indicators.macd_histogram > 0) strength += 0.5;
    if (qAbs(indicators.macd_histogram) > indicators.atr * 0.5) strength += 0.5;

    if (indicators.close > indicators.bollinger_middle) strength += 0.3;

    double price_position = (indicators.close - indicators.bollinger_lower) /
                           (indicators.bollinger_upper - indicators.bollinger_lower);
    if (price_position < 0.2) strength += 0.5;
    else if (price_position > 0.8) strength -= 0.5;

    if (indicators.mfi > 80) strength -= 0.5;
    else if (indicators.mfi < 20) strength += 0.5;

    return qBound(-1.0, strength / max_strength, 1.0);
}

}