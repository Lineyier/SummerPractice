// mainwindow.cpp
#include "mainwindow.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QApplication>
#include <QDialog>
#include <QRadioButton>
#include <QLineEdit>
#include <QMessageBox>
#include <QLabel>

MainWindow::MainWindow() {
    QWidget *central = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(central);
    stack = new QStackedWidget;
    net = new NetworkManager(this);

    // Menu screen
    QWidget *menu = new QWidget;
    QVBoxLayout *menuLayout = new QVBoxLayout(menu);
    QLabel *title = new QLabel("<h1>\u0411\u0438\u0442\u0432\u0430 \u0447\u0435\u043c\u043f\u0438\u043e\u043d\u043e\u0432</h1>");
    QPushButton *newGame = new QPushButton("\u041d\u043e\u0432\u0430\u044f \u0438\u0433\u0440\u0430");
    QPushButton *exit = new QPushButton("\u0412\u044b\u0445\u043e\u0434");
    menuLayout->addWidget(title);
    menuLayout->addWidget(newGame);
    QPushButton *networkBtn = new QPushButton("Сетевая игра");
    menuLayout->addWidget(networkBtn);
    menuLayout->addWidget(exit);

    connect(newGame, &QPushButton::clicked, this, &MainWindow::startChampionDraw);
    connect(networkBtn, &QPushButton::clicked, this, &MainWindow::showNetworkSetup);
    connect(exit, &QPushButton::clicked, qApp, &QApplication::quit);

    // Drawing screens
    championDraw = new DrawingWidget;
    outsiderDraw = new DrawingWidget;

    QPushButton *nextBtn1 = new QPushButton("\u041a \u0430\u0443\u0442\u0441\u0430\u0439\u0434\u0435\u0440\u0443");
    QPushButton *nextBtn2 = new QPushButton("\u041a \u0433\u043e\u043b\u043e\u0441\u043e\u0432\u0430\u043d\u0438\u044e");
    connect(nextBtn1, &QPushButton::clicked, this, &MainWindow::startOutsiderDraw);
    connect(nextBtn2, &QPushButton::clicked, this, &MainWindow::startVoting);

    QWidget *championPage = new QWidget;
    QVBoxLayout *championLayout = new QVBoxLayout(championPage);
    championLayout->addWidget(championDraw);
    QPushButton *eraserBtn1 = new QPushButton("Ластик");
    connect(eraserBtn1, &QPushButton::clicked, [=]() {
        championDraw->setEraser(true);
    });
    QPushButton *brushBtn1 = new QPushButton("Кисть");
    connect(brushBtn1, &QPushButton::clicked, [=]() {
        championDraw->setEraser(false);
    });
    QHBoxLayout *tools1 = new QHBoxLayout;
    tools1->addWidget(eraserBtn1);
    tools1->addWidget(brushBtn1);
    championLayout->addLayout(tools1);

    championLayout->addWidget(nextBtn1);

    QWidget *outsiderPage = new QWidget;
    QVBoxLayout *outsiderLayout = new QVBoxLayout(outsiderPage);
    outsiderLayout->addWidget(outsiderDraw);
    outsiderLayout->addWidget(nextBtn2);

    // Voting and results
    voteLabel = new QLabel("\u0413\u043e\u043b\u043e\u0441\u0443\u0439\u0442\u0435 \u0437\u0430 \u043b\u0443\u0447\u0448\u0435\u0433\u043e!");
    QPushButton *voteChampion = new QPushButton("\u0427\u0435\u043c\u043f\u0438\u043e\u043d");
    QPushButton *voteOutsider = new QPushButton("\u0410\u0443\u0442\u0441\u0430\u0439\u0434\u0435\u0440");
    connect(voteChampion, &QPushButton::clicked, this, [=]() { championVotes++; showResults(); });
    connect(voteOutsider, &QPushButton::clicked, this, [=]() { outsiderVotes++; showResults(); });
    connect(championDraw, &DrawingWidget::mouseMoveSignal, this, [this](const QColor &color, const QPoint &pos) {
        net->sendMouseMove( color, pos );
    });
    connect(net, &NetworkManager::messagePosColorReceived, this, [this](const QColor &color, const QPoint &pos) {
        outsiderDraw->drawFromFriend(color, pos);
    });
    QWidget *votePage = new QWidget;
    QGridLayout *voteLayout = new QGridLayout(votePage);
    voteLayout->addWidget(voteLabel,  0, 0, Qt::AlignCenter);
    voteLayout->addWidget(voteChampion, 1, 0);
    voteLayout->addWidget(voteOutsider, 1, 1 );

    resultLabel = new QLabel;
    QPushButton *backToMenu = new QPushButton("\u0412 \u043c\u0435\u043d\u044e");
    connect(backToMenu, &QPushButton::clicked, this, &MainWindow::showMenu);

    QWidget *resultPage = new QWidget;
    QVBoxLayout *resultLayout = new QVBoxLayout(resultPage);
    resultLayout->addWidget(resultLabel);
    resultLayout->addWidget(backToMenu);

    stack->addWidget(menu);
    stack->addWidget(championPage);
    stack->addWidget(outsiderPage);
    stack->addWidget(votePage);
    stack->addWidget(resultPage);

    layout->addWidget(stack);
    setCentralWidget(central);
    showMenu();
}

