/*
 * Copyright 2025-2026 Wissem Chiha
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#pragma once

#include <QObject>
#include <QString>
#include <QVector>

class QComboBox;
class QFrame;
class QLineEdit;
class QPushButton;
class QStatusBar;
class QWidget;

struct TemplateInfo
{
    QString title;
    QString category;
};

class MainWindowActions : public QObject
{
    Q_OBJECT

public:
    MainWindowActions(QWidget* window, QStatusBar* statusBar);

    void ConfigureTemplateFilter(QLineEdit* searchInput,
                                 QComboBox* categoryFilter,
                                 QPushButton* showMore,
                                 QVector<QFrame*> cards,
                                 QVector<TemplateInfo> templates);

public slots:
    void OpenModel();
    void FilterTemplates();
    void ToggleTemplateExpansion();

private:
    QWidget* m_window;
    QStatusBar* m_statusBar;
    QLineEdit* m_searchInput = nullptr;
    QComboBox* m_categoryFilter = nullptr;
    QPushButton* m_showMore = nullptr;
    QVector<QFrame*> m_cards;
    QVector<TemplateInfo> m_templates;
};
