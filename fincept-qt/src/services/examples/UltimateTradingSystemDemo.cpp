#include <QCoreApplication>
#include <QDebug>
#include <QTimer>
#include <QCommandLineParser>

#include "../technical_analysis/TechnicalIndicators.h"
#include "../technical_analysis/AdvancedIndicators.h"
#include "../technical_analysis/PatternRecognition.h"
#include "../technical_analysis/SignalGenerator.h"
#include "../technical_analysis/BacktestEngine.h"
#include "../technical_analysis/AdvancedFusionEngine.h"

#include "../binance/BinanceDataFetcher.h"
#include "../notifications/TelegramTradingNotifier.h"

using namespace fincept::services;
using namespace fincept::services::ta;
using namespace fincept::services::binance;
using namespace fincept::services::notifications;

class UltimateTradingSystem : public QObject {
    Q_OBJECT
public:
    UltimateTradingSystem(QObject* parent = nullptr)
        : QObject(parent)
        , m_binance_fetcher(nullptr)
        , m_engine(nullptr) {

        initializeSystem();
    }

    void initializeSystem() {
        qDebug() << "\n╔══════════════════════════════════════════════════════════════════╗";
        qDebug() << "║     🚀 ULTIMATE TRADING SYSTEM - MAXIMUM PERFORMANCE MODE 🚀    ║";
        qDebug() << "╚══════════════════════════════════════════════════════════════════╝\n";

        SignalConfig signal_config;
        signal_config.rsi_oversold = 30.0;
        signal_config.rsi_overbought = 70.0;
        signal_config.rsi_extreme_oversold = 20.0;
        signal_config.rsi_extreme_overbought = 80.0;
        signal_config.min_confidence = 0.65;
        signal_config.enable_momentum = true;
        signal_config.enable_mean_reversion = true;
        signal_config.enable_trend_following = true;
        signal_config.enable_breakout = true;
        signal_config.enable_patterns = true;
        signal_config.lookback_period = 50;

        BacktestConfig backtest_config;
        backtest_config.initial_capital = 10000.0;
        backtest_config.position_size_percent = 10.0;
        backtest_config.commission_percent = 0.1;
        backtest_config.use_stop_loss = true;
        backtest_config.stop_loss_percent = 2.0;
        backtest_config.use_take_profit = true;
        backtest_config.take_profit_percent = 4.0;

        TelegramConfig telegram_config;
        telegram_config.bot_token = qEnvironmentVariable("TELEGRAM_BOT_TOKEN", "");
        telegram_config.chat_id = qEnvironmentVariable("TELEGRAM_CHAT_ID", "");
        telegram_config.enable_signals = !telegram_config.bot_token.isEmpty();
        telegram_config.min_confidence_threshold = 0.75;

        m_engine = &AdvancedFusionEngine::instance();
        m_engine->initialize(signal_config, backtest_config, telegram_config);
        m_engine->setConfidenceThreshold(0.70);

        m_binance_fetcher = new BinanceDataFetcher(this);

        qDebug() << "✓ All systems initialized successfully!\n";
    }

public slots:
    void analyzeSymbol(const QString& symbol) {
        QString binance_symbol = BinanceDataFetcher::formatSymbol(symbol);

        qDebug() << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━";
        qDebug() << "Fetching data for" << binance_symbol << "from Binance...";

        m_binance_fetcher->fetchKlines(binance_symbol, "1h", 100,
            this, SLOT(onKlinesReceived(QString, QVector<ta::OHLCV>)));
    }

