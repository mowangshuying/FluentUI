#pragma once

#include "FluAEmptyPage.h"
#include "../utils/FluUtils.h"
#include "../controls/FluDisplayBox.h"
#include "../controls/FluPMenu.h"
#include "../controls/FluPMenuBar.h"
#include "../controls/FluVScrollView.h"

class FluMenuBarPage : public FluAEmptyPage
{
    Q_OBJECT
  public:
    FluMenuBarPage(QWidget* parent = nullptr);

    void addSimpleMenuBar();

    void addMenuBarWithAccelerators();

  public slots:
    void onThemeChanged();

  protected:
};
