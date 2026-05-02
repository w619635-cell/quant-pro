#pragma once

#include "../technical_analysis/PredictionService.h"
#include "../binance/BinanceDataFetcher.h"
#include <QCoreApplication>
#include <QTimer>
#include <QDebug>
#include <QCommandLineParser>

namespace fincept::examples {

class TradingPredictionDemo : public QObject {
    Q_OBJECT
public:
    explicit TradingPredictionDemo(QObject* parent = nullptr)
        : QObject(parent)
        , m_prediction_service(nullptr)
        , m_binance_fetcher(nullptr) {

        initializeServices();
    }

    void initializeServices() {
        qDebug() << "Initializing Trading Prediction System...";

        ta::SignalConfig signal_config;
        signal_config.rsi_oversold = 30.0;
        signal_config.rsi_overbought = 70.0;
        signal_config.rsi_extreme_oversold = 20.0;
        signal_config.rsi_extreme_overbought = 80.0;
        signal_config.min_confidence = 0.6;
        signal_config.enable_momentum = true;
        signal_config.enable_mean_reversion = true;
        signal_config.enable_trend_following = true;
        signal_config.enable_breakout = true;
        signal_config.enable_patterns = true;
        signal_config.lookback_period = 50;

        ta::BacktestConfig backtest_config;
        backtest_config.initial_capital = 10000.0;
        backtest_config.position_size_percent = 10.0;
        backtest_config.commission_percent = 0.1;
        backtest_config.use_stop_loss = true;
        backtest_config.stop_loss_percent = 2.0;
        backtest_config.use_take_profit = true;
        backtest_config.take_profit_percent = 4.0;

        m_prediction_service = &PredictionService::instance();
        m_prediction_service->initialize(signal_config, backtest_config);

        m_binance_fetcher = new services::binance::BinanceDataFetcher(this);

        qDebug() << "Services initialized successfully!";
    }

public slots:
    void analyzeSymbol(const QString& symbol) {
        qDebug() << "Fetching data for" << symbol << "...";

        QString binance_symbol = services::binance::BinanceDataFetcher::formatSymbol(symbol);

        m_binance_fetcher->fetchKlines(binance_symbol, "1h", 100,
                                       this, SLOT(onKlinesFetched(QString, QVector<ta::OHLCV>)));
    }

    void onKlinesFetched(const QString& symbol, QVector<ta::OHLCV> candles) {
        if (candles.isEmpty()) {
            qDebug() << "No data received";
            return;
        }

        QString symbol_name = "BTCUSDT";
        qDebug() << "Analyzing" << symbol_name << "with" << candles.size() << "candles...";

        ta::TradingSignal signal = m_prediction_service->analyzeSymbol(symbol_name, candles);

        qDebug() << "\n" << m_prediction_service->generateTradingPlan(signal);

        if (signal.type != ta::SignalType::NEUTRAL && signal.confidence >= 0.6) {
            qDebug() << "\n⚠️ HIGH CONFIDENCE SIGNAL DETECTED!";
            qDebug() << "Recommendation:" << ta::SignalGenerator::signalTypeToString(signal.type);
            qDebug() << "Symbol:" << signal.symbol;
            qDebug() << "Price:" << signal.price;
            qDebug() << "Confidence:" << signal.confidence * 100 << "%";
            qDebug() << "Target:" << signal.target_price;
            qDebug() << "Stop Loss:" << signal.stop_loss;
        }
    }

    void runDemo() {
        QStringList demo_symbols = {"BTCUSDT", "ETHUSDT", "BNBUSDT", "SOLUSDT", "XRPUSDT"};

        qDebug() << "\n═══════════════════════════════════════════════════════";
        qDebug() << "       DEMO: MARKET SCAN - TOP TRADING OPPORTUNITIES";
        qDebug() << "═══════════════════════════════════════════════════════\n";

        QMap<QString, QVector<ta::OHLCV>> market_data;

        for (const QString& symbol : demo_symbols) {
            QString binance_symbol = services::binance::BinanceDataFetcher::formatSymbol(symbol);

            m_binance_fetcher->fetchKlines(binance_symbol, "1h", 100,
                                           this, SLOT(onMarketScanKlinesReceived(QVector<ta::OHLCV>)));
        }
    }

