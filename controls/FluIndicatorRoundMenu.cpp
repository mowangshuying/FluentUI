#include "FluIndicatorRoundMenu.h"

FluIndicatorRoundMenu::FluIndicatorRoundMenu(QWidget* parent) : FluIndicatorRoundMenu("", FluAwesomeType::None, parent)
{
}

FluIndicatorRoundMenu::FluIndicatorRoundMenu(QString title, FluAwesomeType iconType, QWidget* parent) : FluPMenu(title, parent)
{
    Q_UNUSED(iconType);
}

void FluIndicatorRoundMenu::popup(QPoint pos)
{
    if (actions().isEmpty())
    {
        close();
        return;
    }

    auto parentWidget = (QWidget*)parent();
    if (parentWidget != nullptr)
    {
        if (sizeHint().width() < parentWidget->width())
        {
            setMinimumWidth(parentWidget->width());
            adjustSize();
        }
    }

    setFocusPolicy(Qt::NoFocus);
    exec(pos);
}
