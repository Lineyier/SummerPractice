#pragma once
#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QList>

class NetworkManager : public QObject {
    Q_OBJECT
public:
    explicit NetworkManager(QObject *parent = nullptr);
    ~NetworkManager();

    // Host a game on given port
    bool host(quint16 port);

    // Join a host at address:port
    void join(const QString &address, quint16 port);

    // Send a text message to connected peer(s)
    void sendMessage(const QString &msg);
    void sendMouseMove(const QColor& color, const QPoint &pos);

signals:
    void messagePosColorReceived(const QColor &color, const QPoint &point);
        void connected();
    void disconnected();
    void messageReceived(const QString &msg);
    void hostingStarted(quint16 port);
    void errorOccurred(const QString &what);

private slots:
    void onNewConnection();
    void onReadyReadMouseMove();
    void onSocketDisconnected();

private:
    QTcpServer *server;
    QList<QTcpSocket*> clients; // for host mode
    QTcpSocket *clientSocket; // for client mode
};