    void onKlinesReceived(const QString& symbol, QVector<ta::OHLCV> candles) {
        if (candles.size() < 50) {
            qDebug() << "⚠️ Insufficient data received";
            return;
        }

        QString display_symbol = "BTCUSDT";
        qDebug() << "✓ Received" << candles.size() << "candles - Starting advanced analysis...";

        AdvancedSignal signal = m_engine->analyzeSymbol(display_symbol, candles);

        qDebug() << "\n" << m_engine->generateTradingPlan(signal);

        if (signal.overall_confidence >= 0.70 && signal.refined_signal != ta::SignalType::NEUTRAL) {
            qDebug() << "\n🎯 HIGH CONFIDENCE SIGNAL DETECTED!";
            qDebug() << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━";
            qDebug() << "Signal Type:" << ta::SignalGenerator::signalTypeToString(signal.refined_signal);
            qDebug() << "Confidence:" << signal.overall_confidence * 100 << "%";
            qDebug() << "Market Regime:" << signal.market_regime;
            qDebug() << "Expected Value:" << signal.expected_value * 100 << "%";
            qDebug() << "Risk Assessment:" << signal.risk_assessment;
            qDebug() << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━";

            QJsonObject report = m_engine->generateComprehensiveReport(signal);
            qDebug() << "\n📊 Comprehensive Report:";
            qDebug() << "  Technical Score:" << report["score_breakdown"].toObject()["technical"].toDouble();
            qDebug() << "  Pattern Score:" << report["score_breakdown"].toObject()["pattern"].toDouble();
            qDebug() << "  Structure Score:" << report["score_breakdown"].toObject()["structure"].toDouble();
            qDebug() << "  Momentum Score:" << report["score_breakdown"].toObject()["momentum"].toDouble();
            qDebug() << "  Divergence Score:" << report["score_breakdown"].toObject()["divergence"].toDouble();
        }
    }

    void runMarketScan() {
        qDebug() << "\n╔══════════════════════════════════════════════════════════════════╗";
        qDebug() << "║                    🔍 COMPREHENSIVE MARKET SCAN                  ║";
        qDebug() << "╚══════════════════════════════════════════════════════════════════╝\n";

        QStringList symbols = {"BTCUSDT", "ETHUSDT", "BNBUSDT", "SOLUSDT", "XRPUSDT",
                              "ADAUSDT", "DOGEUSDT", "AVAXUSDT", "DOTUSDT", "MATICUSDT"};

        for (const QString& symbol : symbols) {
            QString binance_symbol = BinanceDataFetcher::formatSymbol(symbol);
            m_binance_fetcher->fetchKlines(binance_symbol, "1h", 100,
                this, SLOT(onScanKlinesReceived(QVector<ta::OHLCV>)));
        }
    }

    void onScanKlinesReceived(QVector<ta::OHLCV> candles) {
        static int received = 0;
        received++;

        if (candles.size() >= 50) {
            AdvancedSignal signal = m_engine->analyzeSymbol("SCAN", candles);

            if (signal.overall_confidence >= 0.65 && signal.refined_signal != ta::SignalType::NEUTRAL) {
                QString emoji = ta::SignalGenerator::signalToEmoji(signal.refined_signal);
                QString type_str = ta::SignalGenerator::signalTypeToString(signal.refined_signal);

                qDebug() << emoji << "Signal:" << type_str
                         << "| Conf:" << signal.overall_confidence * 100 << "%"
                         << "| Regime:" << signal.market_regime
                         << "| EV:" << signal.expected_value * 100 << "%";
            }
        }

        if (received >= 10) {
            qDebug() << "\n✓ Market scan complete - analyzing opportunities...";
            received = 0;
        }
    }

