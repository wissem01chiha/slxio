// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#include "MainWindowPrivate.h"

#include "mainwindow.h"
#include "MainWindowActions.h"
#include "MainWindowBuilder.h"
#include "ui_mainwindow.h"

MainWindowPrivate::MainWindowPrivate(MainWindow* window)
    : m_ui(new Ui::MainWindow), m_actions(nullptr)
{
    m_ui->setupUi(window);
    m_actions = new MainWindowActions(window, m_ui->statusbar);
    MainWindowBuilder::Build(window, m_ui->centralwidget, m_actions);
}

MainWindowPrivate::~MainWindowPrivate()
{
    delete m_actions;
    delete m_ui;
}
