#pragma once

#include "FluCommandBarItem.h"
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include "../utils/FluUtils.h"
#include "FluPMenu.h"

class FluCommandBarIconTextItem : public FluCommandBarItem
{
    Q_OBJECT

  public:
    FluCommandBarIconTextItem(QWidget* parent = nullptr);

    FluCommandBarIconTextItem(FluAwesomeType type, QString text, QWidget* parent = nullptr);

    FluPMenu* getRoundMenu()
    {
        return m_roundMenu;
    }

    void setRoundMenu(FluPMenu* menu)
    {
        m_roundMenu = menu;
    }

    void showAtBottomLeft();
    void showAtBottomRight();
    void showAtBottomCenter();

    void mouseReleaseEvent(QMouseEvent* event);

    void paintEvent(QPaintEvent* event);
  signals:
    void clicked();
  public slots:
    void onThemeChanged();

  protected:
    QHBoxLayout* m_mainLayout;
    QPushButton* m_iconButton;
    QLabel* m_textLabel;
    FluAwesomeType m_awesomeType;

    FluPMenu* m_roundMenu;
};
