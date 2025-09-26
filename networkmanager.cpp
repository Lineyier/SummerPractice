#include "networkmanager.h"
#include "qcolor.h"
#include "qpoint.h"
#include <QHostAddress>
#include <QDebug>

NetworkManager::NetworkManager(QObject *parent)
    : QObject(parent),
    server(new QTcpServer(this)),
    clientSocket(nullptr)
{
    connect(server, &QTcpServer::newConnection, this, &NetworkManager::onNewConnection);

    // Логируем ошибки сервера
    connect(server, &QTcpServer::acceptError, this, [this](QAbstractSocket::SocketError err){
        qDebug() << "[Server Error]" << server->errorString();
        emit errorOccurred(server->errorString());
    });
}

NetworkManager::~NetworkManager() {
    for (auto c : clients) {
        c->disconnectFromHost();
        c->deleteLater();
    }
    if (clientSocket) {
        clientSocket->disconnectFromHost();
        clientSocket->deleteLater();
    }
}

bool NetworkManager::host(quint16 port) {
    if (!server->listen(QHostAddress::Any, port)) {
        qDebug() << "[Host] Failed to listen on port" << port << ":" << server->errorString();
        emit errorOccurred(server->errorString());
        return false;
    }
    qDebug() << "[Host] Listening on port" << port;
    emit hostingStarted(port);
    return true;
}

void NetworkManager::join(const QString &address, quint16 port) {
    if (clientSocket) {
        clientSocket->disconnectFromHost();
        clientSocket->deleteLater();
    }
    clientSocket = new QTcpSocket(this);

    connect(clientSocket, &QTcpSocket::readyRead, this, &NetworkManager::onReadyReadMouseMove);
    connect(clientSocket, &QTcpSocket::disconnected, this, &NetworkManager::onSocketDisconnected);
    connect(clientSocket, &QTcpSocket::connected, this, &NetworkManager::connected);
    connect(clientSocket, &QTcpSocket::errorOccurred, this, [this](QAbstractSocket::SocketError){
        qDebug() << "[Client Error]" << clientSocket->errorString();
        emit errorOccurred(clientSocket->errorString());
    });

    qDebug() << "[Client] Connecting to" << address << ":" << port;
    clientSocket->connectToHost(address, port);
}

void NetworkManager::sendMessage(const QString &msg) {
    QByteArray data = msg.toUtf8();

    if (clientSocket && clientSocket->state() == QAbstractSocket::ConnectedState) {
        qDebug() << "[Client] Sending:" << msg;
        clientSocket->write(data);
    }

    for (auto c : clients) {
        if (c->state() == QAbstractSocket::ConnectedState) {
            qDebug() << "[Server] Sending to client:" << msg;
            c->write(data);
        }
    }
}

void NetworkManager::sendMouseMove(const QColor& color, const QPoint &pos)
{
    QByteArray buffer;
    QDataStream out(&buffer, QIODevice::WriteOnly);
    out << color << pos;   // сериализация

    if (clientSocket && clientSocket->state() == QAbstractSocket::ConnectedState) {
        clientSocket->write(buffer);
    }

    for (auto c : clients) {
        if (c->state() == QAbstractSocket::ConnectedState) {
            c->write(buffer);
        }
    }
}

void NetworkManager::onNewConnection() {
    QTcpSocket *sock = server->nextPendingConnection();
    clients.append(sock);

    connect(sock, &QTcpSocket::readyRead, this, &NetworkManager::onReadyReadMouseMove);
    connect(sock, &QTcpSocket::disconnected, this, &NetworkManager::onSocketDisconnected);

    qDebug() << "[Server] New client connected from" << sock->peerAddress().toString() << ":" << sock->peerPort();
    emit connected();
}


void NetworkManager::onReadyReadMouseMove() {
    QTcpSocket *sock = qobject_cast<QTcpSocket*>(sender());
    if (!sock) return;
    QPoint pos;
    QColor color;
    QByteArray data = sock->readAll();
    QDataStream in(data);
    in >> color >> pos;

    emit messagePosColorReceived(color, pos);
}

void NetworkManager::onSocketDisconnected() {
    QTcpSocket *sock = qobject_cast<QTcpSocket*>(sender());
    if (!sock) return;

    clients.removeAll(sock);
    qDebug() << "[Socket] Disconnected:" << sock;
    sock->deleteLater();

    emit disconnected();
}
