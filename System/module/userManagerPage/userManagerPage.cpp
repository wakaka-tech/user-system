#include "userManagerPage.h"
#include<QStandardItem>
#include<QTableView>

#include"common/widgets/itemDelegate.h"
#include"common/network/HttpMgr.h"
#include"common/network/enums.hpp"
#include"common/josn/json.hpp"
#include "common/entity/User.hpp"
#include "module/userManagerPage/UserAddDlg.h"



userManagerPage::userManagerPage(QWidget* parent)
	: QWidget(parent)
	, ui(new Ui::userManagerPageClass())
{
	ui->setupUi(this);

	//QList<QStandardItem> listItem;

	HttpMgr::instance()->get(QUrl("http://127.0.0.1:8848/getUserListInfo"),
		ReqId::user_list,
		Modules::UserMgr,
		ErrorCode::Success,
		{}, 
		{});
	connect(HttpMgr::instance().get(), &HttpMgr::sig_userManager_mod_finished, this, &userManagerPage::slot_userManager_mod_finished);
	QStringList list = { "禁用","可用" };
	ui->statusCmb->addItems(list);

	//设置选择行为，可以选择多行
	ui->userTableView->setSelectionBehavior(QTableView::SelectionBehavior::SelectRows);
	//设置选择模式,只能选择一行
	ui->userTableView->setSelectionMode(QTableView::SelectionMode::SingleSelection);
	ui->userTableView->setGridStyle(Qt::PenStyle::NoPen);
	ui->userTableView->setEditTriggers(QTableView::NoEditTriggers);
	ui->userTableView->setMouseTracking(true);                     //鼠标跟踪


		//设置委托
	auto buttonDelegate = new ButtonItemDelegate(this);
	buttonDelegate->addButton({ 0,"删除",QColor("red"),QColor("white") });
	buttonDelegate->addButton("编辑", 1, QColor(230, 231, 232), QColor("black"));
	buttonDelegate->addButton("重置密码", 2, QColor(230, 231, 232), QColor("black"));
	ui->userTableView->setItemDelegateForColumn(8, buttonDelegate);


	connect(buttonDelegate, &ButtonItemDelegate::clicked, this, [this](int id,const QModelIndex& index, QAbstractItemModel* model)
		{
			if (id == 0)
			{

			}
			else if (id == 1)
			{
					on_addBtn_clicked();
				}
				else if (id == 2)
				{

			}
		});



	//设置委托
	auto itemDlg = new itemDelegate(this);
	ui->userTableView->setItemDelegateForColumn(7, itemDlg);
}

userManagerPage::~userManagerPage()
{
	delete ui;

}

// 正确：参数为单个用户，返回该行的多列数据
QList<QStandardItem*> fromUser(const Object<User>& user)
{
	QList<QStandardItem*> rowItems;  // 存储一行中的多列数据

	if (!user) {  // 检查用户对象是否有效
		return rowItems;
	}

	// 为每个字段创建一个QStandardItem（列），添加到行中
	rowItems.append(new QStandardItem(QString::number(user->user_id)));
	rowItems.append(new QStandardItem(user->username));
	rowItems.append(new QStandardItem(user->nick_name));
	rowItems.append(new QStandardItem(user->password));
	rowItems.append(new QStandardItem(user->email));
	rowItems.append(new QStandardItem(user->phone_number));
	rowItems.append(new QStandardItem(user->user_type));
	rowItems.append(new QStandardItem(QString::number(user->is_active)));
	rowItems.append(new QStandardItem(user->register_time));
	rowItems.append(new QStandardItem(user->login_time));

	// ... 添加其他字段（根据User结构体补充）
	for (auto& item : rowItems)
	{
		item->setTextAlignment(Qt::AlignCenter);
	}

	return rowItems;  // 返回一行数据
}

//搜错按钮
void userManagerPage::on_searchBtn_clicked()
{
	auto nick_name=ui->nickNameEdit->text().trimmed();
	auto phone_number=ui->phoneEdit->text().trimmed();

	QVariantMap params;
	if (!nick_name.isEmpty())
	{
		params["nick_name"] = nick_name;
	}	
	if (!phone_number.isEmpty())
	{
		params["phone_number"] = phone_number;
	}

	HttpMgr::instance()->get(QUrl("http://127.0.0.1:8848/getUserListInfo"),
		ReqId::user_list,
		Modules::UserMgr,
		ErrorCode::Success,
		{},
		params);

	for (auto it = params.begin(); it != params.end(); it++)
	{
		qDebug()<<"键" << it.key();
		qDebug()<<"值"<<it.value();
	}

	qDebug() << __FUNCDNAME__;
	qDebug() << "Clicked search";
}

void userManagerPage::on_delBtn_clicked()
{
	auto index = ui->userTableView->currentIndex().row();   //获取用户id
	


	HttpMgr::instance()->del(QUrl("http://127.0.0.1:8848/delUser" + QString::number(index)), ReqId::del_user, Modules::UserMgr);
}

void userManagerPage::on_addBtn_clicked()
{
	UserAddDlg *userAdd;
	userAdd = new UserAddDlg;

	userAdd->show();


	//qDebug() << __FUNCDNAME__;
	//qDebug() << "Clicked addbtn";
	//userAdd->deleteLater();
}



void userManagerPage::slot_userManager_mod_finished(ReqId reqId, const QString& msg, ErrorCode errc)
{
	auto json = njson::parse(QByteArray::fromStdString(msg.toStdString()));  
	std::cout<<json.dump(3);

	std::vector<Object<User>> users = json["data"];     //将数据放进容器vetcory里面

	model = new QStandardItemModel(this);

	model->clear();

	model->setHorizontalHeaderItem(0, new QStandardItem("用户ID"));             //设置标题头
	model->setHorizontalHeaderItem(1, new QStandardItem("用户名"));		        //设置标题头
	model->setHorizontalHeaderItem(2, new QStandardItem("用户昵称"));	        //设置标题头
	model->setHorizontalHeaderItem(3, new QStandardItem("密码"));		        //设置标题头 /
	model->setHorizontalHeaderItem(4, new QStandardItem("邮箱地址"));	        //设置标题头
	model->setHorizontalHeaderItem(5, new QStandardItem("手机号码"));	        //设置标题头
	model->setHorizontalHeaderItem(6, new QStandardItem("用户类型"));	        //设置标题头
	model->setHorizontalHeaderItem(7, new QStandardItem("is Active？"));	    //设置标题头
	model->setHorizontalHeaderItem(8, new QStandardItem("注册时间"));	        //设置标题头
	model->setHorizontalHeaderItem(9, new QStandardItem("登录时间"));	        //设置标题头


	for (auto &user : users)        //添加一行数据
	{
		model->appendRow(fromUser(user));
	}

	ui->userTableView->verticalHeader()->setVisible(false);    //隐藏垂直id  ！！！
	ui->userTableView->setEditTriggers(QAbstractItemView::NoEditTriggers);    //禁止编辑！！！
	ui->userTableView->setModel(model);
	ui->userTableView->setColumnWidth(8, 150);
}




