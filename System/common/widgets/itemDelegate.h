#pragma once

#include <QObject>
#include<QItemDelegate>


class itemDelegate  : public QItemDelegate
{
	Q_OBJECT

public:
	itemDelegate(QObject*parent=nullptr);
	~itemDelegate();

protected:
	virtual void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override;
};








class ButtonItemDelegate : public QItemDelegate
{
	Q_OBJECT
public:
	struct ButtonInfo {
		int id;			/*!按钮ID*/
		QString text;	/*!按钮文本*/
		QColor  bgColor;/*!背景颜色*/
		QColor  fgColor;/*!文本颜色*/
		QRect   _rect;	/*!按钮矩形*/
	};
public:
	ButtonItemDelegate(QObject* parent = nullptr);

	void addButton(const ButtonInfo& info);
	void addButton(const QString& text, int id, const QColor& bgColor, const QColor& fgColor);
protected:
	void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override;
	bool editorEvent(QEvent* event, QAbstractItemModel* model, const QStyleOptionViewItem& option, const QModelIndex& index)override;
signals:
	void clicked(int id, const QModelIndex& index, QAbstractItemModel* model);
public:
	QList<std::shared_ptr<ButtonInfo>> m_buttons;
	int m_spacing;
};
