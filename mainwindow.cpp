#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<QLabel>
#include<QTableWidget>
#include<QPushButton>
#include<QComboBox>
#include<QVBoxLayout>
#include<QHBoxLayout>
#include<QDateTime>
#include<QHeaderView>


MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //创建控件
    QLabel*titile=new QLabel();
    titile->setText("设备配置记录");//文本标签栏
    QComboBox*devicecombox=new QComboBox;
    devicecombox->addItems({"温度传感器","压力传感器","涡流传感器"});
    QPushButton*addbtn=new QPushButton("添加配置");
    QTableWidget*table=new QTableWidget;
    table->setColumnCount(3);
    table->setHorizontalHeaderLabels({"设备类型","添加事件","状态"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    //布局
    QVBoxLayout*mainlayout=new QVBoxLayout;
    mainlayout->addWidget(titile);
    QHBoxLayout*rowlayout=new QHBoxLayout;
    rowlayout->addWidget(new QLabel("设备类型:"));
    rowlayout->addWidget(devicecombox);
mainlayout->addLayout(rowlayout);
mainlayout->addWidget(addbtn);
mainlayout->addWidget(table);
//中央布局
QWidget *centralWidget = new QWidget(this);
centralWidget->setLayout(mainlayout);
setCentralWidget(centralWidget);

//信号槽
connect(addbtn,&QPushButton::clicked,[=](){
    int row=table->rowCount();
    table->insertRow(row);
    //设置第一列
    table->setItem(row,0,new QTableWidgetItem(devicecombox->currentText()));
    QString timestr=QDateTime::currentDateTime().toString();
    table->setItem(row,1,new QTableWidgetItem(timestr));
    table->setItem(row,2,new QTableWidgetItem("默认"));


});



}

MainWindow::~MainWindow()
{
    delete ui;
}
