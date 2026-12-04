// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <QtGlobal>

class MainWindow;
class MainWindowActions;

QT_BEGIN_NAMESPACE
namespace Ui
{
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindowPrivate
{
public:
    explicit MainWindowPrivate(MainWindow* window);
    ~MainWindowPrivate();

private:
    Ui::MainWindow* m_ui;
    MainWindowActions* m_actions;
};
