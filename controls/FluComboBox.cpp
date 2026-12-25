#include "FluComboBox.h"
#include <QKeyEvent>
#include <QApplication>

FluComboBox::FluComboBox(QWidget* parent /*= nullptr*/) : FluWidget(parent)
{
    m_textAwesomeType = FluAwesomeType::None;
    m_currentIndex = -1;
    m_editable = false;
    m_chevronRotation = 0;

    m_hMainLayout = new QHBoxLayout;
    m_hMainLayout->setContentsMargins(3, 3, 3, 3);
    m_hMainLayout->setSpacing(0);

    setLayout(m_hMainLayout);

    m_textBtn = new QPushButton;
    m_iconBtn = new QPushButton;

    m_textBtn->setObjectName("textBtn");
    m_iconBtn->setObjectName("iconBtn");

    m_iconBtn->setFixedSize(24, 24);
    m_textBtn->setFixedHeight(24);

    m_iconBtn->setIcon(FluIconUtils::getFluentIcon(FluAwesomeType::ChevronDown));

    m_hMainLayout->addWidget(m_textBtn, 1);
    m_hMainLayout->addSpacing(3);
    m_hMainLayout->addWidget(m_iconBtn);
    setFixedHeight(30);

    setFocusPolicy(Qt::StrongFocus);

    m_menu = new FluIndicatorRoundMenu("", FluAwesomeType::None, this);

    m_chevronAni = new QPropertyAnimation(this, "chevronRotation", this);
    m_chevronAni->setDuration(200);
    m_chevronAni->setEasingCurve(QEasingCurve::OutQuad);

    connect(m_textBtn, &QPushButton::clicked, [=](bool) { emit clicked(); });
    connect(m_iconBtn, &QPushButton::clicked, [=](bool) { emit clicked(); });
    connect(this, &FluComboBox::clicked, [=]() {
        if (m_menu->actions().isEmpty())
            return;

        QPoint leftBottomPos = rect().bottomLeft();
        leftBottomPos = mapToGlobal(leftBottomPos);
        leftBottomPos.setY(leftBottomPos.y() + 1);

        if (m_currentIndex >= 0 && m_currentIndex < m_menu->actions().size())
        {
            m_menu->setActiveAction(m_menu->actions().at(m_currentIndex));
        }

        startChevronAnimation(true);
        m_menu->popup(leftBottomPos);
    });

    connect(m_menu, &FluIndicatorRoundMenu::triggered, [=](QAction* action) {
        int nIndex = m_menu->actions().indexOf(action);
        if (nIndex < 0)
            return;

        setCurrentIndex(nIndex);
        startChevronAnimation(false);
    });

    connect(m_menu, &FluIndicatorRoundMenu::aboutToHide, [=]() { startChevronAnimation(false); });

    onThemeChanged();
}

QPushButton* FluComboBox::getTextBtn()
{
    return m_textBtn;
}

QPushButton* FluComboBox::getIconBtn()
{
    return m_iconBtn;
}

int FluComboBox::count() const
{
    return m_menu->actions().size();
}

int FluComboBox::currentIndex() const
{
    return m_currentIndex;
}

void FluComboBox::setCurrentIndex(int index)
{
    if (index < -1 || index >= m_menu->actions().size())
        return;
    if (m_currentIndex == index)
        return;
    m_currentIndex = index;
    updateText();
    if (m_currentIndex >= 0 && m_currentIndex < m_menu->actions().size())
        m_menu->setActiveAction(m_menu->actions().at(m_currentIndex));
    emit currentIndexChanged(m_currentIndex);
    emit currentTextChanged(currentText());
}

QString FluComboBox::currentText() const
{
    if (m_currentIndex >= 0 && m_currentIndex < m_menu->actions().size())
    {
        return m_menu->actions()[m_currentIndex]->text();
    }
    return QString();
}

QString FluComboBox::itemText(int index) const
{
    if (index < 0 || index >= m_menu->actions().size())
        return QString();
    return m_menu->actions()[index]->text();
}

QIcon FluComboBox::itemIcon(int index) const
{
    if (index < 0 || index >= m_menu->actions().size())
        return QIcon();
    return m_menu->actions()[index]->icon();
}

bool FluComboBox::isItemEnabled(int index) const
{
    if (index < 0 || index >= m_menu->actions().size())
        return false;
    return m_menu->actions()[index]->isEnabled();
}

QString FluComboBox::itemToolTip(int index) const
{
    if (index < 0 || index >= m_menu->actions().size())
        return QString();
    return m_menu->actions()[index]->toolTip();
}

bool FluComboBox::isEditable() const
{
    return m_editable;
}

bool FluComboBox::isEnabled() const
{
    return QWidget::isEnabled();
}

QString FluComboBox::placeholderText() const
{
    return m_placeholderText;
}

