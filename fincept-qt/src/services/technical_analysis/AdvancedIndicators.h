#pragma once

#include "TechnicalIndicators.h"
#include <QObject>
#include <QMap>
#include <QPair>

namespace fincept::services::ta {

struct IchimokuCloud {
    double tenkan_sen;
    double kijun_sen;
    double senkou_span_a;
    double senkou_span_b;
    double chikou_span;
    QString trend_direction;
    double cloud_strength;
};

struct SupertrendResult {
    double upper_band;
    double lower_band;
    double trend;
    bool is_uptrend;
};

struct VWAPResult {
    double vwap;
    double upper_band;
    double lower_band;
    double std_dev_multiplier;
};

struct PivotPoint {
    double pivot;
    double r1, r2, r3;
    double s1, s2, s3;
};

struct MarketStructure {
    bool is_bos;
    bool is_choch;
    QString structure_type;
    double confirmation_level;
    int swing_high_idx;
    int swing_low_idx;
};

struct DivergenceResult {
    bool bullish_divergence;
    bool bearish_divergence;
    double strength;
    QString indicator_name;
    int price_swing_low;
    int price_swing_high;
    int indicator_swing_low;
    int indicator_swing_high;
};

class AdvancedIndicators : public QObject {
    Q_OBJECT
public:
    explicit AdvancedIndicators(QObject* parent = nullptr);

    static IchimokuCloud calculateIchimoku(const QVector<OHLCV>& data,
                                            int tenkan_period = 9,
                                            int kijun_period = 26,
                                            int senkou_period = 52);

    static SupertrendResult calculateSupertrend(const QVector<OHLCV>& data,
                                                  int period = 10,
                                                  double multiplier = 3.0);

    static VWAPResult calculateVWAP(const QVector<OHLCV>& data, double std_dev = 2.0);

    static PivotPoint calculatePivotPoints(const QVector<OHLCV>& data,
                                             const QString& type = "STANDARD");

    static QVector<double> calculateEMA_series(const QVector<double>& prices, int period);

    static double calculatePriceEfficiency(const QVector<double>& prices);

    static MarketStructure detectMarketStructure(const QVector<OHLCV>& data,
                                                   const QVector<double>& closes,
                                                   int lookback = 20);

    static DivergenceResult detectRSIDivergence(const QVector<double>& prices,
                                                 const QVector<double>& rsi_values,
                                                 int lookback = 20);

    static DivergenceResult detectMACDDivergence(const QVector<double>& prices,
                                                   const QVector<double>& macd_histogram,
                                                   int lookback = 20);

    static double calculateVolumeWeightedPrice(const QVector<OHLCV>& data);

    static QMap<QString, double> calculateSupportResistance(const QVector<OHLCV>& data,
                                                            int window = 20);

    static double calculateOrderFlowImbalance(const QVector<OHLCV>& data,
                                               const QJsonObject& bid_ask);

    static QVector<double> calculateVolumeProfile(const QVector<OHLCV>& data,
                                                   int bins = 20);

    static QString determineMarketRegime(const IndicatorSet& indicators,
                                          const IchimokuCloud& ichimoku,
                                          const SupertrendResult& supertrend);

    static double calculateCompositeScore(const IndicatorSet& indicators,
                                           const IchimokuCloud& ichimoku,
                                           const SupertrendResult& supertrend,
                                           const DivergenceResult& divergence);

private:
    static QPair<int, int> findSwingPoints(const QVector<double>& prices, int lookback);
    static bool isSwingHigh(const QVector<double>& prices, int idx, int range);
    static bool isSwingLow(const QVector<double>& prices, int idx, int range);
};

}