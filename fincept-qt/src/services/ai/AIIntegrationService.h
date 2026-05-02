#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QMap>
#include <QJsonObject>
#include <QJsonArray>
#include <QNetworkAccessManager>
#include <QNetworkReply>

namespace fincept::services::ai {

enum class LLMProvider {
    OPENAI,
    ANTHROPIC,
    GOOGLE_GEMINI,
    LOCAL_LLM,
    OLLAMA
};

struct AIAnalysisRequest {
    QString symbol;
    QString timeframe;
    QString market_data_summary;
    QString technical_indicators;
    QString patterns;
    QString current_signal;
    double confidence;
    double price;
    double target;
    double stop_loss;
};

struct AIAnalysisResponse {
    QString analysis;
    QString recommendation;
    double adjusted_confidence;
    QString risk_assessment;
    QStringList confirmations;
    QStringList warnings;
    double adjusted_target;
    double adjusted_stop_loss;
    QString reasoning;
    QJsonObject metadata;
};

struct AITradingInsight {
    QString type;
    QString content;
    double confidence_impact;
    QString source;
};

class AIIntegrationService : public QObject {
    Q_OBJECT
public:
    static AIIntegrationService& instance();

    void initialize(LLMProvider provider = LLMProvider::OPENAI);

    void configureProvider(LLMProvider provider, const QString& api_key, const QString& base_url = "");

    void analyzeMarket(const AIAnalysisRequest& request,
                      std::function<void(const AIAnalysisResponse&)> callback);

    void enhanceSignal(const QString& symbol,
                      const QJsonObject& technical_analysis,
                      std::function<void(const AIAnalysisResponse&)> callback);

    void generateTradingStrategy(const QString& symbol,
                                 const QString& market_context,
                                 std::function<void(const QString&)> callback);

    void analyzeNewsSentiment(const QStringList& news_headlines,
                             std::function<void(const QJsonObject&)> callback);

    void predictPriceMovement(const QString& symbol,
                              const QVector<double>& historical_prices,
                              int horizon_days,
                              std::function<void(const QJsonObject&)> callback);

    QString getProviderName() const;
    bool isConfigured() const { return m_configured; }

    void setSystemPrompt(const QString& prompt);
    QString getSystemPrompt() const { return m_system_prompt; }

signals:
    void analysisCompleted(AIAnalysisResponse response);
    void errorOccurred(QString error);
    void rateLimitWarning();

private:
    explicit AIIntegrationService(QObject* parent = nullptr);
    ~AIIntegrationService() = default;

    static AIIntegrationService* s_instance;

    LLMProvider m_provider;
    QString m_api_key;
    QString m_base_url;
    bool m_configured;
    QString m_system_prompt;

    QNetworkAccessManager* m_network_manager;

    void sendRequest(const QString& endpoint, const QJsonObject& payload,
                    std::function<void(const QJsonObject&)> callback);

    QString buildAnalysisPrompt(const AIAnalysisRequest& request);
    QString buildStrategyPrompt(const QString& symbol, const QString& context);
    QString buildPredictionPrompt(const QString& symbol,
                                   const QVector<double>& prices,
                                   int horizon);

    AIAnalysisResponse parseAnalysisResponse(const QJsonObject& json);

    QString formatTechnicalDataForAI(const QJsonObject& indicators);
    QString formatPatternsForAI(const QJsonArray& patterns);
};

class SignalAIEnhancer : public QObject {
    Q_OBJECT
public:
    static SignalAIEnhancer& instance();

    void initialize(AIIntegrationService* ai_service);

    void enhanceWithAI(const QString& symbol,
                      const QJsonObject& technical_analysis,
                      const QJsonObject& advanced_indicators,
                      std::function<void(QJsonObject& enhanced_signal)> callback);

    void compareMultipleTimeframes(const QJsonObject& mtf_analysis,
                                   std::function<void(const QString&)> callback);

    void getAlternativeSignals(const QString& symbol,
                              const QJsonObject& current_signal,
                              std::function<void(const QVector<QString>&)> callback);

    void validateWithHistoricalData(const QString& symbol,
                                    const QVector<QJsonObject>& historical_signals,
                                    std::function<void(const QJsonObject& validation_result)> callback);

signals:
    void signalEnhanced(QJsonObject enhanced_signal);
    void alternativeSignalsGenerated(QVector<QString> signals);

private:
    explicit SignalAIEnhancer(QObject* parent = nullptr);
    ~SignalAIEnhancer() = default;

    static SignalAIEnhancer* s_instance;

    AIIntegrationService* m_ai_service;

    double calculateAIBoost(double base_confidence, const AIAnalysisResponse& ai_response);
    QString generateEnhancementSummary(const AIAnalysisResponse& response);
};

}