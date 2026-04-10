#include "ClickLabel.h"
#include <QMouseEvent>

ClickLabel::ClickLabel(QWidget *parent)
	: QLabel(parent)
{
	//设置鼠标悬停时，鼠标的样式
	setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
}

ClickLabel::~ClickLabel()
{}

void ClickLabel::mouseReleaseEvent(QMouseEvent * ev)
{
	if (ev->button() == Qt::LeftButton) {
		emit clicked(ev->globalPos());
	}
}
