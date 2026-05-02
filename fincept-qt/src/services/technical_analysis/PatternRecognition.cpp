#include "PatternRecognition.h"

namespace fincept::services::ta {

PatternRecognition::PatternRecognition(QObject* parent)
    : QObject(parent) {}

bool PatternRecognition::isHammer(const OHLCV& candle, double atr) {
    double body = qAbs(candle.close - candle.open);
    double lower_shadow = qMin(candle.open, candle.close) - candle.low;
    double upper_shadow = candle.high - qMax(candle.open, candle.close);

    bool small_upper_shadow = upper_shadow < body * 0.3;
    bool large_lower_shadow = lower_shadow > body * 2.0;
    bool body_in_upper_half = qMin(candle.open, candle.close) > (candle.low + (candle.high - candle.low) * 0.5);

    return small_upper_shadow && large_lower_shadow && body_in_upper_half && body > 0;
}

bool PatternRecognition::isInvertedHammer(const OHLCV& candle, double atr) {
    double body = qAbs(candle.close - candle.open);
    double lower_shadow = qMin(candle.open, candle.close) - candle.low;
    double upper_shadow = candle.high - qMax(candle.open, candle.close);

    bool large_upper_shadow = upper_shadow > body * 2.0;
    bool small_lower_shadow = lower_shadow < body * 0.3;
    bool body_in_lower_half = qMax(candle.open, candle.close) < (candle.low + (candle.high - candle.low) * 0.5);

    return large_upper_shadow && small_lower_shadow && body_in_lower_half && body > 0;
}

bool PatternRecognition::isShootingStar(const OHLCV& candle, double atr) {
    double body = qAbs(candle.close - candle.open);
    double lower_shadow = qMin(candle.open, candle.close) - candle.low;
    double upper_shadow = candle.high - qMax(candle.open, candle.close);

    bool large_upper_shadow = upper_shadow > body * 2.0;
    bool small_lower_shadow = lower_shadow < body * 0.3;
    bool body_in_lower_half = qMax(candle.open, candle.close) < (candle.low + (candle.high - candle.low) * 0.5);

    bool bearish = candle.close < candle.open;

    return large_upper_shadow && small_lower_shadow && body_in_lower_half && bearish && body > 0;
}

bool PatternRecognition::isDoji(const OHLCV& candle, double atr) {
    double body = qAbs(candle.close - candle.open);
    double range = candle.high - candle.low;

    return body < range * 0.1 && range > atr * 0.5;
}

bool PatternRecognition::isSpinningTop(const OHLCV& candle, double atr) {
    double body = qAbs(candle.close - candle.open);
    double range = candle.high - candle.low;

    double upper_shadow = candle.high - qMax(candle.open, candle.close);
    double lower_shadow = qMin(candle.open, candle.close) - candle.low;

    bool small_body = body < range * 0.3;
    bool long_shadows = upper_shadow > range * 0.3 && lower_shadow > range * 0.3;

    return small_body && long_shadows;
}

bool PatternRecognition::isMarubozu(const OHLCV& candle) {
    double body = qAbs(candle.close - candle.open);
    double range = candle.high - candle.low;

    double upper_shadow = candle.high - qMax(candle.open, candle.close);
    double lower_shadow = qMin(candle.open, candle.close) - candle.low;

    bool large_body = body > range * 0.9;
    bool no_shadows = upper_shadow < body * 0.05 && lower_shadow < body * 0.05;

    return large_body && no_shadows;
}

bool PatternRecognition::isBullishEngulfing(const OHLCV& prev, const OHLCV& curr) {
    bool prev_bearish = prev.close < prev.open;
    bool curr_bullish = curr.close > curr.open;

    if (!prev_bearish || !curr_bullish) return false;

    bool body_engulfs = qMin(prev.open, prev.close) > qMax(curr.open, curr.close) &&
                        qMax(prev.open, prev.close) < qMin(curr.open, curr.close);

    return body_engulfs;
}

bool PatternRecognition::isBearishEngulfing(const OHLCV& prev, const OHLCV& curr) {
    bool prev_bullish = prev.close > prev.open;
    bool curr_bearish = curr.close < curr.open;

    if (!prev_bullish || !curr_bearish) return false;

    bool body_engulfs = qMin(curr.open, curr.close) > qMax(prev.open, prev.open) &&
                        qMin(prev.open, prev.close) > qMax(curr.open, curr.close);

    return body_engulfs;
}

bool PatternRecognition::isMorningStar(const QVector<OHLCV>& candles) {
    if (candles.size() < 3) return false;

    const OHLCV& first = candles[candles.size() - 3];
    const OHLCV& second = candles[candles.size() - 2];
    const OHLCV& third = candles[candles.size() - 1];

    bool first_bearish = first.close < first.open;
    bool second_small = qAbs(second.close - second.open) < qAbs(first.close - first.open) * 0.5;
    bool third_bullish = third.close > third.open;

    bool gap_down = second.high < first.low;
    bool third_engulfs = third.close > (first.open + first.close) / 2.0;

    return first_bearish && second_small && third_bullish && (gap_down || third_engulfs);
}

bool PatternRecognition::isEveningStar(const QVector<OHLCV>& candles) {
    if (candles.size() < 3) return false;

    const OHLCV& first = candles[candles.size() - 3];
    const OHLCV& second = candles[candles.size() - 2];
    const OHLCV& third = candles[candles.size() - 1];

    bool first_bullish = first.close > first.open;
    bool second_small = qAbs(second.close - second.open) < qAbs(first.close - first.open) * 0.5;
    bool third_bearish = third.close < third.open;

    bool gap_up = second.low > first.high;
    bool third_engulfs = third.close < (first.open + first.close) / 2.0;

    return first_bullish && second_small && third_bearish && (gap_up || third_engulfs);
}

bool PatternRecognition::isPiercingLine(const OHLCV& prev, const OHLCV& curr) {
    bool prev_bearish = prev.close < prev.open;
    bool curr_bullish = curr.close > curr.open;

    if (!prev_bearish || !curr_bullish) return false;

    bool opens_gap_down = curr.open < prev.close;
    bool closes_above_mid = curr.close > (prev.open + prev.close) / 2.0;

    return opens_gap_down && closes_above_mid;
}

bool PatternRecognition::isDarkCloudCover(const OHLCV& prev, const OHLCV& curr) {
    bool prev_bullish = prev.close > prev.open;
    bool curr_bearish = curr.close < curr.open;

    if (!prev_bullish || !curr_bearish) return false;

    bool opens_gap_up = curr.open > prev.close;
    bool closes_below_mid = curr.close < (prev.open + prev.close) / 2.0;

    return opens_gap_up && closes_below_mid;
}

PatternResult PatternRecognition::analyzeSingleCandle(const OHLCV& candle, double atr) {
    PatternResult result;
    result.type = PatternType::NONE;
    result.confidence = 0.0;

    if (isHammer(candle, atr)) {
        result.type = PatternType::HAMMER;
        result.name = "Hammer";
        result.direction = "BULLISH";
        result.confidence = 0.8;
        result.description = "Reversal bullish - sferă de jos, corp în partea de sus";
    }
    else if (isInvertedHammer(candle, atr)) {
        result.type = PatternType::INVERTED_HAMMER;
        result.name = "Inverted Hammer";
        result.direction = "BULLISH";
        result.confidence = 0.75;
        result.description = "Posibil reversal bullish - umbră de sus lungă";
    }
    else if (isShootingStar(candle, atr)) {
        result.type = PatternType::SHOOTING_STAR;
        result.name = "Shooting Star";
        result.direction = "BEARISH";
        result.confidence = 0.8;
        result.description = "Reversal bearish - umbră de sus lungă, corp jos";
    }
    else if (isDoji(candle, atr)) {
        result.type = PatternType::DOJI;
        result.name = "Doji";
        result.direction = "NEUTRAL";
        result.confidence = 0.7;
        result.description = "Indecisie - corp mic, umbre egale";
    }
    else if (isSpinningTop(candle, atr)) {
        result.type = PatternType::SPINNING_TOP;
        result.name = "Spinning Top";
        result.direction = "NEUTRAL";
        result.confidence = 0.6;
        result.description = "Indecisie - corp mic, umbre lungi";
    }
    else if (isMarubozu(candle)) {
        if (candle.close > candle.open) {
            result.type = PatternType::MARUBOZU;
            result.name = "Bullish Marubozu";
            result.direction = "STRONG_BULLISH";
            result.confidence = 0.9;
            result.description = "Trend bullish puternic - corp complet fără umbre";
        } else {
            result.type = PatternType::MARUBOZU;
            result.name = "Bearish Marubozu";
            result.direction = "STRONG_BEARISH";
            result.confidence = 0.9;
            result.description = "Trend bearish puternic - corp complet fără umbre";
        }
    }

    return result;
}

PatternResult PatternRecognition::detectPattern(const QVector<OHLCV>& candles, int position) {
    PatternResult result;
    result.type = PatternType::NONE;
    result.confidence = 0.0;

    if (candles.size() < 2) return result;

    int pos = position >= 0 ? position : candles.size() - 1;

    if (pos < 1) return result;

    const OHLCV& prev = candles[pos - 1];
    const OHLCV& curr = candles[pos];
    double atr = TechnicalIndicators::calculateATR(candles, 14);

    if (isBullishEngulfing(prev, curr)) {
        result.type = PatternType::BULLISH_ENGULFING;
        result.name = "Bullish Engulfing";
        result.direction = "BULLISH";
        result.confidence = 0.85;
        result.description = "Corp bullish acoperă corpul bearish anterior";
    }
    else if (isBearishEngulfing(prev, curr)) {
        result.type = PatternType::BEARISH_ENGULFING;
        result.name = "Bearish Engulfing";
        result.direction = "BEARISH";
        result.confidence = 0.85;
        result.description = "Corp bearish acoperă corpul bullish anterior";
    }
    else if (isPiercingLine(prev, curr)) {
        result.type = PatternType::PIERCING_LINE;
        result.name = "Piercing Line";
        result.direction = "BULLISH";
        result.confidence = 0.8;
        result.description = "Gap down dar închide peste mijlocul corpului anterior";
    }
    else if (isDarkCloudCover(prev, curr)) {
        result.type = PatternType::DARK_CLOUD_COVER;
        result.name = "Dark Cloud Cover";
        result.direction = "BEARISH";
        result.confidence = 0.8;
        result.description = "Gap up dar închide sub mijlocul corpului anterior";
    }

    if (candles.size() >= 3) {
        if (isMorningStar(candles)) {
            result.type = PatternType::MORNING_STAR;
            result.name = "Morning Star";
            result.direction = "BULLISH";
            result.confidence = 0.9;
            result.description = "Pattern reversare bullish în 3 lumânări";
        }
        else if (isEveningStar(candles)) {
            result.type = PatternType::EVENING_STAR;
            result.name = "Evening Star";
            result.direction = "BEARISH";
            result.confidence = 0.9;
            result.description = "Pattern reversare bearish în 3 lumânări";
        }
    }

    if (result.type == PatternType::NONE) {
        return analyzeSingleCandle(curr, atr);
    }

    return result;
}

QVector<PatternResult> PatternRecognition::analyzeRecentPatterns(const QVector<OHLCV>& candles, int count) {
    QVector<PatternResult> patterns;

    int start = qMax(0, (int)candles.size() - count);

    for (int i = start; i < (int)candles.size(); ++i) {
        QVector<OHLCV> subset;
        for (int j = 0; j <= i; ++j) {
            subset.append(candles[j]);
        }

        PatternResult result = detectPattern(candles, i);
        if (result.type != PatternType::NONE) {
            patterns.append(result);
        }
    }

    return patterns;
}

MultiCandlePattern PatternRecognition::detectMultiCandlePattern(const QVector<OHLCV>& candles) {
    MultiCandlePattern result;
    result.name = "None";
    result.direction = "NEUTRAL";
    result.confidence = 0.0;
    result.required_candles = 0;

    if (candles.size() < 3) return result;

    int bullish_count = 0, bearish_count = 0;

    for (int i = qMax(0, (int)candles.size() - 3); i < (int)candles.size(); ++i) {
        if (candles[i].close > candles[i].open) bullish_count++;
        else bearish_count++;
    }

    if (bullish_count >= 2) {
        result.name = "Three White Soldiers";
        result.direction = "STRONG_BULLISH";
        result.confidence = 0.85;
        result.description = "3 lumânări bullish consecutive cu corpuri mari";
        result.required_candles = 3;
    }
    else if (bearish_count >= 2) {
        result.name = "Three Black Crows";
        result.direction = "STRONG_BEARISH";
        result.confidence = 0.85;
        result.description = "3 lumânări bearish consecutive cu corpuri mari";
        result.required_candles = 3;
    }

    return result;
}

QString PatternRecognition::patternToString(PatternType type) {
    switch (type) {
        case PatternType::HAMMER: return "Hammer";
        case PatternType::INVERTED_HAMMER: return "Inverted Hammer";
        case PatternType::SHOOTING_STAR: return "Shooting Star";
        case PatternType::HANGING_MAN: return "Hanging Man";
        case PatternType::BULLISH_ENGULFING: return "Bullish Engulfing";
        case PatternType::BEARISH_ENGULFING: return "Bearish Engulfing";
        case PatternType::MORNING_STAR: return "Morning Star";
        case PatternType::EVENING_STAR: return "Evening Star";
        case PatternType::DOJI: return "Doji";
        case PatternType::DRAGONFLY_DOJI: return "Dragonfly Doji";
        case PatternType::GRAVESTONE_DOJI: return "Gravestone Doji";
        case PatternType::PIERCING_LINE: return "Piercing Line";
        case PatternType::DARK_CLOUD_COVER: return "Dark Cloud Cover";
        case PatternType::THREE_WHITE_SOLDIERS: return "Three White Soldiers";
        case PatternType::THREE_BLACK_CROWS: return "Three Black Crows";
        case PatternType::MARUBOZU: return "Marubozu";
        case PatternType::SPINNING_TOP: return "Spinning Top";
        default: return "Unknown";
    }
}

QString PatternRecognition::directionToString(const QString& direction) {
    if (direction.contains("BULLISH")) return "🟢 BULLISH";
    if (direction.contains("BEARISH")) return "🔴 BEARISH";
    return "⚪ NEUTRAL";
}

}