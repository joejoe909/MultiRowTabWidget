#include "MultiRowTabWidget.h"
#include "RowTab.h"

#include <QVBoxLayout>
#include <QResizeEvent>
#include <QShowEvent>
#include <QTimer>

MultiRowTabWidget::MultiRowTabWidget(uint rows, QWidget *parent)
    : QWidget(parent)
    , m_maxRows(rows)
    , m_layout(new QVBoxLayout(this))
    , m_activeRow(0)
    , m_hasActiveRow(false)
{
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);

    setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Expanding);
    setMinimumWidth(0);

    createRows();

    if (m_maxRows > 0) {
        makeActiveRow(0);
    }
}

void MultiRowTabWidget::createRows()
{
    for (uint i = 0; i < m_maxRows; ++i) {
        RowTab *rowTab = new RowTab(i, this);

        rowTab->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
        rowTab->setMinimumWidth(0);

        connect(rowTab, &RowTab::tabBarClicked, this,
                [this, i](int /*index*/) { onTabBarClicked(i, true); });

        m_rowTabs.insert(i, rowTab);
        m_layout->addWidget(rowTab, 0, Qt::AlignTop);
    }
}

int MultiRowTabWidget::addTab(QWidget *widget, const QString &title, uint row)
{
    RowTab *rowTab = m_rowTabs.value(row, nullptr);
    if (!rowTab)
        return -1;

    const int index = rowTab->addRealTab(widget, title);

    if (rowTab->realTabCount() == 1) {
        rowTab->setCurrentIndex(1);
    }

    return index;
}

RowTab *MultiRowTabWidget::rowTab(uint row) const
{
    return m_rowTabs.value(row, nullptr);
}

void MultiRowTabWidget::onTabBarClicked(uint active_row, bool is_active)
{
    if (is_active)
        makeActiveRow(active_row);
}

void MultiRowTabWidget::makeActiveRow(uint row)
{
    RowTab *target = m_rowTabs.value(row, nullptr);
    if (!target)
        return;

    for (auto it = m_rowTabs.constBegin(); it != m_rowTabs.constEnd(); ++it) {
        if (it.key() == row)
            continue;
        RowTab *rt = it.value();
        rt->setActive(false);

        // Force the inactive row to hide its content and clear highlights
        rt->forceStyleUpdate();

        m_layout->setStretchFactor(rt, 0);
    }

    target->setActive(true);

    m_layout->removeWidget(target);
    m_layout->addWidget(target);
    m_layout->setStretchFactor(target, 1);

    if (target->realTabCount() > 0 && target->currentIndex() < 1)
        target->setCurrentIndex(1);

    m_activeRow = row;
    m_hasActiveRow = true;
}

void MultiRowTabWidget::makeRowInactive()
{
    if (m_hasActiveRow)
        makeActiveRow(m_activeRow);
}

void MultiRowTabWidget::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    for (RowTab *rt : m_rowTabs) {
        rt->relayoutTabBar();
    }
}

void MultiRowTabWidget::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    
    // Re-apply the active row states now that the window is actually shown
    // and the QSS is fully applied.
    QTimer::singleShot(0, this, [this]() {
        if (m_hasActiveRow) {
            makeActiveRow(m_activeRow);
        }
        for (RowTab *rt : m_rowTabs) {
            rt->relayoutTabBar();
        }
    });
}
