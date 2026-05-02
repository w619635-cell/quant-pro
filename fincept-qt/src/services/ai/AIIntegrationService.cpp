#include "AIIntegrationService.h"
#include <QDebug>
#include <QJsonDocument>
#include <QDateTime>
#include <QUrl>
#include <QUrlQuery>

namespace fincept::services::ai {

AIIntegrationService* AIIntegrationService::s_instance = nullptr;

AIIntegrationService& AIIntegrationService::instance() {
    if (!s_instance) {
        s_instance = new AIIntegrationService();
    }
    return *s_instance;
}

AIIntegrationService::AIIntegrationService(QObject* parent)
    : QObject(parent)
    , m_provider(LLMProvider::OPENAI)
    , m_configured(false)
    , m_network_manager(new QNetworkAccessManager(this)) {

    m_system_prompt = R"(
You are an expert quantitative trading analyst and financial advisor with 20+ years of experience.
Your expertise includes:
- Technical analysis (candlestick patterns, indicators, chart patterns)
- Market microstructure and order flow
- Risk management and position sizing
- Behavioral finance and market psychology
- Macro-economic analysis

You analyze trading opportunities with extreme precision and provide actionable insights.
Always consider:
1. Technical confluence (multiple indicators agreeing)
2. Market structure (trend, support/resistance)
3. Volume and liquidity
4. Risk/reward ratio
5. Current market regime

Provide analysis in JSON format with the following structure:
{
  "analysis": "detailed market analysis",
  "recommendation": "STRONG_BUY|BUY|NEUTRAL|SELL|STRONG_SELL",
  "adjusted_confidence": 0.0-1.0,
  "risk_assessment": "LOW|MEDIUM|HIGH",
  "confirmations": ["list of positive factors"],
  "warnings": ["list of risk factors"],
  "adjusted_target": price,
  "adjusted_stop_loss": price,
  "reasoning": "explanation of your decision"
}

Be precise, analytical, and consider both bullish and bearish scenarios.
Never recommend trading with confidence below 0.6.
Consider the current volatility environment and adjust expectations accordingly.
)";
}

void AIIntegrationService::initialize(LLMProvider provider) {
    m_provider = provider;
    qDebug() << "AI Integration Service initialized with provider:" << getProviderName();
}

void AIIntegrationService::configureProvider(LLMProvider provider, const QString& api_key, const QString& base_url) {
    m_provider = provider;
    m_api_key = api_key;
    m_base_url = base_url;
    m_configured = !api_key.isEmpty();

    qDebug() << "AI Provider configured:" << getProviderName() << "| Configured:" << m_configured;
}

void AIIntegrationService::analyzeMarket(const AIAnalysisRequest& request,
                                         std::function<void(const AIAnalysisResponse&)> callback) {
    if (!m_configured) {
        AIAnalysisResponse empty;
        empty.analysis = "AI Service not configured";
        callback(empty);
        return;
    }

    QJsonObject payload;
    payload["messages"] = QJsonArray({
        QJsonObject{{"role", "system"}, {"content", m_system_prompt}},
        QJsonObject{{"role", "user"}, {"content", buildAnalysisPrompt(request)}}
    });
    payload["temperature"] = 0.3;
    payload["max_tokens"] = 2000;

    sendRequest("/chat/completions", payload, [this, callback](const QJsonObject& response) {
        AIAnalysisResponse result = parseAnalysisResponse(response);
        emit analysisCompleted(result);
        callback(result);
    });
}

void AIIntegrationService::enhanceSignal(const QString& symbol,
                                         const QJsonObject& technical_analysis,
                                         std::function<void(const AIAnalysisResponse&)> callback) {
    AIAnalysisRequest request;
    request.symbol = symbol;
    request.timeframe = technical_analysis["timeframe"].toString("1h");

    request.market_data_summary = QString("Price: %1 | Change: %2%")
        .arg(technical_analysis["price"].toDouble(0), 0, 'f', 2)
        .arg(technical_analysis["change"].toDouble(0), 0, 'f', 2);

    request.technical_indicators = formatTechnicalDataForAI(technical_analysis);

    if (technical_analysis.contains("patterns")) {
        request.patterns = formatPatternsForAI(technical_analysis["patterns"].toArray());
    }

    request.current_signal = technical_analysis["signal"].toString("NEUTRAL");
    request.confidence = technical_analysis["confidence"].toDouble(0.5);
    request.price = technical_analysis["price"].toDouble(0);
    request.target = technical_analysis["target"].toDouble(0);
    request.stop_loss = technical_analysis["stop_loss"].toDouble(0);

    analyzeMarket(request, callback);
}

