#include "FluCompleterMenu.h"
#include "FluAction.h"
#include "FluAutoSuggestBox.h"
#include <QKeyEvent>
#include <QStyle>

FluCompleterMenu::FluCompleterMenu(FluAutoSuggestBox* autoSuggestBox, QWidget* parent /*= nullptr*/) : FluCompleterMenu("", FluAwesomeType::None, parent)
{
    m_autoSuggestBox = autoSuggestBox;
    installEventFilter(this);
    setMenuItemHeight(26);
}

FluCompleterMenu::FluCompleterMenu(QString title, FluAwesomeType iconType, QWidget* parent /*= nullptr*/) : FluPMenu(title, parent)
{
    Q_UNUSED(iconType);
}

void FluCompleterMenu::updateActions(std::vector<QString> keys)
{
    clear();
    for (auto key : keys)
    {
        auto action = new FluAction(key);
        addAction(action);
    }
}

void FluCompleterMenu::popup(QPoint pos)
{
    if (actions().isEmpty())
    {
        close();
        return;
    }

    if (sizeHint().width() < m_autoSuggestBox->width())
    {
        setMinimumWidth(m_autoSuggestBox->width());
        adjustSize();
    }

    setFocusPolicy(Qt::NoFocus);
    exec(pos);
}

bool FluCompleterMenu::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() != QEvent::KeyPress)
        return FluPMenu::eventFilter(watched, event);

    m_autoSuggestBox->hockEvent(event);

    QKeyEvent* keyEvent = (QKeyEvent*)event;
    if (keyEvent->key() == Qt::Key_Escape)
    {
        close();
    }
    else if ((keyEvent->key() == Qt::Key_Return || keyEvent->key() == Qt::Key_Enter) && activeAction() != nullptr)
    {
        activeAction()->trigger();
        close();
    }

    return FluPMenu::eventFilter(watched, event);
}
