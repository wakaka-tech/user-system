#include "MainWindow.h"
#include "ui_MainWindow.h"
#include"module/personal_center/Personal_center.h"
#include"module/userManagerPage/userManagerPage.h"


#include<QTabWidget>
#include<QPushButton>

MainWindow::MainWindow(QWidget* parent)
    : QWidget(parent)
    , ui(new Ui::MainWindow)

{
    ui->setupUi(this);
    //this->show();
    //QPushButton *btn = new QPushButton("返回登录", this);
    //connect(btn, &QPushButton::clicked, this,&MainWindow::sig_go_login);

    initNavTreeView();

    connect(ui->avatarLab, &ClickLabel::clicked, this, &MainWindow::initAvater);
    connect(ui->navTreeView, &QTreeView::doubleClicked, this, &MainWindow::slot_QTreeView_clicked);
    connect(ui->tabWidget, &QTabWidget::tabCloseRequested,[this](int index)
        {
            auto w = ui->tabWidget->findChild<userManagerPage*>();
            if (w)
            {
                w->deleteLater();
            }
            ui->tabWidget->removeTab(index);
        });
}

MainWindow::~MainWindow()
{
	delete ui;
}

void MainWindow::initNavTreeView()
{
    //创建模型
    m_model = new QStandardItemModel(this);
    //m_model->appendRow(new QStandardItem("用户管理"));

    auto item = new QStandardItem("菜单管理");  // 设置标题头
    // 设置字体大小
    auto familyFont = item->font();
    auto font = QFont(familyFont);
    font.setPointSizeF(20);
    item->setFont(font);
    item->setTextAlignment(Qt::AlignCenter);    // 字体居中
    m_model->setHorizontalHeaderItem(0, item);  // 设置标题头

    auto system = new QStandardItem("系统管理");
    // 设置"系统管理"的字体
    auto systemFont = system->font();
    systemFont.setPointSizeF(13);
    system->setFont(systemFont);

    // 创建"用户管理"项并设置字体
    auto userItem = new QStandardItem("用户管理");



    auto userFont = userItem->font();
    userFont.setPointSizeF(13);  // 设置子节点字体大小
    userItem->setFont(userFont);

    // 将"用户管理"添加为子节点
    system->appendRow(userItem);

    // 禁止编辑
    ui->navTreeView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_model->appendRow(system);
    // 设置模型
    ui->navTreeView->setModel(m_model);
}

void MainWindow::initAvater()
{
    qDebug() << "click avater";

    m_menu = new QMenu(this);
    m_menu->addAction("个人中心", [=]()
        {
            Personal_center* personal_center = new Personal_center;
            ui->tabWidget->addTab(personal_center, "个人中心");
            //personal_center->show();
            //ui->tabWidget->setCurrentWidget(personal_center);
            //personal_center->show();
        });
    m_menu->addSeparator();
    m_menu->addAction("退出登录", [this]()
        {
            emit sig_go_login();
        });

    // 连接菜单项的触发信号到相应的槽函数
    //connect(m_menu->actions().at(0), &QAction::triggered, this, &MainWindow::onPersonalCenter);
    //connect(m_menu->actions().at(2), &QAction::triggered, this, &MainWindow::onLogout);

    // 在鼠标点击位置显示菜单
    QPoint globalPos = ui->avatarLab->mapToGlobal(QPoint(0, ui->avatarLab->height()));
    m_menu->popup(globalPos); //调用QMenu::exec()或QMenu::popup()方法来显示菜单。
}

void MainWindow::slot_QTreeView_clicked(const QModelIndex& index)
{
    auto date = index.data().toString();
    if (date == "用户管理")
    {
       

       auto fw= ui->tabWidget->findChild<userManagerPage*>();
       auto w = new userManagerPage(this);
       if (!fw)
       {
           ui->tabWidget->addTab(w, date);
       }else {
           ui->tabWidget->setCurrentWidget(w);
           qDebug() << "已经创建，再次点击"<<date;
       }
    }



}

void MainWindow::slot_tabCloseRequested_clicked(int index)
{

}



