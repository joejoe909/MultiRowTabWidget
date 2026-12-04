#include "RowTab.h"
#include "HiddenFirstTabBar.h"

#include <QTabBar>
#include <QMouseEvent>
#include <QShowEvent>
#include <QLayout>
#include <QStyle>

RowTab::RowTab(uint rowNumber, QWidget *parent)
    : QTabWidget(parent)
    , m_rowNumber(rowNumber)
    , m_isActive(false)
{
    setTabBar(new HiddenFirstTabBar(this));

    tabBar()->setExpanding(false);
    tabBar()->setDrawBase(true);
    tabBar()->installEventFilter(this);

    ensurePlaceholder();

    setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Expanding);

    connect(this, &QTabWidget::currentChanged,      this, &RowTab::onCurrentChanged);
    connect(this, &QTabWidget::tabBarClicked,       this, &RowTab::onTabBarClicked);
    connect(this, &QTabWidget::tabBarDoubleClicked, this, &RowTab::onTabBarDoubleClicked);
    connect(this, &QTabWidget::tabCloseRequested,   this, &RowTab::onTabCloseRequested);
}

void RowTab::ensurePlaceholder()
{
    if (m_placeholderInstalled)
        return;

    QWidget *placeholder = new QWidget(this);
    QTabWidget::addTab(placeholder, QString());
    m_placeholderInstalled = true;
    QTabWidget::setCurrentIndex(0);
}

int RowTab::addRealTab(QWidget *widget, const QString &title)
{
    ensurePlaceholder();
    return QTabWidget::addTab(widget, title);
}

int RowTab::realTabCount() const
{
    return m_placeholderInstalled ? count() - 1 : 0;
}

void RowTab::activatePlaceholder()
{
    if (m_placeholderInstalled)
        QTabWidget::setCurrentIndex(0);
}

int RowTab::tabBarMinHeight() const
{
    const int h = tabBar()->sizeHint().height();
    return (h > 0) ? h : 26;
}

void RowTab::applyActiveGeometry(bool active)
{
    if (active) {
        setMinimumHeight(0);
        setMaximumHeight(QWIDGETSIZE_MAX);
        setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Expanding);
    } else {
        const int h = tabBarMinHeight();
        setMinimumHeight(h);
        setMaximumHeight(h);
        setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
    }
    updateGeometry();
}

QSize RowTab::minimumSizeHint() const
{
    int h = tabBarMinHeight();
    return QSize(0, h);
}

void RowTab::setActive(bool active)
{
    if (m_isActive == active)
        return;

    m_isActive = active;
    applyActiveGeometry(active);
}

void RowTab::relayoutTabBar()
{
    HiddenFirstTabBar *htb = qobject_cast<HiddenFirstTabBar*>(tabBar());
    if (htb) {
        htb->refreshLayout();
    } else {
        tabBar()->updateGeometry();
        tabBar()->update();
    }
}

void RowTab::showEvent(QShowEvent *event)
{
    QTabWidget::showEvent(event);

    if (!m_initialGeometryApplied) {
        m_initialGeometryApplied = true;
        applyActiveGeometry(m_isActive);
    }
}

void RowTab::setCurrentIndex(int index)
{
    QTabWidget::setCurrentIndex(index);
}

void RowTab::setCurrentWidget(QWidget *widget)
{
    QTabWidget::setCurrentWidget(widget);
}

bool RowTab::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == tabBar() && event->type() == QEvent::MouseButtonPress) {
        QMouseEvent *me = static_cast<QMouseEvent *>(event);
        if (me->button() == Qt::LeftButton) {
            const int index = tabBar()->tabAt(me->pos());
            if (index > 0)
                emit tabBarClicked(index);
        }
    }
    return QTabWidget::eventFilter(obj, event);
}

void RowTab::forceStyleUpdate()
{
    if (m_placeholderInstalled) {
        QTabWidget::setCurrentIndex(0);
    }
    // Force a style repolish to clear hover/active states
    style()->unpolish(this);
    style()->polish(this);
    update();
}


void RowTab::onCurrentChanged(int index)      { emit currentChanged(index); }
void RowTab::onTabBarClicked(int index)       { emit tabBarClicked(index); }
void RowTab::onTabBarDoubleClicked(int index) { emit tabBarDoubleClicked(index); }
void RowTab::onTabCloseRequested(int index)   { emit tabCloseRequested(index); }
