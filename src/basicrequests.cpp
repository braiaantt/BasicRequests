#include "basicrequests.h"
#include <QUrl>
#include <QDir>

BasicRequests::BasicRequests(QObject *parent) :
    QObject(parent), networkManager(new QNetworkAccessManager(this)), autoDeleteReply(true)
{

}

//------ Requests ------

QNetworkReply* BasicRequests::post(const QString &route, const QByteArray &body, const QMap<QByteArray, QByteArray> &headers, int requestCode)
{
    if(hostName.isEmpty()){
        qWarning()<<"Host Name inexistent";
        return nullptr;
    }

    QNetworkRequest request = makeRequest(route, headers);

    QNetworkReply *reply = networkManager->post(request, body);
    reply->setProperty(BasicRequests::TagProperty, requestCode);
    connect(reply, &QNetworkReply::finished, this, &BasicRequests::requestFinished);

    return reply;
}

QNetworkReply* BasicRequests::postMultipart(const QString &route, QHttpMultiPart *multiPart, const QMap<QByteArray, QByteArray> &headers, int requestCode)
{
    if(hostName.isEmpty()){
        qWarning()<<"Host Name inexistent";
        return nullptr;
    }

    QNetworkRequest request = makeRequest(route, headers);
    QNetworkReply *reply = networkManager->post(request, multiPart);
    reply->setProperty(BasicRequests::TagProperty, requestCode);
    connect(reply, &QNetworkReply::finished, this, &BasicRequests::requestFinished);

    return reply;
}

QNetworkReply* BasicRequests::get(const QString &route, const QMap<QByteArray, QByteArray> &headers, int requestCode)
{
    if(hostName.isEmpty()){
        qWarning()<<"Host Name inexistent";
        return nullptr;
    }

    QNetworkRequest request = makeRequest(route, headers);

    QNetworkReply *reply = networkManager->get(request);
    reply->setProperty(BasicRequests::TagProperty, requestCode);
    connect(reply, &QNetworkReply::finished, this, &BasicRequests::requestFinished);

    return reply;
}

QNetworkReply* BasicRequests::put(const QString &route, const QByteArray &body, const QMap<QByteArray, QByteArray> &headers, int requestCode)
{
    if (hostName.isEmpty()) {
        qWarning() << "Host Name inexistent";
        return nullptr;
    }

    QNetworkRequest request = makeRequest(route, headers);

    QNetworkReply *reply = networkManager->put(request, body);
    reply->setProperty(BasicRequests::TagProperty, requestCode);
    connect(reply, &QNetworkReply::finished, this, &BasicRequests::requestFinished);

    return reply;
}

QNetworkReply* BasicRequests::deleteResource(const QString &route, const QMap<QByteArray, QByteArray> &headers, int requestCode)
{
    if(hostName.isEmpty()){
        qWarning()<<"Host Name inexistent";
        return nullptr;
    }

    QNetworkRequest request = makeRequest(route, headers);
    QNetworkReply *reply = networkManager->deleteResource(request);
    reply->setProperty(BasicRequests::TagProperty, requestCode);
    connect(reply, &QNetworkReply::finished, this, &BasicRequests::requestFinished);

    return reply;
}

//------ Requests Slots ------

void BasicRequests::requestFinished(){

    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());

    if(reply->error() == QNetworkReply::NoError){
        emit requestSuccess(reply);
    } else {
        emit requestError(reply);
    }

    if(autoDeleteReply){
        reply->deleteLater();
    }

}

//------ Helpers ------

QNetworkRequest BasicRequests::makeRequest(const QString &route, const QMap<QByteArray, QByteArray> &headers){

    QNetworkRequest request(makeUrl(route));

    //set headers to request
    for (auto it = headers.begin(); it != headers.end(); ++it) {
        request.setRawHeader(it.key(), it.value());
    }

    return request;

}

QUrl BasicRequests::makeUrl(const QString &route)
{
    QString urlStr = hostName;

    if(route.startsWith('/'))
        urlStr += route;
    else
        urlStr += '/' + route;

    return QUrl::fromUserInput(urlStr);
}

//------ Setters ------

void BasicRequests::setHostName(const QString &_hostName){
    hostName = _hostName;

    if(hostName.endsWith('/')) hostName.removeLast();
}

void BasicRequests::setNetworkAccessManager(QNetworkAccessManager *_networkManager){
    networkManager = _networkManager;
}

void BasicRequests::setAutoDeleteReply(bool flag){
    autoDeleteReply = flag;
}

//------ Getters ------

const QString& BasicRequests::getHostName() const {
    return hostName;
}

QNetworkAccessManager* BasicRequests::getNetworkAccessManager() const {
    return networkManager;
}

bool BasicRequests::getAutoDeleteReply() const {
    return autoDeleteReply;
}