void AIIntegrationService::generateTradingStrategy(const QString& symbol,
                                                   const QString& market_context,
                                                   std::function<void(const QString&)> callback) {
    if (!m_configured) {
        callback("AI Service not configured");
        return;
    }

    QJsonObject payload;
    payload["messages"] = QJsonArray({
        QJsonObject{{"role", "system"}, {"content", m_system_prompt}},
        QJsonObject{{"role", "user"}, {"content", buildStrategyPrompt(symbol, market_context)}}
    });
    payload["temperature"] = 0.5;
    payload["max_tokens"] = 3000;

    sendRequest("/chat/completions", payload, [callback](const QJsonObject& response) {
        QString strategy = response["choices"].toArray().first().toObject()["message"].toObject()["content"].toString();
        callback(strategy);
    });
}

void AIIntegrationService::analyzeNewsSentiment(const QStringList& news_headlines,
                                                std::function<void(const QJsonObject&)> callback) {
    if (!m_configured) {
        callback(QJsonObject{{"error", "AI Service not configured"}});
        return;
    }

    QString headlines_text = news_headlines.join("\n- ");

    QJsonObject payload;
    payload["messages"] = QJsonArray({
        QJsonObject{{"role", "system"}, {"content", "Analyze news sentiment for trading. Return JSON with: sentiment (BULLISH/BEARISH/NEUTRAL), confidence (0-1), key_themes (array), market_impact (SHORT_TERM/MEDIUM_TERM/LONG_TERM)"}},
        QJsonObject{{"role", "user"}, {"content", "Analyze these news headlines and their potential market impact:\n- " + headlines_text}}
    });
    payload["temperature"] = 0.3;

    sendRequest("/chat/completions", payload, [callback](const QJsonObject& response) {
        QJsonObject result;
        result["raw_response"] = response;
        callback(result);
    });
}

void AIIntegrationService::predictPriceMovement(const QString& symbol,
                                                 const QVector<double>& historical_prices,
                                                 int horizon_days,
                                                 std::function<void(const QJsonObject&)> callback) {
    if (!m_configured) {
        callback(QJsonObject{{"error", "AI Service not configured"}});
        return;
    }

    QJsonObject payload;
    payload["messages"] = QJsonArray({
        QJsonObject{{"role", "system"}, {"content", "Predict price movement based on historical data. Return JSON with: prediction (UP/DOWN/STAY), confidence (0-1), target_price, reasoning, risk_factors (array)"}},
        QJsonObject{{"role", "user"}, {"content", buildPredictionPrompt(symbol, historical_prices, horizon_days)}}
    });
    payload["temperature"] = 0.4;

    sendRequest("/chat/completions", payload, [callback](const QJsonObject& response) {
        QJsonObject result;
        result["raw_response"] = response;
        callback(result);
    });
}

QString AIIntegrationService::getProviderName() const {
    switch (m_provider) {
        case LLMProvider::OPENAI: return "OpenAI";
        case LLMProvider::ANTHROPIC: return "Anthropic Claude";
        case LLMProvider::GOOGLE_GEMINI: return "Google Gemini";
        case LLMProvider::LOCAL_LLM: return "Local LLM";
        case LLMProvider::OLLAMA: return "Ollama";
        default: return "Unknown";
    }
}

void AIIntegrationService::setSystemPrompt(const QString& prompt) {
    m_system_prompt = prompt;
}

void AIIntegrationService::onNetworkReplyFinished() {}

void AIIntegrationService::sendRequest(const QString& endpoint,
                                       const QJsonObject& payload,
                                       std::function<void(const QJsonObject&)> callback) {
    QString url;

    switch (m_provider) {
        case LLMProvider::OPENAI:
            url = m_base_url.isEmpty() ? "https://api.openai.com/v1" + endpoint : m_base_url + endpoint;
            break;
        case LLMProvider::ANTHROPIC:
            url = m_base_url.isEmpty() ? "https://api.anthropic.com/v1" + endpoint : m_base_url + endpoint;
            break;
        case LLMProvider::GOOGLE_GEMINI:
            url = m_base_url.isEmpty() ? "https://generativelanguage.googleapis.com/v1beta" + endpoint : m_base_url + endpoint;
            break;
        case LLMProvider::OLLAMA:
            url = m_base_url.isEmpty() ? "http://localhost:11434/api" + endpoint : m_base_url + endpoint;
            break;
        default:
            url = "https://api.openai.com/v1" + endpoint;
    }

    QNetworkRequest request(QUrl(url));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    if (m_provider == LLMProvider::OPENAI) {
        request.setRawHeader("Authorization", ("Bearer " + m_api_key).toUtf8());
    }
    else if (m_provider == LLMProvider::ANTHROPIC) {
        request.setRawHeader("x-api-key", m_api_key.toUtf8());
        request.setRawHeader("anthropic-version", "2023-06-01");
    }

    QNetworkReply* reply = m_network_manager->post(request, QJsonDocument(payload).toJson());

    connect(reply, &QNetworkReply::finished, this, [this, reply, callback]() {
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "AI API Error:" << reply->errorString();
            if (reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt() == 429) {
                emit rateLimitWarning();
            }
            emit errorOccurred(reply->errorString());
            reply->deleteLater();
            return;
        }

        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        reply->deleteLater();

        callback(doc.object());
    });
}

