#ifndef BASICREQUESTS_H
#define BASICREQUESTS_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QString>
#include <QMap>
#include <QByteArray>

struct Headers{
    QMap<QByteArray, QByteArray> headers;
};

class BasicRequests : public QObject
{
    Q_OBJECT

public:
    explicit BasicRequests(QObject *parent = nullptr);

    //Requests
    QNetworkReply *post(const QString &route, const QByteArray &body, const Headers &headers = {}, int requestCode = -1);
    QNetworkReply *get(const QString &route, const Headers &headers = {}, int requestCode = -1);

    //setters
    void setHostName(const QString &hostName);
    void setNetworkAccessManager(QNetworkAccessManager *networkManager);

    //getters
    const QString& getHostName() const;
    QNetworkAccessManager* getNetworkAccessManager() const;

signals:
    void requestError(QNetworkReply *reply);
    void requestSuccess(QNetworkReply *reply);

private slots:
    //Requests slots
    void requestFinished();

private:
    QNetworkAccessManager *networkManager;
    QString hostName;

    //Utils
    QNetworkRequest makeRequest(const QString &route, const Headers &headers);
    QUrl makeUrl(const QString &route);

};

#endif // BASICREQUESTS_H
