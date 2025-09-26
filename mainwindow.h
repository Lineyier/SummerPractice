#pragma once

#include <QMainWindow>
#include <QStackedWidget>
#include <QLabel>
#include "drawingwidget.h"
#include "networkmanager.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow();

private slots:
    void showMenu();
    void showNetworkSetup();
    void startNetworkGame();
    void onNetworkConnected();
    void startChampionDraw();
    void startOutsiderDraw();
    void startVoting();
    void showResults();

private:
    QStackedWidget *stack;
    DrawingWidget *championDraw;
    DrawingWidget *outsiderDraw;
    QLabel *voteLabel;
    QLabel *resultLabel;
    QLabel *championImage;
    NetworkManager *net;
    QLabel *outsiderImage;
    int championVotes = 0;
    int outsiderVotes = 0;
};