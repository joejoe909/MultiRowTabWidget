#ifndef HIDDENFIRSTTABBAR_H
#define HIDDENFIRSTTABBAR_H

#include <QTabBar>
#include <QResizeEvent>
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
        setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
        setMinimumWidth(0);
    }

    // Force Qt to recalculate everything
    void refreshLayout() {
        if (count() > 0) {
            setElideMode(Qt::ElideNone);
            updateGeometry();
            update();
        }
    }

protected:
    void resizeEvent(QResizeEvent *event) override
    {
        QTabBar::resizeEvent(event);
        // Force the tab sizes to recalculate when the window is resized
        refreshLayout();
    }

    QSize tabSizeHint(int index) const override
    {
        if (index == 0) return QSize(0, 0);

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

        // Subtract 1 to account for the border of the last tab and prevent a scrollbar
        available -= 1;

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

    // REMOVED: paintEvent() override.
    // Let Qt handle the painting. The QSS rules handle hiding tab 0.
};

#endif // HIDDENFIRSTTABBAR_H
