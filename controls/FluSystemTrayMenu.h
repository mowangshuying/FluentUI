#pragma once

#include "FluPMenu.h"

class FluSystemTrayMenu : public FluPMenu
{
  public:
    FluSystemTrayMenu(QWidget* parent = nullptr) : FluPMenu(parent)
    {
    }

    FluSystemTrayMenu(QString title, FluAwesomeType iconType = FluAwesomeType::None, QWidget* parent = nullptr) : FluPMenu(title, parent)
    {
    }

  public:
    QSize sizeHint()
    {
        auto margins = layout()->contentsMargins();
        auto sizeH = layout()->sizeHint();

        return QSize(sizeH.width() - margins.right(), sizeH.height() - margins.bottom());
    }
};