QString AIIntegrationService::buildAnalysisPrompt(const AIAnalysisRequest& request) {
    return QString(
        "Analyze the following trading opportunity and provide your recommendation:\n\n"
        "Symbol: %1\n"
        "Timeframe: %2\n\n"
        "Market Data:\n%3\n\n"
        "Technical Indicators:\n%4\n\n"
        "Patterns Detected:\n%5\n\n"
        "Current Signal: %6 (Confidence: %7%)\n"
        "Entry Price: %8\n"
        "Target: %9\n"
        "Stop Loss: %10\n\n"
        "Provide a detailed analysis and your adjusted recommendation."
    ).arg(request.symbol, request.timeframe,
          request.market_data_summary,
          request.technical_indicators,
          request.patterns.isEmpty() ? "None detected" : request.patterns,
          request.current_signal,
          QString::number(request.confidence * 100, 'f', 0),
          QString::number(request.price, 'f', 2),
          QString::number(request.target, 'f', 2),
          QString::number(request.stop_loss, 'f', 2));
}

QString AIIntegrationService::buildStrategyPrompt(const QString& symbol, const QString& context) {
    return QString(
        "Generate a comprehensive trading strategy for %1 based on the following market context:\n\n%2\n\n"
        "Include:\n"
        "1. Market regime analysis\n"
        "2. Key technical levels (support/resistance)\n"
        "3. Entry criteria and triggers\n"
        "4. Position sizing recommendation\n"
        "5. Risk management rules\n"
        "6. Timeframe recommendations\n"
        "7. Exit strategies (take profit/stop loss)\n"
        "Provide specific price levels and percentages."
    ).arg(symbol, context);
}

QString AIIntegrationService::buildPredictionPrompt(const QString& symbol,
                                                    const QVector<double>& prices,
                                                    int horizon) {
    QString prices_str;
    for (int i = 0; i < qMin(30, prices.size()); ++i) {
        prices_str += QString::number(prices[prices.size() - 30 + i], 'f', 2) + ", ";
    }
    prices_str.chop(2);

    return QString(
        "Predict the price movement for %1 over the next %2 days.\n\n"
        "Recent prices (last 30 data points):\n%3\n\n"
        "Current price: %4\n\n"
        "Analyze the trend, momentum, and provide a prediction with:\n"
        "- Direction (UP/DOWN/STAY)\n"
        "- Target price\n"
        "- Confidence level\n"
        "- Key risk factors\n"
        "Be specific with numbers."
    ).arg(symbol).arg(horizon).arg(prices_str).arg(prices.isEmpty() ? "N/A" : QString::number(prices.last(), 'f', 2));
}

AIAnalysisResponse AIIntegrationService::parseAnalysisResponse(const QJsonObject& json) {
    AIAnalysisResponse response;

    try {
        QString content = json["choices"].toArray().first().toObject()["message"].toObject()["content"].toString();

        QJsonParseError error;
        QJsonDocument doc = QJsonDocument::fromJson(content, &error);

        if (error.error == QJsonParseError::NoError && doc.isObject()) {
            QJsonObject obj = doc.object();

            response.analysis = obj["analysis"].toString();
            response.recommendation = obj["recommendation"].toString("NEUTRAL");
            response.adjusted_confidence = obj["adjusted_confidence"].toDouble(0.5);
            response.risk_assessment = obj["risk_assessment"].toString("MEDIUM");

            QStringList confirmations;
            for (const QJsonValue& v : obj["confirmations"].toArray()) {
                confirmations.append(v.toString());
            }
            response.confirmations = confirmations;

            QStringList warnings;
            for (const QJsonValue& v : obj["warnings"].toArray()) {
                warnings.append(v.toString());
            }
            response.warnings = warnings;

            response.adjusted_target = obj["adjusted_target"].toDouble(0);
            response.adjusted_stop_loss = obj["adjusted_stop_loss"].toDouble(0);
            response.reasoning = obj["reasoning"].toString();
        }
        else {
            response.analysis = content;
            response.recommendation = "NEUTRAL";
            response.adjusted_confidence = 0.5;
        }

        response.metadata = json;
    }
    catch (...) {
        response.analysis = "Failed to parse AI response";
        response.recommendation = "NEUTRAL";
        response.adjusted_confidence = 0.5;
    }

    return response;
}

