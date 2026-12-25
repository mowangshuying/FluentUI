#pragma once

#include "FluPMenu.h"
#include "../utils/FluUtils.h"

class FluIndicatorRoundMenu : public FluPMenu
{
    Q_OBJECT
  public:
    FluIndicatorRoundMenu(QWidget* parent = nullptr);

    FluIndicatorRoundMenu(QString title, FluAwesomeType iconType, QWidget* parent = nullptr);

    void popup(QPoint pos);
};