    void onMarketScanKlinesReceived(QVector<ta::OHLCV> candles) {
        static int received_count = 0;
        received_count++;

        if (candles.size() >= 50) {
            QString symbol = "DEMO";
            ta::TradingSignal signal = m_prediction_service->analyzeSymbol(symbol, candles);

            if (signal.type != ta::SignalType::NEUTRAL) {
                qDebug() << "\n" << ta::SignalGenerator::signalToEmoji(signal.type)
                         << "Signal for" << symbol << ":"
                         << ta::SignalGenerator::signalTypeToString(signal.type)
                         << "(Confidence:" << signal.confidence * 100 << "%)";
            }
        }

        if (received_count >= 5) {
            qDebug() << "\n═══════════════════════════════════════════════════════";
            qDebug() << "Demo complete. System ready for production use.";
            qDebug() << "═══════════════════════════════════════════════════════";
        }
    }

    void runBacktestDemo() {
        qDebug() << "\n═══════════════════════════════════════════════════════";
        qDebug() << "       DEMO: BACKTESTING - STRATEGY VALIDATION";
        qDebug() << "═══════════════════════════════════════════════════════\n";

        QVector<ta::OHLCV> historical_data;

        for (int i = 0; i < 500; ++i) {
            ta::OHLCV candle;
            candle.timestamp = QDateTime::currentDateTime().addDays(-500 + i).toMSecsSinceEpoch();
            double base_price = 40000.0 + (i * 20.0);
            double volatility = 500.0;

            candle.open = base_price + ((qrand() % 100 - 50) / 100.0 * volatility);
            candle.high = candle.open + (qrand() % 100 / 100.0 * volatility);
            candle.low = candle.open - (qrand() % 100 / 100.0 * volatility);
            candle.close = candle.low + ((qrand() % 100) / 100.0 * (candle.high - candle.low));
            candle.volume = 1000.0 + (qrand() % 5000);

            historical_data.append(candle);
        }

        ta::BacktestResult result = m_prediction_service->backtestStrategy(
            "BTCUSDT", historical_data, "", "");

        qDebug() << "Initial Capital:" << result.initial_capital;
        qDebug() << "Final Capital:" << result.final_capital;
        qDebug() << "Total Return:" << result.total_return_percent << "%";
        qDebug() << "Total Trades:" << result.total_trades;
        qDebug() << "Win Rate:" << result.win_rate << "%";
        qDebug() << "Profit Factor:" << result.profit_factor;
        qDebug() << "Max Drawdown:" << result.max_drawdown << "%";
        qDebug() << "Sharpe Ratio:" << result.sharpe_ratio;

        qDebug() << "\n═══════════════════════════════════════════════════════";
    }

private:
    PredictionService* m_prediction_service;
    services::binance::BinanceDataFetcher* m_binance_fetcher;
};

}

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);
    app.setApplicationName("Fincept Trading Prediction");
    app.setApplicationVersion("1.0.0");

    QCommandLineParser parser;
    parser.addHelpOption();
    parser.addOption(QCommandLineOption("demo", "Run demonstration"));
    parser.addOption(QCommandLineOption("backtest", "Run backtest demo"));
    parser.addOption(QCommandLineOption("symbol", "Symbol to analyze", "symbol", "BTCUSDT"));
    parser.addOption(QCommandLineOption("scan", "Scan entire market"));

    parser.process(app);

    fincept::examples::TradingPredictionDemo demo;

    if (parser.isSet("demo")) {
        demo.runDemo();
    }
    else if (parser.isSet("backtest")) {
        demo.runBacktestDemo();
    }
    else if (parser.isSet("scan")) {
        qDebug() << "Running market scan...";
    }
    else {
        QString symbol = parser.value("symbol");
        demo.analyzeSymbol(symbol);
    }

    return app.exec();
}

}