    void runBacktest() {
        qDebug() << "\n╔══════════════════════════════════════════════════════════════════╗";
        qDebug() << "║                    📊 ADVANCED BACKTEST                          ║";
        qDebug() << "╚══════════════════════════════════════════════════════════════════╝\n";

        QVector<ta::OHLCV> historical_data;

        double base_price = 40000.0;
        for (int i = 0; i < 365; ++i) {
            ta::OHLCV candle;
            candle.timestamp = QDateTime::currentDateTime().addDays(-365 + i).toMSecsSinceEpoch();

            double trend = sin(i * 0.02) * 2000;
            double noise = ((qrand() % 1000) - 500) / 100.0;
            double volatility = 500.0 + (qrand() % 500);

            double open = base_price + trend + noise;
            double movement = ((qrand() % 1000) - 400) / 1000.0 * volatility;

            candle.open = open;
            candle.high = open + qAbs(movement) + ((qrand() % 200) / 100.0 * volatility / 2);
            candle.low = open - qAbs(movement) - ((qrand() % 200) / 100.0 * volatility / 2);
            candle.close = open + movement;
            candle.volume = 1000.0 + (qrand() % 10000);

            if (candle.high < candle.close) candle.high = candle.close;
            if (candle.low > candle.close) candle.low = candle.close;

            base_price = candle.close;
            historical_data.append(candle);
        }

        ta::BacktestResult result = m_engine->runAdvancedBacktest("BTCUSDT", historical_data);

        qDebug() << "\n📈 RESULTS:";
        qDebug() << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━";
        qDebug() << "Initial Capital: $" << result.initial_capital;
        qDebug() << "Final Capital: $" << result.final_capital;
        qDebug() << "Total Return: " << (result.total_return_percent >= 0 ? "🟢" : "🔴")
                 << result.total_return_percent << "%";
        qDebug() << "Total Trades:" << result.total_trades;
        qDebug() << "Win Rate:" << result.win_rate << "%";
        qDebug() << "Profit Factor:" << result.profit_factor;
        qDebug() << "Max Drawdown:" << result.max_drawdown << "%";
        qDebug() << "Sharpe Ratio:" << result.sharpe_ratio;
        qDebug() << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━";
    }