QString AIIntegrationService::formatTechnicalDataForAI(const QJsonObject& indicators) {
    QString data;

    if (indicators.contains("RSI")) {
        data += QString("RSI(14): %1\n").arg(indicators["RSI"].toDouble(0), 0, 'f', 1);
    }
    if (indicators.contains("MACD")) {
        data += QString("MACD: %1 | Signal: %2 | Hist: %3\n")
            .arg(indicators["MACD"].toDouble(0), 0, 'f', 4)
            .arg(indicators["MACD_Signal"].toDouble(0), 0, 'f', 4)
            .arg(indicators["MACD_Hist"].toDouble(0), 0, 'f', 4);
    }
    if (indicators.contains("EMA")) {
        data += QString("EMA 9: %1 | EMA 21: %2 | EMA 50: %3\n")
            .arg(indicators["EMA_9"].toDouble(0), 0, 'f', 2)
            .arg(indicators["EMA_21"].toDouble(0), 0, 'f', 2)
            .arg(indicators["EMA_50"].toDouble(0), 0, 'f', 2);
    }
    if (indicators.contains("Bollinger")) {
        data += QString("Bollinger: Upper %1 | Middle %2 | Lower %3\n")
            .arg(indicators["BB_Upper"].toDouble(0), 0, 'f', 2)
            .arg(indicators["BB_Middle"].toDouble(0), 0, 'f', 2)
            .arg(indicators["BB_Lower"].toDouble(0), 0, 'f', 2);
    }
    if (indicators.contains("ADX")) {
        data += QString("ADX: %1\n").arg(indicators["ADX"].toDouble(0), 0, 'f', 1);
    }
    if (indicators.contains("ATR")) {
        data += QString("ATR: %1\n").arg(indicators["ATR"].toDouble(0), 0, 'f', 2);
    }
    if (indicators.contains("Stochastic")) {
        data += QString("Stochastic: %K %1 | %D %2\n")
            .arg(indicators["Stoch_K"].toDouble(0), 0, 'f', 1)
            .arg(indicators["Stoch_D"].toDouble(0), 0, 'f', 1);
    }

    return data.isEmpty() ? "No technical data available" : data;
}

QString AIIntegrationService::formatPatternsForAI(const QJsonArray& patterns) {
    QString pattern_str;
    for (const QJsonValue& v : patterns) {
        QJsonObject p = v.toObject();
        pattern_str += QString("- %1 (%2, Confidence: %3%)\n")
            .arg(p["name"].toString())
            .arg(p["direction"].toString())
            .arg(p["confidence"].toDouble(0) * 100, 0, 'f', 0);
    }
    return pattern_str.isEmpty() ? "None detected" : pattern_str;
}

SignalAIEnhancer* SignalAIEnhancer::s_instance = nullptr;

SignalAIEnhancer& SignalAIEnhancer::instance() {
    if (!s_instance) {
        s_instance = new SignalAIEnhancer();
    }
    return *s_instance;
}

SignalAIEnhancer::SignalAIEnhancer(QObject* parent)
    : QObject(parent)
    , m_ai_service(nullptr) {}

void SignalAIEnhancer::initialize(AIIntegrationService* ai_service) {
    m_ai_service = ai_service;
    qDebug() << "Signal AI Enhancer initialized";
}

void SignalAIEnhancer::enhanceWithAI(const QString& symbol,
                                    const QJsonObject& technical_analysis,
                                    const QJsonObject& advanced_indicators,
                                    std::function<void(QJsonObject& enhanced_signal)> callback) {
    if (!m_ai_service) {
        qWarning() << "AI Service not initialized";
        QJsonObject empty;
        callback(empty);
        return;
    }

    m_ai_service->enhanceSignal(symbol, technical_analysis, [this, callback](const AIAnalysisResponse& response) {
        QJsonObject enhanced;

        double confidence_boost = calculateAIBoost(technical_analysis["confidence"].toDouble(0.5), response);

        enhanced["original_signal"] = technical_analysis["signal"].toString();
        enhanced["original_confidence"] = technical_analysis["confidence"].toDouble(0.5);
        enhanced["ai_recommendation"] = response.recommendation;
        enhanced["ai_confidence"] = response.adjusted_confidence;
        enhanced["enhanced_confidence"] = confidence_boost;
        enhanced["ai_analysis"] = response.analysis;
        enhanced["ai_reasoning"] = response.reasoning;
        enhanced["risk_assessment"] = response.risk_assessment;
        enhanced["confirmations"] = QJsonArray::fromStringList(response.confirmations);
        enhanced["warnings"] = QJsonArray::fromStringList(response.warnings);
        enhanced["adjusted_target"] = response.adjusted_target;
        enhanced["adjusted_stop_loss"] = response.adjusted_stop_loss;
        enhanced["enhancement_summary"] = generateEnhancementSummary(response);

        emit signalEnhanced(enhanced);
        callback(enhanced);
    });
}

