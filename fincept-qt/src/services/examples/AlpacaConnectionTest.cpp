#include <QCoreApplication>
#include <QDebug>
#include "../services/alpaca/AlpacaService.h"
#include "../services/UnifiedTradingSystem.h"

using namespace fincept::services;
using namespace fincept::services::alpaca;

class AlpacaConnectionTester : public QObject {
    Q_OBJECT
public:
    AlpacaConnectionTester(QObject* parent = nullptr)
        : QObject(parent)
        , m_market_data(AlpacaEnvironment::LIVE, this)
        , m_trading(AlpacaEnvironment::LIVE, this) {

        QString api_key = "AK2IU3NCQ46YG5LT5EH7J4BUVV";
        QString api_secret = "AH6Ks5pL69B5Qg7asYaeXyZJKmFCQEnEW8YU5JBbcVyv";

        qDebug() << "\n╔══════════════════════════════════════════════════════════════════╗";
        qDebug() << "║          🔗 ALPACA LIVE CONNECTION TEST                        ║";
        qDebug() << "╚══════════════════════════════════════════════════════════════════╝\n";

        m_market_data.configure(api_key, api_secret);
        m_trading.configure(api_key, api_secret);

        qDebug() << "Environment: LIVE";
        qDebug() << "API Key:" << api_key.left(8) << "...";
        qDebug() << "Status: Configuring...\n";

        testAccountConnection();
    }

    void testAccountConnection() {
        qDebug() << "📡 Testing Account Connection...\n";

        m_trading.getAccount([this](const AlpacaAccount& account) {
            qDebug() << "═══════════════════════════════════════════════════════════════";
            qDebug() << "✅ ACCOUNT CONNECTED SUCCESSFULLY!";
            qDebug() << "═══════════════════════════════════════════════════════════════\n";

            qDebug() << "📋 Account Details:";
            qDebug() << "   Status:" << account.status;
            qDebug() << "   Account Number:" << account.account_number;
            qDebug() << "   Cash: $" << account.cash;
            qDebug() << "   Portfolio Value: $" << account.portfolio_value;
            qDebug() << "   Equity: $" << account.equity;
            qDebug() << "   Buying Power: $" << account.buying_power;
            qDebug() << "   Day Trading BP: $" << account.day_trading_buying_power;
            qDebug() << "   Multiplier: " << account.multiplier << "x";

            qDebug() << "\n🔒 Account Flags:";
            qDebug() << "   Trading Blocked:" << (account.trading_blocked ? "❌ YES" : "✅ NO");
            qDebug() << "   Transfers Blocked:" << (account.transfers_blocked ? "❌ YES" : "✅ NO");
            qDebug() << "   Account Blocked:" << (account.account_blocked ? "❌ YES" : "✅ NO");
            qDebug() << "   Pattern Day Trader:" << (account.pattern_day_trader ? "⚠️ YES" : "✅ NO");

            qDebug() << "\n📅 Timestamps:";
            qDebug() << "   Created:" << account.created_at.toString("yyyy-MM-dd HH:mm:ss");
            qDebug() << "   Updated:" << account.updated_at.toString("yyyy-MM-dd HH:mm:ss");

            qDebug() << "\n═══════════════════════════════════════════════════════════════\n";

            if (account.status == "ACTIVE" && !account.trading_blocked) {
                qDebug() << "🎉 STATUS: READY FOR TRADING!";
                testPositions();
            } else {
                qDebug() << "⚠️ STATUS: NOT READY FOR TRADING";
                qDebug() << "   Please check your Alpaca dashboard";
            }

            qDebug() << "═══════════════════════════════════════════════════════════════\n";
        });
    }

    void testPositions() {
        qDebug() << "\n📊 Fetching Open Positions...\n";

        m_trading.getPositions([this](const QVector<AlpacaPosition>& positions) {
            if (positions.isEmpty()) {
                qDebug() << "   📭 No open positions";
            } else {
                qDebug() << "   📈 Open Positions:";
                for (const auto& pos : positions) {
                    qDebug() << "   • " << pos.symbol
                             << " | Qty: " << pos.quantity
                             << " | Entry: $" << pos.avg_entry_price
                             << " | Current: $" << pos.current_price
                             << " | P/L: $" << pos.unrealized_pl
                             << " (" << pos.unrealized_plpc * 100 << "%)";
                }
            }

            qDebug() << "\n💰 Fetching Recent Orders...\n";
            testOrders();
        });
    }

    void testOrders() {
        m_trading.getOrders("all", 10, [](const QVector<AlpacaOrder>& orders) {
            if (orders.isEmpty()) {
                qDebug() << "   📭 No recent orders";
            } else {
                qDebug() << "   📝 Recent Orders:";
                for (const auto& order : orders) {
                    qDebug() << "   • " << order.symbol
                             << " | " << (order.side == OrderSide::BUY ? "BUY" : "SELL")
                             << " | Qty: " << order.quantity
                             << " | Status: " << (order.status == OrderStatus::FILLED ? "FILLED" : "OTHER");
                }
            }

            qDebug() << "\n═══════════════════════════════════════════════════════════════";
            qDebug() << "🎯 CONNECTION TEST COMPLETE - ALPACA LIVE READY!";
            qDebug() << "═══════════════════════════════════════════════════════════════\n";
        });
    }

private:
    AlpacaMarketDataService m_market_data;
    AlpacaTradingService m_trading;
};

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);

    AlpacaConnectionTester tester;

    return app.exec();
}

#include "AlpacaConnectionTest.moc"
int main_wrapper(int argc, char* argv[]);

int main(int argc, char* argv[]) {
    return main_wrapper(argc, argv);
}