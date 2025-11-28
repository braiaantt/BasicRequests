#ifndef BASICREQUESTS_H
#define BASICREQUESTS_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QString>
#include <QMap>
#include <QByteArray>
#include <QHttpMultiPart>

class BasicRequests : public QObject
{
    Q_OBJECT

public:
    explicit BasicRequests(QObject *parent = nullptr);

    //consts
    static constexpr const char* TagProperty = "tagProperty";

    //Requests
    QNetworkReply *post(const QString &route, const QByteArray &body, const QMap<QByteArray, QByteArray> &headers = {}, int requestCode = -1);
    QNetworkReply *postMultipart(const QString &route, QHttpMultiPart *multiPart, const QMap<QByteArray, QByteArray> &headers = {}, int requestCode = -1);
    QNetworkReply *get(const QString &route, const QMap<QByteArray, QByteArray> &headers = {}, int requestCode = -1);
    QNetworkReply *put(const QString &route, const QByteArray &body, const QMap<QByteArray, QByteArray> &headers = {}, int requestCode = -1);
    QNetworkReply *deleteResource(const QString &route, const QMap<QByteArray, QByteArray> &headers = {}, int requestCode = -1);

    //setters
    void setHostName(const QString &hostName);
    void setNetworkAccessManager(QNetworkAccessManager *networkManager);
    void setAutoDeleteReply(bool flag);

    //getters
    const QString& getHostName() const;
    QNetworkAccessManager* getNetworkAccessManager() const;
    bool getAutoDeleteReply() const;

signals:
    void requestError(QNetworkReply *reply);
    void requestSuccess(QNetworkReply *reply);

private slots:
    //Requests slots
    void requestFinished();

private:
    QNetworkAccessManager *networkManager;
    QString hostName;

    //Flags
    bool autoDeleteReply;

    //Utils
    QNetworkRequest makeRequest(const QString &route, const QMap<QByteArray, QByteArray> &headers);
    QUrl makeUrl(const QString &route);

};

#endif // BASICREQUESTS_H
