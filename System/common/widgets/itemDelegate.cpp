#include "itemDelegate.h"
#include<QPainter>
#include<QStyleOptionViewItem>
#include<QEvent>
#include<QMouseEvent>


itemDelegate::itemDelegate(QObject*parent)
	: QItemDelegate(parent)
{}

itemDelegate::~itemDelegate()
{}

void itemDelegate::paint(QPainter * painter, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	auto status=index.data(Qt::DisplayRole).toInt(); //获取原本数据
	auto date=status ? "正常" : "禁用";

	QColor bk_color, bd_color, t_color;
	if (status == 1)
	{
		bk_color = QColor(26, 179, 148);bd_color = QColor(194, 195, 201);t_color = QColor(255, 255, 255);
	}
	else if(status == 0){
		bk_color = QColor(236, 71, 88); bd_color = QColor(73, 207, 89); t_color = QColor(255, 255, 255);
	}

	auto tw = option.fontMetrics.horizontalAdvance(date);    //字体高度与宽度
	auto th = option.fontMetrics.height();					 //字体高度与宽度
	auto setX = option.rect.left() + (option.rect.width() - tw) / 2;
	auto setY = option.rect.top() + (option.rect.height() - th) / 2;

	painter->setPen(QPen(bd_color));          //矩形颜色
	QRect rect(setX - 8, setY - 4, tw + 16, th + 8);      //矩形大小
	painter->setBrush(QBrush(bk_color));      //设置的背景颜色
	painter->drawRoundedRect(rect, 5, 5);


	painter->setPen(t_color);                //设置字体颜色
	painter->drawText(option.rect, date, QTextOption(Qt::AlignCenter));
	qDebug() << date;



	//painter->fillRect(0, 0, option.rect.width(), option.rect.height(), Qt::BrushStyle::RadialGradientPattern);
	//painter->fillRect(option.rect, QColor(245, 156, 166));

	//painter->setPen(QColor(194, 195, 201));

}







/**
 * ButtonItemDelegate.
 */
ButtonItemDelegate::ButtonItemDelegate(QObject* parent)
	:QItemDelegate(parent)
	, m_spacing(5)
{

}

void ButtonItemDelegate::addButton(const ButtonInfo& info)
{
	auto btn = std::make_shared<ButtonInfo>(info);
	m_buttons.append(btn);
}

void ButtonItemDelegate::addButton(const QString& text, int id, const QColor& bgColor, const QColor& fgColor)
{
	auto btn = std::make_shared<ButtonInfo>();           //默认初始化
	btn->text = text;
	btn->id = id;
	btn->bgColor = bgColor;
	btn->fgColor = fgColor;
	m_buttons.append(btn);

}

void ButtonItemDelegate::paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const
{
	//auto fontMet = painter->fontMetrics();                  
	//auto total_width = -m_spacing;
	//for (int i = 0; i < m_buttons.size(); i++)
	//{
	//	auto& btn = m_buttons[i];
	//	btn->_rect.setWidth(fontMet.horizontalAdvance(btn->text) + 2 * 4);
	//	btn->_rect.setHeight(fontMet.height() + 2 * 4);
	//	btn->_rect.moveTop(option.rect.top() + (option.rect.height() - btn->_rect.height()) / 2);
	//	total_width += btn->_rect.width() + m_spacing;
	//}
	////计算起始偏移量
	//auto offset = (option.rect.width() - total_width) / 2 + option.rect.left();
	//auto current_width = 0;
	//for (int i = 0; i < m_buttons.size(); i++)
	//{
	//	auto &btn = m_buttons[i];
	//	btn->_rect.moveLeft(current_width+offset);
	//	current_width += btn->_rect.width() + m_spacing;
	//}
	//for (int i = 0; i < m_buttons.size(); i++)
	//{
	//	auto &btn = m_buttons[i];
	//	painter->setPen(btn->bgColor);
	//	painter->setBrush(btn->bgColor);
	//	painter->drawRoundedRect(btn->_rect, 5, 5);
	//	painter->setPen(btn->fgColor);
	//	painter->drawText(btn->_rect, btn->text);
	//}

	//求按钮矩形
	auto fontMet = painter->fontMetrics();
	auto total_width = -m_spacing;
	//计算每个按钮宽度和高度的
	for (int i = 0; i < m_buttons.size(); i++) {
		auto& btn = m_buttons[i];
		btn->_rect.setWidth(fontMet.horizontalAdvance(btn->text) + 2 * 4);
		btn->_rect.setHeight(fontMet.height() + 2 * 4);
		btn->_rect.moveTop(option.rect.top() + (option.rect.height() - btn->_rect.height()) / 2);
		total_width += btn->_rect.width() + m_spacing;
	}

	//计算起始偏移量
	auto offset = (option.rect.width() - total_width) / 2 + option.rect.left();
	auto current_width = 0;

	//计算位置
	for (int i = 0; i < m_buttons.size(); i++) {
		auto& btn = m_buttons[i];
		btn->_rect.moveLeft(offset + current_width);

		current_width += btn->_rect.width() + m_spacing;
	}

	//绘制按钮
	painter->setRenderHint(QPainter::Antialiasing);
	for (int i = 0; i < m_buttons.size(); i++) {
		auto& btn = m_buttons[i];

		painter->setPen(Qt::PenStyle::NoPen);
		painter->setBrush(btn->bgColor);
		painter->drawRoundedRect(btn->_rect, 5, 5);

		painter->setPen(btn->fgColor);
		painter->drawText(btn->_rect, btn->text, QTextOption(Qt::AlignCenter));

	}
}

bool ButtonItemDelegate::editorEvent(QEvent* event, QAbstractItemModel* model, const QStyleOptionViewItem& option, const QModelIndex& index)
{
	if (event->type() == QMouseEvent::MouseButtonPress)
	{

	}
	else if (event->type() == QMouseEvent::MouseButtonRelease)
	{
		auto ev = dynamic_cast<QMouseEvent*>(event);  //转换为鼠标事件
		for (auto &btn : m_buttons)
		{
			if (btn->_rect.contains(ev->pos()))        //如果包含鼠标的话
			{
				emit clicked(btn->id, index, model);
				qDebug() << ev->pos();
			}
		}
	}
	else if (event->type() == QMouseEvent::MouseMove)
	{
		auto ev = dynamic_cast<QMouseEvent*>(event);  //转换为鼠标事件
		for (auto& btn : m_buttons)
		{
			if (btn->_rect.contains(ev->pos()))        //如果包含鼠标的话
			{
				qApp->setOverrideCursor(Qt::CursorShape::PointingHandCursor);

			}
			else
			{
				qApp->setOverrideCursor(Qt::CursorShape::ArrowCursor);
			}
		}
	}

	return false;
}
