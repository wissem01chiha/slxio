// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <QVector>

class MainWindowActions;
class QMainWindow;
class QWidget;

QT_BEGIN_NAMESPACE
namespace Ui
{
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindowBuilder
{
public:
    static void Build(QMainWindow* window, QWidget* centralWidget, MainWindowActions* actions);
};
