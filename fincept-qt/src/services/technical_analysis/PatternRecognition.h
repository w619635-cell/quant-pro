#pragma once

#include "TechnicalIndicators.h"
#include <QString>
#include <QVector>
#include <QList>

namespace fincept::services::ta {

enum class PatternType {
    NONE,
    HAMMER,
    INVERTED_HAMMER,
    SHOOTING_STAR,
    HANGING_MAN,
    BULLISH_ENGULFING,
    BEARISH_ENGULFING,
    MORNING_STAR,
    EVENING_STAR,
    DOJI,
    DRAGONFLY_DOJI,
    GRAVESTONE_DOJI,
    PIERCING_LINE,
    DARK_CLOUD_COVER,
    THREE_WHITE_SOLDIERS,
    THREE_BLACK_CROWS,
    MARUBOZU,
    SPINNING_TOP
};

struct PatternResult {
    PatternType type;
    QString name;
    QString direction;
    double confidence;
    QString description;
};

struct MultiCandlePattern {
    QString name;
    QString direction;
    double confidence;
    QString description;
    int required_candles;
};

class PatternRecognition : public QObject {
    Q_OBJECT
public:
    explicit PatternRecognition(QObject* parent = nullptr);

    static PatternResult analyzeSingleCandle(const OHLCV& candle, double atr);
    static PatternResult detectPattern(const QVector<OHLCV>& candles, int position = -1);
    static QVector<PatternResult> analyzeRecentPatterns(const QVector<OHLCV>& candles, int count = 10);

    static MultiCandlePattern detectMultiCandlePattern(const QVector<OHLCV>& candles);

    static QString patternToString(PatternType type);
    static QString directionToString(const QString& direction);

private:
    static bool isHammer(const OHLCV& candle, double atr);
    static bool isInvertedHammer(const OHLCV& candle, double atr);
    static bool isShootingStar(const OHLCV& candle, double atr);
    static bool isDoji(const OHLCV& candle, double atr);
    static bool isSpinningTop(const OHLCV& candle, double atr);
    static bool isMarubozu(const OHLCV& candle);
    static bool isBullishEngulfing(const OHLCV& prev, const OHLCV& curr);
    static bool isBearishEngulfing(const OHLCV& prev, const OHLCV& curr);
    static bool isMorningStar(const QVector<OHLCV>& candles);
    static bool isEveningStar(const QVector<OHLCV>& candles);
    static bool isPiercingLine(const OHLCV& prev, const OHLCV& curr);
    static bool isDarkCloudCover(const OHLCV& prev, const OHLCV& curr);
};

}