    void runDemoWithAllIndicators() {
        qDebug() << "\n╔══════════════════════════════════════════════════════════════════╗";
        qDebug() << "║              📊 FULL INDICATOR ANALYSIS DEMO                    ║";
        qDebug() << "╚══════════════════════════════════════════════════════════════════╝\n";

        QVector<ta::OHLCV> demo_data;

        double price = 40000.0;
        for (int i = 0; i < 200; ++i) {
            ta::OHLCV candle;
            candle.timestamp = QDateTime::currentDateTime().addDays(-200 + i).toMSecsSinceEpoch();

            double change = ((qrand() % 2000) - 1000) / 100.0;
            price += change;

            candle.open = price;
            candle.high = price + ((qrand() % 500) / 100.0);
            candle.low = price - ((qrand() % 500) / 100.0);
            candle.close = price + ((qrand() % 1000) - 500) / 100.0;
            candle.volume = 1000.0 + (qrand() % 5000);

            demo_data.append(candle);
        }

        qDebug() << "\n📈 CALCULATING ADVANCED INDICATORS...\n";

        IndicatorSet indicators = TechnicalIndicators::calculateAll(demo_data);
        qDebug() << "RSI (14):" << indicators.rsi;
        qDebug() << "MACD:" << indicators.macd << "| Signal:" << indicators.macd_signal << "| Hist:" << indicators.macd_histogram;
        qDebug() << "EMA 9:" << indicators.ema_9 << "| EMA 21:" << indicators.ema_21 << "| EMA 50:" << indicators.ema_50;
        qDebug() << "Bollinger: Upper" << indicators.bollinger_upper << "| Middle" << indicators.bollinger_middle << "| Lower" << indicators.bollinger_lower;
        qDebug() << "Stochastic: %K" << indicators.stoch_k << "| %D" << indicators.stoch_d;
        qDebug() << "ATR:" << indicators.atr << "| ADX:" << indicators.adx;
        qDebug() << "CCI:" << indicators.cci << "| Williams %R:" << indicators.willr;
        qDebug() << "MFI:" << indicators.mfi << "| OBV:" << indicators.obv;
        qDebug() << "Volatility:" << indicators.volatility << "%";

        IchimokuCloud ichimoku = AdvancedIndicators::calculateIchimoku(demo_data);
        qDebug() << "\n🌧️ ICHIMOKU CLOUD:";
        qDebug() << "Tenkan-sen:" << ichimoku.tenkan_sen;
        qDebug() << "Kijun-sen:" << ichimoku.kijun_sen;
        qDebug() << "Senkou Span A:" << ichimoku.senkou_span_a;
        qDebug() << "Senkou Span B:" << ichimoku.senkou_span_b;
        qDebug() << "Trend:" << ichimoku.trend_direction << "| Strength:" << ichimoku.cloud_strength;

        SupertrendResult supertrend = AdvancedIndicators::calculateSupertrend(demo_data);
        qDebug() << "\n🎯 SUPERTREND:";
        qDebug() << "Upper Band:" << supertrend.upper_band;
        qDebug() << "Lower Band:" << supertrend.lower_band;
        qDebug() << "Trend:" << (supertrend.is_uptrend ? "UPTREND" : "DOWNTREND");

        VWAPResult vwap = AdvancedIndicators::calculateVWAP(demo_data);
        qDebug() << "\n📊 VWAP:";
        qDebug() << "VWAP:" << vwap.vwap;
        qDebug() << "Upper Band:" << vwap.upper_band;
        qDebug() << "Lower Band:" << vwap.lower_band;

        PivotPoint pivot = AdvancedIndicators::calculatePivotPoints(demo_data);
        qDebug() << "\n📐 PIVOT POINTS:";
        qDebug() << "Pivot:" << pivot.pivot;
        qDebug() << "R1:" << pivot.r1 << "| R2:" << pivot.r2 << "| R3:" << pivot.r3;
        qDebug() << "S1:" << pivot.s1 << "| S2:" << pivot.s2 << "| S3:" << pivot.s3;

        QVector<double> closes;
        for (const auto& c : demo_data) closes.append(c.close);

        MarketStructure structure = AdvancedIndicators::detectMarketStructure(demo_data, closes, 20);
        qDebug() << "\n🏗️ MARKET STRUCTURE:";
        qDebug() << "Type:" << structure.structure_type;
        qDebug() << "BOS:" << (structure.is_bos ? "Yes" : "No");
        qDebug() << "Confirmation:" << structure.confirmation_level;

        QVector<double> rsi_series = TechnicalIndicators::calculateRSISeries(closes, 14);
        DivergenceResult divergence = AdvancedIndicators::detectRSIDivergence(closes, rsi_series);
        qDebug() << "\n🔄 DIVERGENCE:";
        qDebug() << "Bullish:" << (divergence.bullish_divergence ? "Yes" : "No");
        qDebug() << "Bearish:" << (divergence.bearish_divergence ? "Yes" : "No");
        qDebug() << "Strength:" << divergence.strength;

        qDebug() << "\n✓ Full indicator analysis complete!";
    }

private:
    BinanceDataFetcher* m_binance_fetcher;
    AdvancedFusionEngine* m_engine;
};

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);
    app.setApplicationName("Fincept Ultimate Trading System");
    app.setApplicationVersion("2.0.0");

    QCommandLineParser parser;
    parser.addHelpOption();
    parser.addOption(QCommandLineOption("demo", "Run full system demo with all indicators"));
    parser.addOption(QCommandLineOption("scan", "Scan market for opportunities"));
    parser.addOption(QCommandLineOption("backtest", "Run advanced backtest"));
    parser.addOption(QCommandLineOption("symbol", "Analyze specific symbol", "symbol", "BTCUSDT"));

    parser.process(app);

    UltimateTradingSystem system;

    if (parser.isSet("demo")) {
        system.runDemoWithAllIndicators();
    }
    else if (parser.isSet("scan")) {
        system.runMarketScan();
    }
    else if (parser.isSet("backtest")) {
        system.runBacktest();
    }
    else {
        QString symbol = parser.value("symbol");
        system.analyzeSymbol(symbol);
    }

    qDebug() << "\n╔══════════════════════════════════════════════════════════════════╗";
    qDebug() << "║         🎯 SYSTEM READY - Use options above to run              ║";
    qDebug() << "╚══════════════════════════════════════════════════════════════════╝\n";

    return app.exec();
}

#include "UltimateTradingSystemDemo.moc"

int main_wrapper(int argc, char* argv[]);

int main(int argc, char* argv[]) {
    return main_wrapper(argc, argv);
}