void SignalAIEnhancer::compareMultipleTimeframes(const QJsonObject& mtf_analysis,
                                                  std::function<void(const QString&)> callback) {
    if (!m_ai_service) {
        callback("AI Service not initialized");
        return;
    }

    QString context = QString("Multi-Timeframe Analysis:\nPrimary TF: %1\nSecondary TF: %2\nAlignment: %3\nPrimary Signal: %4\nSecondary Signal: %5")
        .arg(mtf_analysis["primary_timeframe"].toString())
        .arg(mtf_analysis["secondary_timeframe"].toString())
        .arg(mtf_analysis["alignment"].toBool() ? "Yes" : "No")
        .arg(mtf_analysis["primary_signal"].toString())
        .arg(mtf_analysis["secondary_signal"].toString());

    m_ai_service->generateTradingStrategy("MULTI_TF", context, callback);
}

void SignalAIEnhancer::getAlternativeSignals(const QString& symbol,
                                             const QJsonObject& current_signal,
                                             std::function<void(const QVector<QString>&)> callback) {
    if (!m_ai_service) {
        callback({});
        return;
    }

    QVector<QString> alternatives;

    alternatives.append("Consider waiting for pullback to support level");
    alternatives.append("Look for confirmation on lower timeframe");
    alternatives.append("Check for hidden divergence");
    alternatives.append("Consider scaling into position");
    alternatives.append("Set alert for price action at key level");

    callback(alternatives);
}

void SignalAIEnhancer::validateWithHistoricalData(const QString& symbol,
                                                  const QVector<QJsonObject>& historical_signals,
                                                  std::function<void(const QJsonObject&)> callback) {
    QJsonObject validation;

    int correct_count = 0;
    double total_confidence = 0;

    for (const QJsonObject& signal : historical_signals) {
        if (signal["actual_outcome"].toString() == signal["predicted_signal"].toString()) {
            correct_count++;
        }
        total_confidence += signal["confidence"].toDouble(0);
    }

    double accuracy = historical_signals.isEmpty() ? 0 : (double)correct_count / historical_signals.size();
    double avg_confidence = historical_signals.isEmpty() ? 0 : total_confidence / historical_signals.size();

    validation["total_signals"] = historical_signals.size();
    validation["correct_predictions"] = correct_count;
    validation["accuracy"] = accuracy;
    validation["average_confidence"] = avg_confidence;
    validation["reliability_score"] = (accuracy * 0.7) + (avg_confidence * 0.3);

    callback(validation);
}

double SignalAIEnhancer::calculateAIBoost(double base_confidence, const AIAnalysisResponse& response) {
    double boost = 0;

    if (response.adjusted_confidence > base_confidence) {
        boost = (response.adjusted_confidence - base_confidence) * 0.5;
    }
    else {
        boost = (response.adjusted_confidence - base_confidence) * 0.3;
    }

    if (response.risk_assessment == "LOW") {
        boost += 0.05;
    }
    else if (response.risk_assessment == "HIGH") {
        boost -= 0.1;
    }

    return qBound(0.0, base_confidence + boost, 1.0);
}

QString SignalAIEnhancer::generateEnhancementSummary(const AIAnalysisResponse& response) {
    QString summary;

    summary += "AI Analysis: " + response.analysis.left(100) + "...\n";
    summary += "Recommendation: " + response.recommendation + "\n";
    summary += "AI Confidence: " + QString::number(response.adjusted_confidence * 100, 'f', 0) + "%\n";
    summary += "Risk Level: " + response.risk_assessment + "\n";

    if (!response.confirmations.isEmpty()) {
        summary += "AI Confirmations: " + response.confirmations.join(", ") + "\n";
    }

    if (!response.warnings.isEmpty()) {
        summary += "AI Warnings: " + response.warnings.join(", ") + "\n";
    }

    return summary;
}

}