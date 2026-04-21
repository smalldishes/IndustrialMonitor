#include "datamanager.h"
#include "mainwindow.h"
#include "realtimechartwidget.h"
#include "recipemodel.h"
#include "ui_mainwindow.h"

#include <QQuickWidget>
#include <QQmlContext>
MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    DataManager *dataManager = new DataManager(this);
    RealTimeChartWidget* charWidget = new RealTimeChartWidget(this);
    connect(dataManager,&DataManager::dateUpdated,charWidget,&RealTimeChartWidget::appendDataPoint);


    RecipeModel *recipeModel = new RecipeModel(this);
    QTableView *recipeView = new QTableView(this);
    recipeView->setModel(recipeModel);
    QQuickWidget *qmlWidget = new QQuickWidget(this);
    qmlWidget->setSource(QUrl("qrc:/qml/Dashboard.qml"));
    qmlWidget->rootContext()->setContextProperty("dataManager",dataManager);

    QWidget *central = new QWidget(this);
        QVBoxLayout *layout = new QVBoxLayout(central);
        layout->addWidget(charWidget);
        layout->addWidget(recipeView);
        layout->addWidget(qmlWidget);
        setCentralWidget(central);
}

MainWindow::~MainWindow()
{
    delete ui;
}