void MainWindow::showMenu() { stack->setCurrentIndex(0); }
void MainWindow::startChampionDraw() { stack->setCurrentIndex(1); }
void MainWindow::startOutsiderDraw() { stack->setCurrentIndex(2); }
void MainWindow::startVoting() {
    QPixmap outsiderMap = outsiderDraw->getPixmap();
    outsiderMap = outsiderMap.scaled(outsiderMap.width()*0.5, outsiderMap.height()*0.5,  Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QPixmap championMap = championDraw->getPixmap();
    championMap = championMap.scaled(championMap.width()*0.5, championMap.height()*0.5,  Qt::KeepAspectRatio, Qt::SmoothTransformation);

    QLabel *outsiderScreen = new QLabel;
    QLabel *championScreen = new QLabel;
    outsiderScreen->setPixmap(outsiderMap);
    championScreen->setPixmap(championMap);
    stack->widget(3)->layout()->addWidget( outsiderScreen );
    stack->widget(3)->layout()->setAlignment(outsiderScreen, Qt::AlignLeft);
    stack->widget(3)->layout()->addWidget( championScreen );
    stack->widget(3)->layout()->setAlignment( championScreen, Qt::AlignRight);
    stack->setCurrentIndex(3);
}

void MainWindow::showResults() {
    QString result;
    if (championVotes > outsiderVotes)
        result = "\u0427\u0435\u043c\u043f\u0438\u043e\u043d \u043f\u043e\u0431\u0435\u0434\u0438\u043b!";
    else if (championVotes < outsiderVotes)
        result = "\u0410\u0443\u0442\u0441\u0430\u0439\u0434\u0435\u0440 \u0432\u044b\u0438\u0433\u0440\u0430\u043b!";
    else
        result = "\u041d\u0438\u0447\u044c\u044f!";

    result += QString(" (%1 : %2)").arg(championVotes).arg(outsiderVotes);
    resultLabel->setText(result);
    stack->setCurrentIndex(4);
}



void MainWindow::showNetworkSetup() {
    // Simple dialog for hosting/joining
    QDialog dlg(this);
    dlg.setWindowTitle("Сетевой режим");
    QVBoxLayout *dlgLayout = new QVBoxLayout(&dlg);

    QRadioButton *hostRadio = new QRadioButton("Хост (ожидать подключения)");
    QRadioButton *joinRadio = new QRadioButton("Подключиться к хосту");
    hostRadio->setChecked(true);

    QLineEdit *addrEdit = new QLineEdit("127.0.0.1");
    QLineEdit *portEdit = new QLineEdit("12345");
    addrEdit->setPlaceholderText("Адрес (для подключения)");
    portEdit->setPlaceholderText("Порт");

    QPushButton *connectBtn = new QPushButton("Подключиться");
    QPushButton *startBtn = new QPushButton("Старт игры");
    startBtn->setEnabled(false);

    dlgLayout->addWidget(hostRadio);
    dlgLayout->addWidget(joinRadio);
    dlgLayout->addWidget(new QLabel("Адрес:"));
    dlgLayout->addWidget(addrEdit);
    dlgLayout->addWidget(new QLabel("Порт:"));
    dlgLayout->addWidget(portEdit);
    dlgLayout->addWidget(connectBtn);
    dlgLayout->addWidget(startBtn);

    // Привязываем события  Network к выводу логов
    connect(net, &NetworkManager::connected, this, [this]() {
        QMessageBox::information(this, "[Info]", "Connected!");
    });
    connect(net, &NetworkManager::disconnected, this, [this]() {
        QMessageBox::information(this, "[Info]",  "Disconnected!");
    });
    connect(net, &NetworkManager::messageReceived, this, [this](const QString &msg) {
        QMessageBox::information(this, "[Message] ", msg);
    });
    connect(net, &NetworkManager::errorOccurred, this, [this](const QString &err) {
        QMessageBox::warning(this, "[Error]", err);
    });
    connect(net, &NetworkManager::hostingStarted, this, [this](quint16 port) {
        QMessageBox::information(this, "[Info]", "Hosting on port " + QString::number(port));
    });


    // On connect button clicked
    connect(connectBtn, &QPushButton::clicked, this, [&]() {
        bool ok;
        quint16 port = portEdit->text().toUShort(&ok);
        if (!ok) { QMessageBox::warning(this, "Ошибка", "Неверный порт"); return; }
        if (hostRadio->isChecked()) {
            bool res = net->host(port);
            if (!res) {
                QMessageBox::warning(this, "Ошибка", "Не удалось запустить хост");
            } else {
                QMessageBox::information(this, "Хост", "Хост запущен, ожидаем подключения...");
            }
        } else {
            QString addr = addrEdit->text();
            net->join(addr, port);
        }
    });

    connect(net, &NetworkManager::connected, this, [&]() {
        startBtn->setEnabled(true);
    });

    connect(startBtn, &QPushButton::clicked, this, [&]() {
        dlg.accept();
        startNetworkGame();
    });

    dlg.exec();
}

void MainWindow::startNetworkGame() {
    // For simplicity, go to champion draw page — this can be extended to negotiate roles.
    stack->setCurrentIndex(1);
}

void MainWindow::onNetworkConnected() {
    // placeholder if needed
}
