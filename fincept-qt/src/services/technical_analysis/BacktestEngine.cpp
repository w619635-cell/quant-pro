#include "BacktestEngine.h"
#include <algorithm>
#include <cmath>

namespace fincept::services::ta {

BacktestEngine::BacktestEngine(QObject* parent)
    : QObject(parent) {
    open_position = {"", "", 0.0, 0.0, false, 0.0, 0.0};
}

BacktestEngine::BacktestEngine(const BacktestConfig& config, QObject* parent)
    : QObject(parent), m_config(config) {
    open_position = {"", "", 0.0, 0.0, false, 0.0, 0.0};
}

double BacktestEngine::calculatePositionSize(double capital, double price) {
    double max_investment = capital * (m_config.position_size_percent / 100.0);
    return max_investment / price;
}

double BacktestEngine::applyCommission(double amount) {
    return amount * (1 - m_config.commission_percent / 100.0);
}

double BacktestEngine::applySlippage(double price, bool is_buy) {
    double slippage = price * (m_config.slippage_percent / 100.0);
    return is_buy ? price + slippage : price - slippage;
}

double BacktestEngine::calculateMaxDrawdown(const QVector<double>& equity) {
    if (equity.isEmpty()) return 0.0;

    double max_equity = equity[0];
    double max_drawdown = 0.0;

    for (double e : equity) {
        if (e > max_equity) max_equity = e;
        double drawdown = (max_equity - e) / max_equity * 100.0;
        if (drawdown > max_drawdown) max_drawdown = drawdown;
    }

    return max_drawdown;
}

double BacktestEngine::calculateSharpeRatio(const QVector<double>& equity) {
    if (equity.size() < 2) return 0.0;

    QVector<double> returns;
    for (int i = 1; i < equity.size(); ++i) {
        if (equity[i-1] != 0) {
            returns.append((equity[i] - equity[i-1]) / equity[i-1]);
        }
    }

    if (returns.isEmpty()) return 0.0;

    double mean_return = 0.0;
    for (double r : returns) mean_return += r;
    mean_return /= returns.size();

    double variance = 0.0;
    for (double r : returns) {
        variance += (r - mean_return) * (r - mean_return);
    }
    variance /= returns.size();

    double std_dev = sqrt(variance);
    if (std_dev == 0) return 0.0;

    double annual_return = mean_return * 252;
    double annual_std = std_dev * sqrt(252);

    return annual_std != 0 ? annual_return / annual_std : 0.0;
}

double BacktestEngine::calculateProfitFactor(const QVector<QJsonObject>& trades) {
    double total_profit = 0.0;
    double total_loss = 0.0;

    for (const QJsonObject& trade : trades) {
        double pnl = trade["pnl"].toDouble();
        if (pnl > 0) total_profit += pnl;
        else total_loss += qAbs(pnl);
    }

    return total_loss > 0 ? total_profit / total_loss : 0.0;
}

void BacktestEngine::executeBuy(const QString& date, double price, double capital, QJsonObject& trade) {
    double adjusted_price = applySlippage(price, true);
    double net_capital = applyCommission(capital);
    double shares = net_capital / adjusted_price;

    open_position.symbol = "";
    open_position.entry_date = date;
    open_position.entry_price = adjusted_price;
    open_position.quantity = shares;
    open_position.is_long = true;

    if (m_config.use_stop_loss) {
        open_position.stop_loss = adjusted_price * (1 - m_config.stop_loss_percent / 100.0);
    }
    if (m_config.use_take_profit) {
        open_position.take_profit = adjusted_price * (1 + m_config.take_profit_percent / 100.0);
    }

    trade["entry_date"] = date;
    trade["entry_price"] = adjusted_price;
    trade["quantity"] = shares;
    trade["type"] = "BUY";
}

void BacktestEngine::executeSell(const QString& date, double price, QJsonObject& trade) {
    if (!has_position()) return;

    double adjusted_price = applySlippage(price, false);
    double proceeds = adjusted_price * open_position.quantity;
    proceeds = applyCommission(proceeds);

    double pnl = 0.0;
    if (open_position.is_long) {
        pnl = (adjusted_price - open_position.entry_price) * open_position.quantity;
    } else {
        pnl = (open_position.entry_price - adjusted_price) * open_position.quantity;
    }

    trade["exit_date"] = date;
    trade["exit_price"] = adjusted_price;
    trade["pnl"] = pnl;
    trade["pnl_percent"] = open_position.entry_price > 0 ?
        (pnl / (open_position.entry_price * open_position.quantity)) * 100.0 : 0.0;
    trade["holding_days"] = 1;

    open_position.quantity = 0.0;
}

BacktestResult BacktestEngine::runBacktest(const QString& symbol,
                                            const QVector<OHLCV>& historical_data,
                                            SignalGenerator* signal_generator,
                                            const QString& start_date,
                                            const QString& end_date) {
    BacktestResult result;
    result.initial_capital = m_config.initial_capital;
    result.final_capital = m_config.initial_capital;
    result.total_trades = 0;
    result.winning_trades = 0;
    result.losing_trades = 0;
    result.equity_curve.append(m_config.initial_capital);

    QVector<QJsonObject> trades;

    int lookback = signal_generator->getConfig().lookback_period;

    for (int i = lookback; i < historical_data.size(); ++i) {
        QVector<OHLCV> slice;
        for (int j = 0; j <= i; ++j) {
            slice.append(historical_data[j]);
        }

        double current_price = historical_data[i].close;
        TradingSignal signal = signal_generator->generateCompositeSignal(symbol, slice, current_price);

        QString date = QString::number(historical_data[i].timestamp);

        if (has_position()) {
            double current_pnl = 0.0;
            if (open_position.is_long) {
                current_pnl = (current_price - open_position.entry_price) * open_position.quantity;
            } else {
                current_pnl = (open_position.entry_price - current_price) * open_position.quantity;
            }

            bool stop_triggered = m_config.use_stop_loss &&
                ((open_position.is_long && current_price < open_position.stop_loss) ||
                 (!open_position.is_long && current_price > open_position.stop_loss));

            bool tp_triggered = m_config.use_take_profit &&
                ((open_position.is_long && current_price > open_position.take_profit) ||
                 (!open_position.is_long && current_price < open_position.take_profit));

            if (stop_triggered || tp_triggered || signal.type == SignalType::SELL ||
                signal.type == SignalType::STRONG_SELL) {
                QJsonObject trade;
                executeSell(date, current_price, trade);
                trades.append(trade);

                result.final_capital += (open_position.is_long ?
                    (current_price - open_position.entry_price) :
                    (open_position.entry_price - current_price)) * open_position.quantity;
                result.total_trades++;

                result.equity_curve.append(result.final_capital);
                open_position.quantity = 0.0;
            }
        }

        if (!has_position() && (signal.type == SignalType::BUY || signal.type == SignalType::STRONG_BUY)) {
            QJsonObject trade;
            executeBuy(date, current_price, result.final_capital, trade);
        }
    }

    if (has_position() && !historical_data.isEmpty()) {
        double final_price = historical_data.last().close;
        QString date = QString::number(historical_data.last().timestamp);

        QJsonObject trade;
        executeSell(date, final_price, trade);
        trades.append(trade);

        result.final_capital += (open_position.is_long ?
            (final_price - open_position.entry_price) :
            (open_position.entry_price - final_price)) * open_position.quantity;
        result.total_trades++;

        result.equity_curve.append(result.final_capital);
    }

    result.total_return = result.final_capital - result.initial_capital;
    result.total_return_percent = (result.total_return / result.initial_capital) * 100.0;

    for (const QJsonObject& trade : trades) {
        double pnl = trade["pnl"].toDouble();
        if (pnl > 0) result.winning_trades++;
        else result.losing_trades++;
    }

    result.win_rate = result.total_trades > 0 ?
        (double)result.winning_trades / result.total_trades * 100.0 : 0.0;

    result.max_drawdown = calculateMaxDrawdown(result.equity_curve);
    result.sharpe_ratio = calculateSharpeRatio(result.equity_curve);
    result.profit_factor = calculateProfitFactor(trades);
    result.trades = trades;

    double total_profit = 0.0, total_loss = 0.0;
    for (const QJsonObject& trade : trades) {
        double pnl = trade["pnl"].toDouble();
        if (pnl > 0) total_profit += pnl;
        else total_loss += qAbs(pnl);
    }

    result.avg_win = result.winning_trades > 0 ? total_profit / result.winning_trades : 0.0;
    result.avg_loss = result.losing_trades > 0 ? total_loss / result.losing_trades : 0.0;

    return result;
}

QVector<BacktestResult> BacktestEngine::runMultiSymbolBacktest(
    const QMap<QString, QVector<OHLCV>>& symbol_data,
    SignalGenerator* signal_generator) {

    QVector<BacktestResult> results;

    for (auto it = symbol_data.constBegin(); it != symbol_data.constEnd(); ++it) {
        const QString& symbol = it.key();
        const QVector<OHLCV>& data = it.value();

        if (data.size() > 50) {
            BacktestResult result = runBacktest(symbol, data, signal_generator);
            results.append(result);
        }
    }

    std::sort(results.begin(), results.end(),
              [](const BacktestResult& a, const BacktestResult& b) {
                  return a.total_return_percent > b.total_return_percent;
              });

    return results;
}

QJsonObject BacktestEngine::resultsToJson(const BacktestResult& result) {
    QJsonObject obj;
    obj["initial_capital"] = result.initial_capital;
    obj["final_capital"] = result.final_capital;
    obj["total_return"] = result.total_return;
    obj["total_return_percent"] = result.total_return_percent;
    obj["total_trades"] = result.total_trades;
    obj["winning_trades"] = result.winning_trades;
    obj["losing_trades"] = result.losing_trades;
    obj["win_rate"] = result.win_rate;
    obj["avg_win"] = result.avg_win;
    obj["avg_loss"] = result.avg_loss;
    obj["max_drawdown"] = result.max_drawdown;
    obj["sharpe_ratio"] = result.sharpe_ratio;
    obj["profit_factor"] = result.profit_factor;

    return obj;
}

}