void FluComboBox::setIcon(FluAwesomeType type)
{
    m_textAwesomeType = type;
    m_textBtn->setIconSize(QSize(18, 18));
    m_textBtn->setIcon(FluIconUtils::getFluentIconPixmap(type, FluThemeUtils::getUtils()->getTheme()));
}

void FluComboBox::setText(QString text)
{
    m_textBtn->setText(text);
}

void FluComboBox::addItem(QString text)
{
    addTextItem(text);
}

void FluComboBox::addItem(FluAwesomeType type, QString text)
{
    addIconTextItem(type, text);
}

void FluComboBox::addItem(QIcon icon, QString text)
{
    auto action = new FluAction(text);
    action->setIcon(icon);
    m_menu->addAction(action);
    if (m_menu->actions().size() == 1)
    {
        m_currentIndex = 0;
        updateText();
    }
}

void FluComboBox::addTextItem(QString text)
{
    m_menu->addAction(new FluAction(text));
    if (m_menu->actions().size() == 1)
    {
        m_currentIndex = 0;
        updateText();
    }
}

void FluComboBox::addIconTextItem(FluAwesomeType type, QString text)
{
    m_menu->addAction(new FluAction(type, text));
    if (m_menu->actions().size() == 1)
    {
        m_currentIndex = 0;
        updateText();
    }
}

void FluComboBox::insertItem(int index, QString text)
{
    if (index < 0 || index > m_menu->actions().size())
        return;

    QString oldText = currentText();

    if (index == m_menu->actions().size())
    {
        m_menu->addAction(new FluAction(text));
        if (m_menu->actions().size() == 1)
        {
            m_currentIndex = 0;
            updateText();
        }
    }
    else
    {
        auto before = m_menu->actions()[index];
        auto action = new FluAction(text);
        m_menu->insertAction(before, action);

        if (m_currentIndex >= index)
            m_currentIndex++;

        updateText();
    }

    QString newText = currentText();
    if (newText != oldText)
        emit currentTextChanged(newText);
}

void FluComboBox::insertItem(int index, FluAwesomeType type, QString text)
{
    if (index < 0 || index > m_menu->actions().size())
        return;

    QString oldText = currentText();

    if (index == m_menu->actions().size())
    {
        m_menu->addAction(new FluAction(type, text));
        if (m_menu->actions().size() == 1)
        {
            m_currentIndex = 0;
            updateText();
        }
    }
    else
    {
        auto before = m_menu->actions()[index];
        auto action = new FluAction(type, text);
        m_menu->insertAction(before, action);

        if (m_currentIndex >= index)
            m_currentIndex++;

        updateText();
    }

    QString newText = currentText();
    if (newText != oldText)
        emit currentTextChanged(newText);
}

void FluComboBox::removeItem(int index)
{
    if (index < 0 || index >= m_menu->actions().size())
        return;

    QString oldText = currentText();

    auto action = m_menu->actions()[index];
    m_menu->removeAction(action);

    if (m_menu->actions().isEmpty())
    {
        m_currentIndex = -1;
    }
    else if (m_currentIndex == index)
    {
        m_currentIndex = qMin(index, m_menu->actions().size() - 1);
    }
    else if (m_currentIndex > index)
    {
        m_currentIndex--;
    }

    updateText();

    QString newText = currentText();
    if (newText != oldText)
        emit currentTextChanged(newText);
}

void FluComboBox::clear()
{
    QString oldText = currentText();
    m_menu->clear();
    m_currentIndex = -1;
    updateText();

    QString newText = currentText();
    if (newText != oldText)
        emit currentTextChanged(newText);
}

void FluComboBox::setItemText(int index, const QString& text)
{
    if (index < 0 || index >= m_menu->actions().size())
        return;

    m_menu->actions()[index]->setText(text);

    if (index == m_currentIndex)
    {
        updateText();
        emit currentTextChanged(text);
    }
}

void FluComboBox::setItemIcon(int index, const QIcon& icon)
{
    if (index < 0 || index >= m_menu->actions().size())
        return;

    m_menu->actions()[index]->setIcon(icon);
}

void FluComboBox::addItems(const QStringList& texts)
{
    for (const QString& text : texts)
        addItem(text);
}

int FluComboBox::findText(const QString& text) const
{
    for (int i = 0; i < m_menu->actions().size(); i++)
    {
        if (m_menu->actions()[i]->text() == text)
            return i;
    }
    return -1;
}

void FluComboBox::setMaxVisibleItems(int num)
{
    // FluPMenu（标准 QMenu 样式）不支持 FluRoundMenu 时代的 maxVisibleItems 功能，保留 API 兼容。
    Q_UNUSED(num);
}

void FluComboBox::setPlaceholderText(const QString& text)
{
    if (m_placeholderText == text)
        return;

    m_placeholderText = text;
    updateText();
}

