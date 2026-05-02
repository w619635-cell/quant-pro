#include "AdvancedIndicators.h"
#include <algorithm>
#include <cmath>

namespace fincept::services::ta {

AdvancedIndicators::AdvancedIndicators(QObject* parent) : QObject(parent) {}

QPair<int, int> AdvancedIndicators::findSwingPoints(const QVector<double>& prices, int lookback) {
    if (prices.size() < lookback * 2 + 1) return {-1, -1};

    int swing_low = prices.size() - lookback;
    int swing_high = prices.size() - lookback;

    double min_val = prices[swing_low];
    double max_val = prices[swing_high];

    for (int i = prices.size() - lookback; i < prices.size(); ++i) {
        if (prices[i] < min_val) {
            min_val = prices[i];
            swing_low = i;
        }
        if (prices[i] > max_val) {
            max_val = prices[i];
            swing_high = i;
        }
    }

    return {swing_low, swing_high};
}

bool AdvancedIndicators::isSwingHigh(const QVector<double>& prices, int idx, int range) {
    if (idx < range || idx >= prices.size() - range) return false;

    for (int i = idx - range; i <= idx + range; ++i) {
        if (i != idx && prices[i] >= prices[idx]) return false;
    }
    return true;
}

bool AdvancedIndicators::isSwingLow(const QVector<double>& prices, int idx, int range) {
    if (idx < range || idx >= prices.size() - range) return false;

    for (int i = idx - range; i <= idx + range; ++i) {
        if (i != idx && prices[i] <= prices[idx]) return false;
    }
    return true;
}

IchimokuCloud AdvancedIndicators::calculateIchimoku(const QVector<OHLCV>& data,
                                                       int tenkan_period,
                                                       int kijun_period,
                                                       int senkou_period) {
    IchimokuCloud result = {0, 0, 0, 0, 0, "NEUTRAL", 0};

    if (data.size() < senkou_period + kijun_period) return result;

    QVector<double> highs, lows, closes;
    for (const auto& d : data) {
        highs.append(d.high);
        lows.append(d.low);
        closes.append(d.close);
    }

    auto find_highest = [&](int start, int end) {
        double m = highs[start];
        for (int i = start; i < end && i < highs.size(); ++i)
            if (highs[i] > m) m = highs[i];
        return m;
    };

    auto find_lowest = [&](int start, int end) {
        double m = lows[start];
        for (int i = start; i < end && i < lows.size(); ++i)
            if (lows[i] < m) m = lows[i];
        return m;
    };

    int last_idx = data.size() - 1;

    double tenkan_sum = 0;
    for (int i = last_idx - tenkan_period + 1; i <= last_idx; ++i) {
        tenkan_sum += qMax(highs[i], lows[i]);
    }
    result.tenkan_sen = tenkan_sum / tenkan_period;

    double kijun_sum = 0;
    for (int i = last_idx - kijun_period + 1; i <= last_idx; ++i) {
        kijun_sum += qMax(highs[i], lows[i]);
    }
    result.kijun_sen = kijun_sum / kijun_period;

    result.senkou_span_a = (result.tenkan_sen + result.kijun_sen) / 2.0;

    double senkou_b_sum = 0;
    for (int i = last_idx - senkou_period + 1; i <= last_idx; ++i) {
        senkou_b_sum += qMax(highs[i], lows[i]);
    }
    result.senkou_span_b = senkou_b_sum / senkou_period;

    result.chikou_span = closes.last();

    if (result.tenkan_sen > result.kijun_sen && result.senkou_span_a > result.senkou_span_b) {
        result.trend_direction = "STRONG_BULLISH";
        result.cloud_strength = 1.0;
    }
    else if (result.tenkan_sen < result.kijun_sen && result.senkou_span_a < result.senkou_span_b) {
        result.trend_direction = "STRONG_BEARISH";
        result.cloud_strength = 1.0;
    }
    else if (result.tenkan_sen > result.kijun_sen) {
        result.trend_direction = "BULLISH";
        result.cloud_strength = 0.6;
    }
    else if (result.tenkan_sen < result.kijun_sen) {
        result.trend_direction = "BEARISH";
        result.cloud_strength = 0.6;
    }
    else {
        result.trend_direction = "NEUTRAL";
        result.cloud_strength = 0.3;
    }

    return result;
}

SupertrendResult AdvancedIndicators::calculateSupertrend(const QVector<OHLCV>& data,
                                                           int period,
                                                           double multiplier) {
    SupertrendResult result = {0, 0, 0, false};

    if (data.size() < period) return result;

    QVector<double> closes, highs, lows;
    for (const auto& d : data) {
        closes.append(d.close);
        highs.append(d.high);
        lows.append(d.low);
    }

    QVector<double> tr;
    for (int i = 1; i < data.size(); ++i) {
        double high_low = highs[i] - lows[i];
        double high_close = qAbs(highs[i] - closes[i-1]);
        double low_close = qAbs(lows[i] - closes[i-1]);
        tr.append(qMax(high_low, qMax(high_close, low_close)));
    }

    double atr = 0;
    for (int i = 0; i < period; ++i) atr += tr[i];
    atr /= period;

    QVector<double> upper_band(data.size()), lower_band(data.size());

    for (int i = period; i < data.size(); ++i) {
        double hl_avg = (highs[i] + lows[i]) / 2.0;
        upper_band[i] = hl_avg + (multiplier * atr);
        lower_band[i] = hl_avg - (multiplier * atr);
    }

    result.upper_band = upper_band.last();
    result.lower_band = lower_band.last();

    double close_price = closes.last();
    if (close_price > result.upper_band) {
        result.is_uptrend = true;
        result.trend = 1.0;
    }
    else if (close_price < result.lower_band) {
        result.is_uptrend = false;
        result.trend = -1.0;
    }
    else {
        result.is_uptrend = (result.upper_band > result.lower_band);
        result.trend = result.is_uptrend ? 0.5 : -0.5;
    }

    return result;
}

VWAPResult AdvancedIndicators::calculateVWAP(const QVector<OHLCV>& data, double std_dev) {
    VWAPResult result = {0, 0, 0, std_dev};

    if (data.isEmpty()) return result;

    double total_pv = 0;
    double total_volume = 0;

    for (const auto& d : data) {
        double typical_price = (d.high + d.low + d.close) / 3.0;
        total_pv += typical_price * d.volume;
        total_volume += d.volume;
    }

    if (total_volume > 0) {
        result.vwap = total_pv / total_volume;
    }

    double variance = 0;
    for (const auto& d : data) {
        double typical_price = (d.high + d.low + d.close) / 3.0;
        double diff = typical_price - result.vwap;
        variance += diff * diff * d.volume;
    }
    variance /= total_volume;

    double std_dev_val = sqrt(variance);

    result.upper_band = result.vwap + (std_dev * std_dev_val);
    result.lower_band = result.vwap - (std_dev * std_dev_val);

    return result;
}

PivotPoint AdvancedIndicators::calculatePivotPoints(const QVector<OHLCV>& data,
                                                      const QString& type) {
    PivotPoint pp = {0, 0, 0, 0, 0, 0, 0};

    if (data.size() < 1) return pp;

    double h = data.last().high;
    double l = data.last().low;
    double c = data.last().close;

    if (data.size() >= 5) {
        h = qMax(data[data.size()-1].high, data[data.size()-2].high);
        h = qMax(h, data[data.size()-3].high);
        h = qMax(h, data[data.size()-4].high);
        h = qMax(h, data[data.size()-5].high);

        l = qMin(data[data.size()-1].low, data[data.size()-2].low);
        l = qMin(l, data[data.size()-3].low);
        l = qMin(l, data[data.size()-4].low);
        l = qMin(l, data[data.size()-5].low);

        c = data[data.size()-1].close;
    }

    pp.pivot = (h + l + c) / 3.0;

    if (type == "FIBONACCI") {
        pp.r1 = pp.pivot + (h - l) * 0.382;
        pp.r2 = pp.pivot + (h - l) * 0.618;
        pp.r3 = pp.pivot + (h - l);
        pp.s1 = pp.pivot - (h - l) * 0.382;
        pp.s2 = pp.pivot - (h - l) * 0.618;
        pp.s3 = pp.pivot - (h - l);
    }
    else if (type == "WOODIE") {
        pp.r1 = (2 * pp.pivot) - l;
        pp.r2 = pp.pivot + (h - l);
        pp.r3 = h + 2 * (pp.pivot - l);
        pp.s1 = (2 * pp.pivot) - h;
        pp.s2 = pp.pivot - (h - l);
        pp.s3 = l - 2 * (h - pp.pivot);
    }
    else {
        pp.r1 = (2 * pp.pivot) - l;
        pp.r2 = pp.pivot + (h - l);
        pp.r3 = h + 2 * (pp.pivot - l);
        pp.s1 = (2 * pp.pivot) - h;
        pp.s2 = pp.pivot - (h - l);
        pp.s3 = l - 2 * (h - pp.pivot);
    }

    return pp;
}

QVector<double> AdvancedIndicators::calculateEMA_series(const QVector<double>& prices, int period) {
    QVector<double> ema;

    if (prices.size() < period) return ema;

    double multiplier = 2.0 / (period + 1);
    double ema_val = prices[0];

    for (int i = 0; i < period; ++i) {
        ema_val = (prices[i] * multiplier) + (ema_val * (1 - multiplier));
    }

    for (int i = period - 1; i < prices.size(); ++i) {
        ema_val = (prices[i] * multiplier) + (ema_val * (1 - multiplier));
        ema.append(ema_val);
    }

    return ema;
}

double AdvancedIndicators::calculatePriceEfficiency(const QVector<double>& prices) {
    if (prices.size() < 2) return 0;

    double total_distance = 0;
    for (int i = 1; i < prices.size(); ++i) {
        total_distance += qAbs(prices[i] - prices[i-1]);
    }

    double net_change = qAbs(prices.last() - prices.first());

    if (total_distance == 0) return 0;
    return net_change / total_distance;
}

MarketStructure AdvancedIndicators::detectMarketStructure(const QVector<OHLCV>& data,
                                                            const QVector<double>& closes,
                                                            int lookback) {
    MarketStructure ms = {false, false, "CONSOLIDATION", 0, -1, -1};

    if (data.size() < lookback * 2) return ms;

    QVector<int> swing_highs, swing_lows;
    for (int i = lookback; i < (int)closes.size() - lookback; ++i) {
        if (isSwingHigh(closes, i, lookback/2)) swing_highs.append(i);
        if (isSwingLow(closes, i, lookback/2)) swing_lows.append(i);
    }

    if (swing_highs.size() >= 2 && swing_lows.size() >= 2) {
        int last_high = swing_highs.last();
        int last_low = swing_lows.last();

        ms.swing_high_idx = last_high;
        ms.swing_low_idx = last_low;

        if (last_low > last_high) {
            ms.structure_type = "UPTREND";
            ms.is_bos = closes.last() > closes[last_high];
            ms.confirmation_level = ms.is_bos ? 0.8 : 0.3;
        }
        else if (last_high > last_low) {
            ms.structure_type = "DOWNTREND";
            ms.is_bos = closes.last() < closes[last_low];
            ms.confirmation_level = ms.is_bos ? 0.8 : 0.3;
        }
        else {
            ms.structure_type = "CONSOLIDATION";
            ms.confirmation_level = 0.2;
        }

        if (swing_highs.size() >= 3 || swing_lows.size() >= 3) {
            ms.is_choch = true;
            ms.confirmation_level += 0.2;
        }
    }

    return ms;
}

DivergenceResult AdvancedIndicators::detectRSIDivergence(const QVector<double>& prices,
                                                          const QVector<double>& rsi_values,
                                                          int lookback) {
    DivergenceResult result = {false, false, 0, "RSI", -1, -1, -1, -1};

    if (prices.size() < lookback || rsi_values.size() < lookback) return result;

    int price_swing_low_idx = -1, price_swing_high_idx = -1;
    double price_low = prices[prices.size() - lookback];
    double price_high = prices[prices.size() - lookback];

    int rsi_swing_low_idx = -1, rsi_swing_high_idx = -1;
    double rsi_low = rsi_values[rsi_values.size() - lookback];
    double rsi_high = rsi_values[rsi_values.size() - lookback];

    for (int i = prices.size() - lookback; i < prices.size(); ++i) {
        if (prices[i] < price_low) {
            price_low = prices[i];
            price_swing_low_idx = i;
        }
        if (prices[i] > price_high) {
            price_high = prices[i];
            price_swing_high_idx = i;
        }
    }

    for (int i = rsi_values.size() - lookback; i < rsi_values.size(); ++i) {
        if (rsi_values[i] < rsi_low) {
            rsi_low = rsi_values[i];
            rsi_swing_low_idx = i;
        }
        if (rsi_values[i] > rsi_high) {
            rsi_high = rsi_values[i];
            rsi_swing_high_idx = i;
        }
    }

    if (price_swing_low_idx > 0 && rsi_swing_low_idx > 0) {
        double prev_price_low = prices[price_swing_low_idx - 1];
        double prev_rsi_low = rsi_values[rsi_swing_low_idx - 1];

        bool price_making_lower_low = prices.last() < prices[price_swing_low_idx];
        bool rsi_making_higher_low = rsi_values.last() > rsi_values[rsi_swing_low_idx];

        if (price_making_lower_low && rsi_making_higher_low) {
            result.bullish_divergence = true;
            result.strength = 0.8;
            result.price_swing_low = price_swing_low_idx;
            result.indicator_swing_low = rsi_swing_low_idx;
        }
    }

    if (price_swing_high_idx > 0 && rsi_swing_high_idx > 0) {
        bool price_making_higher_high = prices.last() > prices[price_swing_high_idx];
        bool rsi_making_lower_high = rsi_values.last() < rsi_values[rsi_swing_high_idx];

        if (price_making_higher_high && rsi_making_lower_high) {
            result.bearish_divergence = true;
            result.strength = 0.8;
            result.price_swing_high = price_swing_high_idx;
            result.indicator_swing_high = rsi_swing_high_idx;
        }
    }

    return result;
}

DivergenceResult AdvancedIndicators::detectMACDDivergence(const QVector<double>& prices,
                                                           const QVector<double>& macd_histogram,
                                                           int lookback) {
    DivergenceResult result = {false, false, 0, "MACD", -1, -1, -1, -1};

    if (prices.size() < lookback || macd_histogram.size() < lookback) return result;

    int start = prices.size() - lookback;

    double min_price = prices[start];
    int min_price_idx = start;
    double max_price = prices[start];
    int max_price_idx = start;

    double min_hist = macd_histogram[start];
    int min_hist_idx = start;
    double max_hist = macd_histogram[start];
    int max_hist_idx = start;

    for (int i = start; i < prices.size(); ++i) {
        if (prices[i] < min_price) { min_price = prices[i]; min_price_idx = i; }
        if (prices[i] > max_price) { max_price = prices[i]; max_price_idx = i; }
        if (macd_histogram[i] < min_hist) { min_hist = macd_histogram[i]; min_hist_idx = i; }
        if (macd_histogram[i] > max_hist) { max_hist = macd_histogram[i]; max_hist_idx = i; }
    }

    double last_price = prices.last();
    double last_hist = macd_histogram.last();

    if (last_price < min_price && last_hist > min_hist &&
        (max_price_idx > min_price_idx || max_hist_idx > min_hist_idx)) {
        result.bullish_divergence = true;
        result.strength = 0.75;
        result.price_swing_low = min_price_idx;
        result.indicator_swing_low = min_hist_idx;
    }

    if (last_price > max_price && last_hist < max_hist &&
        (min_price_idx > max_price_idx || min_hist_idx > max_hist_idx)) {
        result.bearish_divergence = true;
        result.strength = 0.75;
        result.price_swing_high = max_price_idx;
        result.indicator_swing_high = max_hist_idx;
    }

    return result;
}

double AdvancedIndicators::calculateVolumeWeightedPrice(const QVector<OHLCV>& data) {
    double total_pv = 0;
    double total_volume = 0;

    for (const auto& d : data) {
        double typical_price = (d.high + d.low + d.close) / 3.0;
        total_pv += typical_price * d.volume;
        total_volume += d.volume;
    }

    return total_volume > 0 ? total_pv / total_volume : 0;
}

QMap<QString, double> AdvancedIndicators::calculateSupportResistance(const QVector<OHLCV>& data,
                                                                        int window) {
    QMap<QString, double> levels;

    if (data.size() < window * 2) return levels;

    QVector<double> highs, lows;
    for (int i = window; i < (int)data.size() - window; ++i) {
        highs.append(data[i].high);
        lows.append(data[i].low);
    }

    QVector<double> resistance_levels, support_levels;

    for (int i = window; i < (int)data.size() - window; ++i) {
        bool is_high = true;
        for (int j = i - window; j <= i + window; ++j) {
            if (j >= 0 && j < data.size() && j != i && data[j].high >= data[i].high) {
                is_high = false;
                break;
            }
        }
        if (is_high) resistance_levels.append(data[i].high);

        bool is_low = true;
        for (int j = i - window; j <= i + window; ++j) {
            if (j >= 0 && j < data.size() && j != i && data[j].low <= data[i].low) {
                is_low = false;
                break;
            }
        }
        if (is_low) support_levels.append(data[i].low);
    }

    std::sort(resistance_levels.begin(), resistance_levels.end(), std::greater<double>());
    std::sort(support_levels.begin(), support_levels.end());

    if (resistance_levels.size() >= 3) {
        levels["R1"] = resistance_levels[0];
        levels["R2"] = resistance_levels[1];
        levels["R3"] = resistance_levels[2];
    }

    if (support_levels.size() >= 3) {
        levels["S1"] = support_levels[0];
        levels["S2"] = support_levels[1];
        levels["S3"] = support_levels[2];
    }

    return levels;
}

double AdvancedIndicators::calculateOrderFlowImbalance(const QVector<OHLCV>& data,
                                                       const QJsonObject& bid_ask) {
    if (data.isEmpty()) return 0;

    double buy_volume = 0;
    double sell_volume = 0;

    for (int i = qMax(0, (int)data.size() - 20); i < data.size(); ++i) {
        if (data[i].close > data[i].open) {
            buy_volume += data[i].volume;
        } else {
            sell_volume += data[i].volume;
        }
    }

    double total_volume = buy_volume + sell_volume;
    if (total_volume == 0) return 0;

    return (buy_volume - sell_volume) / total_volume;
}

QVector<double> AdvancedIndicators::calculateVolumeProfile(const QVector<OHLCV>& data,
                                                            int bins) {
    QVector<double> profile;

    if (data.isEmpty()) return profile;

    double min_price = data[0].low;
    double max_price = data[0].high;

    for (const auto& d : data) {
        if (d.low < min_price) min_price = d.low;
        if (d.high > max_price) max_price = d.high;
    }

    double range = max_price - min_price;
    if (range == 0) return profile;

    double bin_size = range / bins;
    QVector<double> bin_volumes(bins, 0);

    for (const auto& d : data) {
        int low_bin = qMin((int)((d.low - min_price) / bin_size), bins - 1);
        int high_bin = qMin((int)((d.high - min_price) / bin_size), bins - 1);

        for (int b = low_bin; b <= high_bin; ++b) {
            bin_volumes[b] += d.volume / (high_bin - low_bin + 1);
        }
    }

    return bin_volumes;
}

QString AdvancedIndicators::determineMarketRegime(const IndicatorSet& indicators,
                                                  const IchimokuCloud& ichimoku,
                                                  const SupertrendResult& supertrend) {
    int bullish_count = 0;
    int bearish_count = 0;

    if (indicators.adx > 25) {
        if (indicators.macd_histogram > 0) bullish_count += 2;
        else bearish_count += 2;
    }

    if (ichimoku.trend_direction.contains("BULLISH")) bullish_count += 3;
    else if (ichimoku.trend_direction.contains("BEARISH")) bearish_count += 3;

    if (supertrend.is_uptrend) bullish_count += 2;
    else bearish_count += 2;

    if (indicators.volatility > 5.0) return "HIGH_VOLATILITY";
    if (indicators.volatility < 1.5) return "LOW_VOLATILITY";

    if (bullish_count > bearish_count + 2) return "STRONG_UPTREND";
    if (bearish_count > bullish_count + 2) return "STRONG_DOWNTREND";
    if (bullish_count > bearish_count) return "WEAK_UPTREND";
    if (bearish_count > bullish_count) return "WEAK_DOWNTREND";

    return "CONSOLIDATION";
}

double AdvancedIndicators::calculateCompositeScore(const IndicatorSet& indicators,
                                                   const IchimokuCloud& ichimoku,
                                                   const SupertrendResult& supertrend,
                                                   const DivergenceResult& divergence) {
    double score = 0.0;

    score += (indicators.rsi - 50) / 100.0;

    score += indicators.macd_histogram / 200.0;

    if (ichimoku.cloud_strength > 0.5) {
        if (ichimoku.trend_direction.contains("BULLISH")) score += 0.2;
        else if (ichimoku.trend_direction.contains("BEARISH")) score -= 0.2;
    }

    if (supertrend.is_uptrend) score += 0.15;
    else score -= 0.15;

    if (divergence.bullish_divergence) score += 0.25;
    if (divergence.bearish_divergence) score -= 0.25;

    if (indicators.adx > 30) score *= 1.2;

    return qBound(-1.0, score, 1.0);
}

}