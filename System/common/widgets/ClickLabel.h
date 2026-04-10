#pragma once

#include <QLabel>

class ClickLabel  : public QLabel
{
	Q_OBJECT

public:
	ClickLabel(QWidget *parent);
	~ClickLabel();
protected:
	void mouseReleaseEvent(QMouseEvent* ev)override;
signals:
	void clicked(QPoint pos);
};
