#pragma once

#include "SignalGenerator.h"
#include <QObject>
#include <QVector>
#include <QJsonObject>

namespace fincept::services::ta {

struct BacktestResult {
    double initial_capital;
    double final_capital;
    double total_return;
    double total_return_percent;
    int total_trades;
    int winning_trades;
    int losing_trades;
    double win_rate;
    double avg_win;
    double avg_loss;
    double max_drawdown;
    double sharpe_ratio;
    double profit_factor;
    QVector<double> equity_curve;
    QVector<QJsonObject> trades;
};

struct BacktestConfig {
    double initial_capital = 10000.0;
    double position_size_percent = 10.0;
    double commission_percent = 0.1;
    double slippage_percent = 0.05;
    bool use_stop_loss = true;
    double stop_loss_percent = 2.0;
    bool use_take_profit = true;
    double take_profit_percent = 4.0;
    int max_positions = 1;
    bool allow_short = false;
};

class BacktestEngine : public QObject {
    Q_OBJECT
public:
    explicit BacktestEngine(QObject* parent = nullptr);
    explicit BacktestEngine(const BacktestConfig& config, QObject* parent = nullptr);

    void setConfig(const BacktestConfig& config) { m_config = config; }
    BacktestConfig getConfig() const { return m_config; }

    BacktestResult runBacktest(const QString& symbol,
                                const QVector<OHLCV>& historical_data,
                                SignalGenerator* signal_generator,
                                const QString& start_date = "",
                                const QString& end_date = "");

    QVector<BacktestResult> runMultiSymbolBacktest(
        const QMap<QString, QVector<OHLCV>>& symbol_data,
        SignalGenerator* signal_generator);

    void optimizeParameters(const QString& symbol,
                           const QVector<OHLCV>& data,
                           SignalGenerator* generator);

    QJsonObject resultsToJson(const BacktestResult& result);

private:
    BacktestConfig m_config;

    struct Position {
        QString symbol;
        QString entry_date;
        double entry_price;
        double quantity;
        bool is_long;
        double stop_loss;
        double take_profit;
    };

    Position open_position;
    bool has_position() const { return open_position.quantity > 0; }

    double calculatePositionSize(double capital, double price);
    double applyCommission(double amount);
    double applySlippage(double price, bool is_buy);

    void executeBuy(const QString& date, double price, double capital, QJsonObject& trade);
    void executeSell(const QString& date, double price, QJsonObject& trade);

    double calculateMaxDrawdown(const QVector<double>& equity);
    double calculateSharpeRatio(const QVector<double>& equity);
    double calculateProfitFactor(const QVector<QJsonObject>& trades);
};

}