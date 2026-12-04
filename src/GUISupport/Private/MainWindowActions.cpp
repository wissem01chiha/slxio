// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#include "MainWindowActions.h"

#include <QComboBox>
#include <QFileDialog>
#include <QFrame>
#include <QLineEdit>
#include <QPushButton>
#include <QStatusBar>
#include <QWidget>
#include <utility>

MainWindowActions::MainWindowActions(QWidget* window, QStatusBar* statusBar)
    : m_window(window), m_statusBar(statusBar)
{
}

void MainWindowActions::ConfigureTemplateFilter(QLineEdit* searchInput,
                                                QComboBox* categoryFilter,
                                                QPushButton* showMore,
                                                QVector<QFrame*> cards,
                                                QVector<TemplateInfo> templates)
{
    m_searchInput = searchInput;
    m_categoryFilter = categoryFilter;
    m_showMore = showMore;
    m_cards = std::move(cards);
    m_templates = std::move(templates);
}

void MainWindowActions::OpenModel()
{
    const QString filePath =
        QFileDialog::getOpenFileName(m_window,
                                     tr("Open Simulink Model"),
                                     QString(),
                                     tr("Simulink Models (*.slx *.mdl);;All Files (*)"));

    if (!filePath.isEmpty() && m_statusBar)
    {
        m_statusBar->showMessage(tr("Selected: %1").arg(filePath));
    }
}

void MainWindowActions::FilterTemplates()
{
    if (!m_searchInput || !m_categoryFilter || !m_showMore)
    {
        return;
    }

    const QString query = m_searchInput->text().trimmed();
    const QString category = m_categoryFilter->currentText();
    const bool expanded = m_showMore->property("expanded").toBool();

    for (int i = 0; i < m_cards.size(); ++i)
    {
        const bool matchesText =
            query.isEmpty() || m_templates.at(i).title.contains(query, Qt::CaseInsensitive);
        const bool matchesCategory =
            m_categoryFilter->currentIndex() == 0 || m_templates.at(i).category == category;
        const bool isInExpandedSection = i < 8 || expanded;
        m_cards.at(i)->setVisible(matchesText && matchesCategory && isInExpandedSection);
    }
}

void MainWindowActions::ToggleTemplateExpansion()
{
    if (!m_showMore)
    {
        return;
    }

    const bool expanded = !m_showMore->property("expanded").toBool();
    m_showMore->setProperty("expanded", expanded);
    m_showMore->setText(expanded ? tr("Show less") : tr("Show more"));
    FilterTemplates();
}