void FluComboBox::setEditable(bool editable)
{
    // 仅保存标志，未实现内嵌编辑（完整编辑功能超出当前范围）
    m_editable = editable;
}

void FluComboBox::setEnabled(bool enabled)
{
    QWidget::setEnabled(enabled);
    m_textBtn->setEnabled(enabled);
    m_iconBtn->setEnabled(enabled);
}

void FluComboBox::setItemEnabled(int index, bool enabled)
{
    if (index < 0 || index >= m_menu->actions().size())
        return;
    m_menu->actions()[index]->setEnabled(enabled);
}

void FluComboBox::setItemToolTip(int index, const QString& tooltip)
{
    if (index < 0 || index >= m_menu->actions().size())
        return;
    m_menu->actions()[index]->setToolTip(tooltip);
}

void FluComboBox::updateText()
{
    if (m_currentIndex >= 0 && m_currentIndex < m_menu->actions().size())
    {
        m_textBtn->setText(m_menu->actions()[m_currentIndex]->text());
        m_textBtn->setProperty("isPlaceholder", false);
        m_textBtn->style()->polish(m_textBtn);
    }
    else if (!m_placeholderText.isEmpty())
    {
        m_textBtn->setText(m_placeholderText);
        m_textBtn->setProperty("isPlaceholder", true);
        m_textBtn->style()->polish(m_textBtn);
    }
    else
    {
        m_textBtn->setText(QString());
        m_textBtn->setProperty("isPlaceholder", false);
        m_textBtn->style()->polish(m_textBtn);
    }
}

void FluComboBox::startChevronAnimation(bool expand)
{
    m_chevronAni->stop();
    m_chevronAni->setStartValue(m_chevronRotation);
    m_chevronAni->setEndValue(expand ? 180.0 : 0.0);
    m_chevronAni->start();
}

void FluComboBox::mouseReleaseEvent(QMouseEvent* e)
{
    QWidget::mouseReleaseEvent(e);
    emit clicked();
}

void FluComboBox::paintEvent(QPaintEvent* event)
{
    QStyleOption opt;
    opt.initFrom(this);
    QPainter painter(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &painter, this);
}

void FluComboBox::keyPressEvent(QKeyEvent* e)
{
    switch (e->key())
    {
        case Qt::Key_Up:
        {
            int newIndex = m_currentIndex - 1;
            if (newIndex < 0)
                newIndex = m_menu->actions().size() - 1;
            if (newIndex >= 0)
                setCurrentIndex(newIndex);
            e->accept();
            break;
        }
        case Qt::Key_Down:
        {
            int newIndex = m_currentIndex + 1;
            if (newIndex >= m_menu->actions().size())
                newIndex = 0;
            if (m_menu->actions().size() > 0)
                setCurrentIndex(newIndex);
            e->accept();
            break;
        }
        case Qt::Key_Return:
        case Qt::Key_Enter:
        {
            if (!m_menu->actions().isEmpty())
            {
                QPoint leftBottomPos = rect().bottomLeft();
                leftBottomPos = mapToGlobal(leftBottomPos);
                leftBottomPos.setY(leftBottomPos.y() + 1);
                startChevronAnimation(true);
                m_menu->popup(leftBottomPos);
            }
            e->accept();
            break;
        }
        case Qt::Key_Escape:
        {
            m_menu->close();
            startChevronAnimation(false);
            e->accept();
            break;
        }
        default:
            QWidget::keyPressEvent(e);
    }
}

qreal FluComboBox::chevronRotation() const
{
    return m_chevronRotation;
}

void FluComboBox::setChevronRotation(qreal rotation)
{
    if (qFuzzyCompare(m_chevronRotation, rotation))
        return;

    m_chevronRotation = rotation;

    if (m_chevronPixmap.isNull())
        m_chevronPixmap = FluIconUtils::getFluentIconPixmap(FluAwesomeType::ChevronDown, FluThemeUtils::getUtils()->getTheme());

    QTransform transform;
    transform.rotate(rotation);
    QPixmap rotatedPixmap = m_chevronPixmap.transformed(transform, Qt::SmoothTransformation);

    m_iconBtn->setIcon(rotatedPixmap);
    emit chevronRotationChanged(rotation);
}

void FluComboBox::onThemeChanged()
{
    m_chevronPixmap = QPixmap();
    m_iconBtn->setIcon(FluIconUtils::getFluentIcon(FluAwesomeType::ChevronDown, FluThemeUtils::getUtils()->getTheme()));
    if (m_textAwesomeType != FluAwesomeType::None)
        m_textBtn->setIcon(FluIconUtils::getFluentIcon(m_textAwesomeType, FluThemeUtils::getUtils()->getTheme()));
    FluStyleSheetUtils::setQssByFileName("FluComboBox.qss", this, FluThemeUtils::getUtils()->getTheme());
}
