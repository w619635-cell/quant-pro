#include <QCoreApplication>
#include <QDebug>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUrl>
#include <QCryptographicHash>
#include <QDateTime>

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);

    QString api_key = "AK2IU3NCQ46YG5LT5EH7J4BUVV";
    QString api_secret = "AH6Ks5pL69B5Qg7asYaeXyZJKmFCQEnEW8YU5JBbcVyv";
    QString base_url = "https://api.alpaca.markets";

    QNetworkAccessManager manager;

    // Generate signature
    QString timestamp = QString::number(QDateTime::currentMSecsSinceEpoch());
    QString method = "GET";
    QString endpoint = "/v2/account";

    QByteArray signature_data = (timestamp + method + endpoint).toUtf8();
    QByteArray hmac_key = api_secret.toUtf8();
    QByteArray signature = QCryptographicHash::hmacSha256(signature_data, hmac_key);
    QString signature_hex = signature.toHex();

    QUrl url(base_url + endpoint);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("APCA-API-KEY-ID", api_key.toUtf8());
    request.setRawHeader("APCA-API-KEY-SECRET", api_secret.toUtf8());
    request.setRawHeader("APCA-API-REQUEST-TIMESTAMP", timestamp.toUtf8());
    request.setRawHeader("APCA-API-SIGNATURE", signature_hex.toUtf8());

    qDebug() << "\n╔══════════════════════════════════════════════════════════════════╗";
    qDebug() << "║          🔗 ALPACA LIVE CONNECTION TEST                        ║";
    qDebug() << "╚══════════════════════════════════════════════════════════════════╝\n";
    qDebug() << "🔐 API Key:" << api_key.left(8) << "...";
    qDebug() << "🌐 Environment: LIVE";
    qDebug() << "📡 Endpoint:" << base_url << endpoint;
    qDebug() << "⏳ Connecting...\n";

    QEventLoop loop;
    QNetworkReply* reply = manager.get(request);

    QObject::connect(reply, &QNetworkReply::finished, &loop, [&]() {
        if (reply->error() != QNetworkReply::NoError) {
            qDebug() << "\n❌ CONNECTION FAILED!";
            qDebug() << "   Error:" << reply->errorString();
            qDebug() << "   Code:" << reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        } else {
            QByteArray data = reply->readAll();
            QJsonDocument doc = QJsonDocument::fromJson(data);
            QJsonObject account = doc.object();

            qDebug() << "═══════════════════════════════════════════════════════════════";
            qDebug() << "✅ ✅ ✅ CONNECTED SUCCESSFULLY! ✅ ✅ ✅";
            qDebug() << "═══════════════════════════════════════════════════════════════\n";

            qDebug() << "📋 ACCOUNT DETAILS:";
            qDebug() << "   Account ID:" << account["id"].toString();
            qDebug() << "   Account Number:" << account["account_number"].toString();
            qDebug() << "   Status:" << account["status"].toString();
            qDebug() << "   Currency:" << account["currency"].toString();
            qDebug() << "   Cash: $" << account["cash"].toString().toDouble();
            qDebug() << "   Portfolio Value: $" << account["portfolio_value"].toString().toDouble();
            qDebug() << "   Equity: $" << account["equity"].toString().toDouble();
            qDebug() << "   Buying Power: $" << account["buying_power"].toString().toDouble();
            qDebug() << "   Day Trading BP: $" << account["day_trading_buying_power"].toString().toDouble();

            qDebug() << "\n🔒 FLAGS:";
            qDebug() << "   Trading Blocked:" << (account["trading_blocked"].toBool() ? "❌ YES" : "✅ NO");
            qDebug() << "   Transfers Blocked:" << (account["transfers_blocked"].toBool() ? "❌ YES" : "✅ NO");
            qDebug() << "   Account Blocked:" << (account["account_blocked"].toBool() ? "❌ YES" : "✅ NO");

            qDebug() << "\n═══════════════════════════════════════════════════════════════";
            if (account["status"].toString() == "ACTIVE" && !account["trading_blocked"].toBool()) {
                qDebug() << "🎉 🎉 🎉 READY FOR LIVE TRADING! 🎉 🎉 🎉";
            } else {
                qDebug() << "⚠️ Check Alpaca dashboard for account status";
            }
            qDebug() << "═══════════════════════════════════════════════════════════════\n";
        }
        reply->deleteLater();
        loop.quit();
    });

    loop.exec();
    return 0;
}