#ifndef HIDDENFIRSTTABBAR_H
#define HIDDENFIRSTTABBAR_H

#include <QTabBar>
#include <QStyleOptionTab>
#include <QStylePainter>
#include <QPaintEvent>
#include <QWidget>
#include <QLayout>

class HiddenFirstTabBar : public QTabBar
{
    Q_OBJECT
public:
    explicit HiddenFirstTabBar(QWidget *parent = nullptr) : QTabBar(parent)
    {
        setExpanding(false);
        setUsesScrollButtons(false);

        // Ignore the tab bar's own minimum width so it doesn't force the window to grow.
        setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
        setMinimumWidth(0);
    }

protected:
    QSize tabSizeHint(int index) const override
    {
        if (index == 0)
            return QSize(0, 0);

        const int realCount = qMax(1, count() - 1);
        const int baseH     = QTabBar::tabSizeHint(index).height();

        int available = 0;
        if (parentWidget()) {
            available = parentWidget()->width();
            if (parentWidget()->layout()) {
                QMargins m = parentWidget()->layout()->contentsMargins();
                available -= (m.left() + m.right());
            }
        }

        if (available <= 0) available = width();
        if (available <= 0) return QTabBar::tabSizeHint(index);

        const int base = available / realCount;
        const int rem  = available - base * realCount;

        const int realIndex = index - 1;
        const int extra = (realIndex >= realCount - rem) ? 1 : 0;

        return QSize(qMax(0, base + extra), baseH);
    }

    QSize minimumTabSizeHint(int index) const override
    {
        return tabSizeHint(index);
    }

    void paintEvent(QPaintEvent *) override
    {
        if (count() <= 0) {
            QTabBar::paintEvent(nullptr);
            return;
        }
        QStylePainter painter(this);
        for (int i = 1; i < count(); ++i) {
            QStyleOptionTab opt;
            initStyleOption(&opt, i);
            painter.drawControl(QStyle::CE_TabBarTab, opt);
        }
    }
};

#endif // HIDDENFIRSTTABBAR_H
