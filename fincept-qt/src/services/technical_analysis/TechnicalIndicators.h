#pragma once
#include <QObject>
#include <QVector>
#include <QMap>
#include <QJsonObject>
#include <cmath>

namespace fincept::services::ta {

struct OHLCV {
    double open;
    double high;
    double low;
    double close;
    double volume;
    qint64 timestamp;
};

struct IndicatorResult {
    QVector<double> values;
    QVector<qint64> timestamps;
};

struct IndicatorSet {
    double rsi;
    double rsi_prev;
    double macd;
    double macd_signal;
    double macd_histogram;
    double ema_9;
    double ema_21;
    double ema_50;
    double sma_20;
    double sma_50;
    double bollinger_upper;
    double bollinger_middle;
    double bollinger_lower;
    double stoch_k;
    double stoch_d;
    double atr;
    double adx;
    double cci;
    double willr;
    double mfi;
    double obv;
    double price_change;
    double volume_change;
    double volatility;
    QVector<double> histogram;
};

class TechnicalIndicators : public QObject {
    Q_OBJECT
public:
    explicit TechnicalIndicators(QObject* parent = nullptr);

    static double calculateRSI(const QVector<double>& prices, int period = 14);
    static QVector<double> calculateRSISeries(const QVector<double>& prices, int period = 14);

    static void calculateMACD(const QVector<double>& prices,
                              double& macd, double& signal, double& histogram,
                              int fast = 12, int slow = 26, int signal_period = 9);

    static double calculateEMA(const QVector<double>& prices, int period);
    static double calculateSMA(const QVector<double>& prices, int period);

    static void calculateBollingerBands(const QVector<double>& prices,
                                        double& upper, double& middle, double& lower,
                                        int period = 20, double stdDev = 2.0);

    static void calculateStochastic(const QVector<double>& highs,
                                    const QVector<double>& lows,
                                    const QVector<double>& closes,
                                    double& k, double& d,
                                    int period = 14);

    static double calculateATR(const QVector<OHLCV>& data, int period = 14);

    static double calculateADX(const QVector<double>& highs,
                               const QVector<double>& lows,
                               const QVector<double>& closes,
                               int period = 14);

    static double calculateCCI(const QVector<double>& highs,
                               const QVector<double>& lows,
                               const QVector<double>& closes,
                               int period = 20);

    static double calculateWilliamsR(const QVector<double>& highs,
                                     const QVector<double>& lows,
                                     const QVector<double>& closes,
                                     int period = 14);

    static double calculateMFI(const QVector<double>& highs,
                               const QVector<double>& lows,
                               const QVector<double>& closes,
                               const QVector<double>& volumes,
                               int period = 14);

    static double calculateOBV(const QVector<double>& closes,
                               const QVector<double>& volumes);

    static double calculateVolatility(const QVector<double>& prices, int period = 20);

    static IndicatorSet calculateAll(const QVector<OHLCV>& data);

    static QString determineTrend(const IndicatorSet& indicators);
    static QString determineMomentum(const IndicatorSet& indicators);
    static double calculateStrength(const IndicatorSet& indicators);

private:
    static double calculateStdDev(const QVector<double>& values);
    static double calculateWilderEMA(const QVector<double>& values, int period);
};

}