#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QLabel>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QCoreApplication>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    loadStyleSheet(":/styles/test_stylesheet.qss");

    multiTab = new MultiRowTabWidget(3, this);
    setCentralWidget(multiTab);

    // Row 0: 12 small tabs
    for (int i = 0; i < 12; ++i) {
        QLabel *label = new QLabel(QString("Small %1").arg(i + 1));
        label->setAlignment(Qt::AlignCenter);
        label->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding); // <-- Add this
        multiTab->addTab(label, QString("S%1").arg(i + 1), 0);
    }

    // Row 1: 8 medium tabs
    for (int i = 0; i < 8; ++i) {
        QLabel *label = new QLabel(QString("Medium %1").arg(i + 1));
        label->setAlignment(Qt::AlignCenter);
        label->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding); // <-- Add this
        multiTab->addTab(label, QString("M%1").arg(i + 1), 1);
    }

    // Row 2: 4 large tabs
    for (int i = 0; i < 4; ++i) {
        QLabel *label = new QLabel(QString("Large %1").arg(i + 1));
        label->setAlignment(Qt::AlignCenter);
        label->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding); // <-- Add this
        multiTab->addTab(label, QString("L%1").arg(i + 1), 2);
    }

    resize(1000, 600);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::loadStyleSheet(const QString &path)
{
    QFile f(path);
    if (!f.open(QFile::ReadOnly | QFile::Text)) {
        qWarning() << "Failed to load stylesheet:" << path
                   << "reason:" << f.errorString();
        return;
    }
    QTextStream ts(&f);
    qApp->setStyleSheet(ts.readAll());
}
