// SPDX-FileCopyrightText: 2025-2026 Wissem Chiha
// SPDX-License-Identifier: Apache-2.0

#include "MainWindowBuilder.h"

#include <QMainWindow>
#include <QWidget>

#include "DiagramPreview.h"
#include "MainWindowActions.h"

#include <QComboBox>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QStackedWidget>
#include <QStyle>
#include <QTabBar>
#include <QToolButton>
#include <QVBoxLayout>

namespace
{

    QFrame* CreateTemplateCard(const TemplateInfo& info, int variant)
    {
        auto* card = new QFrame;
        card->setObjectName("templateCard");
        card->setFrameShape(QFrame::StyledPanel);
        card->setStyleSheet(
            "QFrame#templateCard { background: white; border: 1px solid #c8c8c8; }"
            "QLabel#templateTitle { background: #f4f4f4; border-top: 1px solid #c8c8c8;"
            " padding: 7px 10px; font-weight: normal; }");
        card->setAccessibleName(info.title);

        auto* layout = new QVBoxLayout(card);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);
        layout->addWidget(new DiagramPreview(variant, card));

        auto* title = new QLabel(info.title, card);
        title->setObjectName("templateTitle");
        layout->addWidget(title);
        return card;
    }

    QWidget* CreateMessagePage(const QString& heading, const QString& message)
    {
        auto* page = new QWidget;
        auto* layout = new QVBoxLayout(page);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(12);

        auto* title = new QLabel(heading, page);
        title->setStyleSheet("font-size: 18pt; color: #004073; font-weight: 600;");
        auto* description = new QLabel(message, page);
        description->setWordWrap(true);
        description->setStyleSheet("color: #666666;");
        layout->addWidget(title);
        layout->addWidget(description);
        layout->addStretch();
        return page;
    }

} // namespace

void MainWindowBuilder::Build(QMainWindow* window,
                              QWidget* centralWidget,
                              MainWindowActions* actions)
{
    window->setWindowTitle(QMainWindow::tr("Simcraft Start Page"));
    window->setMinimumSize(900, 600);
    window->resize(1280, 760);

    auto* rootLayout = new QVBoxLayout(centralWidget);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    auto* header = new QWidget(centralWidget);
    header->setObjectName("header");
    header->setFixedHeight(66);
    header->setStyleSheet("#header { background: #004073; }");
    auto* headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(24, 0, 20, 0);
    headerLayout->setSpacing(0);

    auto* brand = new QLabel(QMainWindow::tr("Simcraft"), header);
    brand->setStyleSheet("color: white; font-size: 30pt; font-weight: 600; letter-spacing: 1px;");
    brand->setMinimumWidth(255);
    headerLayout->addWidget(brand);

    auto* tabBar = new QTabBar(header);
    tabBar->setExpanding(false);
    tabBar->setDrawBase(false);
    tabBar->addTab(QMainWindow::tr("New"));
    tabBar->addTab(QMainWindow::tr("Examples"));
    tabBar->addTab(QMainWindow::tr("Learn"));
    tabBar->setStyleSheet("QTabBar::tab { background: #e3e3e3; color: #444444; min-width: 115px;"
                          " padding: 12px 18px; margin-right: 5px; border-top-left-radius: 7px;"
                          " border-top-right-radius: 7px; }"
                          "QTabBar::tab:selected { background: white; color: #004073; }"
                          "QTabBar::tab:hover:!selected { background: #f2f2f2; }");
    headerLayout->addWidget(tabBar, 0, Qt::AlignBottom);
    headerLayout->addStretch();
    rootLayout->addWidget(header);

    auto* body = new QWidget(centralWidget);
    auto* bodyLayout = new QHBoxLayout(body);
    bodyLayout->setContentsMargins(0, 0, 0, 0);
    bodyLayout->setSpacing(0);

    auto* sidebar = new QWidget(body);
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(255);
    sidebar->setStyleSheet("#sidebar { background: #f3f3f3; border-right: 1px solid #c8c8c8; }");
    auto* sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(20, 22, 18, 18);
    sidebarLayout->setSpacing(12);

    auto* openButton = new QPushButton(window->style()->standardIcon(QStyle::SP_DialogOpenButton),
                                       QMainWindow::tr("Open a model..."),
                                       sidebar);
    openButton->setIconSize(QSize(20, 20));
    openButton->setMinimumHeight(42);
    openButton->setCursor(Qt::PointingHandCursor);
    openButton->setStyleSheet(
        "QPushButton { text-align: left; padding: 6px 10px; border: 1px solid #c8c8c8;"
        " border-radius: 3px; background: white; color: #004073; }"
        "QPushButton:hover { background: #e6eff6; border-color: #004073; }"
        "QPushButton:pressed { background: #d3e2ef; }");
    sidebarLayout->addWidget(openButton);
    QObject::connect(openButton, &QPushButton::clicked, actions, &MainWindowActions::OpenModel);

    auto* recentHeading = new QLabel(QMainWindow::tr("Recent"), sidebar);
    recentHeading->setStyleSheet("font-size: 12pt; font-weight: 600; margin-top: 10px;");
    sidebarLayout->addWidget(recentHeading);

    auto* recentMessage =
        new QLabel(QMainWindow::tr("Recently opened models will appear here."), sidebar);
    recentMessage->setWordWrap(true);
    recentMessage->setStyleSheet("color: #777777;");
    sidebarLayout->addWidget(recentMessage);

    auto* learnHeading = new QLabel(QMainWindow::tr("Learn"), sidebar);
    learnHeading->setStyleSheet("font-size: 12pt; font-weight: 600; margin-top: 12px;");
    sidebarLayout->addWidget(learnHeading);
    sidebarLayout->addWidget(new QLabel(QMainWindow::tr("Simcraft quick start"), sidebar));
    sidebarLayout->addWidget(new QLabel(QMainWindow::tr("Documentation"), sidebar));
    sidebarLayout->addStretch();
    bodyLayout->addWidget(sidebar);

    auto* mainArea = new QWidget(body);
    auto* mainLayout = new QVBoxLayout(mainArea);
    mainLayout->setContentsMargins(24, 18, 24, 16);
    mainLayout->setSpacing(16);

    auto* searchLayout = new QHBoxLayout;
    searchLayout->setSpacing(8);
    auto* searchInput = new QLineEdit(mainArea);
    searchInput->setPlaceholderText(QMainWindow::tr("Search templates"));
    auto* categoryFilter = new QComboBox(mainArea);
    categoryFilter->addItem(QMainWindow::tr("All"));
    categoryFilter->addItem(QMainWindow::tr("Models"));
    categoryFilter->addItem(QMainWindow::tr("Libraries"));
    categoryFilter->addItem(QMainWindow::tr("Projects"));
    categoryFilter->setMinimumWidth(125);
    auto* searchButton = new QPushButton(QMainWindow::tr("Search"), mainArea);
    searchButton->setStyleSheet("background: #004073; color: white; border-color: #004073;");
    searchLayout->addWidget(searchInput, 1);
    searchLayout->addWidget(categoryFilter);
    searchLayout->addWidget(searchButton);
    mainLayout->addLayout(searchLayout);

    auto* pages = new QStackedWidget(mainArea);
    auto* newPage = new QWidget(pages);
    auto* newPageLayout = new QVBoxLayout(newPage);
    newPageLayout->setContentsMargins(0, 0, 0, 0);
    newPageLayout->setSpacing(8);

    auto* sectionHeading = new QToolButton(newPage);
    sectionHeading->setText(QMainWindow::tr("Simcraft templates"));
    sectionHeading->setArrowType(Qt::DownArrow);
    sectionHeading->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    sectionHeading->setStyleSheet("QToolButton { border: none; color: #004073; font-size: 12pt; }");
    newPageLayout->addWidget(sectionHeading, 0, Qt::AlignLeft);

    auto* scrollArea = new QScrollArea(newPage);
    scrollArea->setWidgetResizable(true);
    auto* cardContainer = new QWidget(scrollArea);
    auto* cardGrid = new QGridLayout(cardContainer);
    cardGrid->setContentsMargins(0, 4, 0, 4);
    cardGrid->setHorizontalSpacing(16);
    cardGrid->setVerticalSpacing(16);

    const QVector<TemplateInfo> templates = {
        {QMainWindow::tr("Blank Model"), QMainWindow::tr("Models")},
        {QMainWindow::tr("Blank Subsystem"), QMainWindow::tr("Models")},
        {QMainWindow::tr("Blank Library"), QMainWindow::tr("Libraries")},
        {QMainWindow::tr("Blank Project"), QMainWindow::tr("Projects")},
        {QMainWindow::tr("Import Folder"), QMainWindow::tr("Projects")},
        {QMainWindow::tr("Clone Repository"), QMainWindow::tr("Projects")},
        {QMainWindow::tr("Browse Examples"), QMainWindow::tr("Models")},
        {QMainWindow::tr("Custom Template"), QMainWindow::tr("Models")},
        {QMainWindow::tr("Control System"), QMainWindow::tr("Models")},
        {QMainWindow::tr("Signal Processing"), QMainWindow::tr("Models")},
        {QMainWindow::tr("Reusable Components"), QMainWindow::tr("Libraries")},
        {QMainWindow::tr("Workspace Project"), QMainWindow::tr("Projects")}};

    QVector<QFrame*> cards;
    cards.reserve(templates.size());
    for (int i = 0; i < templates.size(); ++i)
    {
        auto* card = CreateTemplateCard(templates.at(i), i);
        cards.append(card);
        cardGrid->addWidget(card, i / 4, i % 4);
    }
    for (int column = 0; column < 4; ++column)
    {
        cardGrid->setColumnStretch(column, 1);
    }
    scrollArea->setWidget(cardContainer);
    newPageLayout->addWidget(scrollArea, 1);

    auto* showMore = new QPushButton(QMainWindow::tr("Show more"), newPage);
    showMore->setStyleSheet(
        "QPushButton { border: none; color: #004073; text-align: left; padding: 0; }");
    showMore->setProperty("expanded", false);
    newPageLayout->addWidget(showMore, 0, Qt::AlignLeft);
    pages->addWidget(newPage);
    pages->addWidget(CreateMessagePage(
        QMainWindow::tr("Examples"), QMainWindow::tr("Example projects will be available here.")));
    pages->addWidget(CreateMessagePage(
        QMainWindow::tr("Learn"),
        QMainWindow::tr("Guides and learning resources will be available here.")));
    mainLayout->addWidget(pages, 1);
    bodyLayout->addWidget(mainArea, 1);
    rootLayout->addWidget(body, 1);

    QObject::connect(tabBar, &QTabBar::currentChanged, pages, &QStackedWidget::setCurrentIndex);
    actions->ConfigureTemplateFilter(searchInput, categoryFilter, showMore, cards, templates);
    QObject::connect(
        showMore, &QPushButton::clicked, actions, &MainWindowActions::ToggleTemplateExpansion);
    QObject::connect(
        searchInput, &QLineEdit::textChanged, actions, &MainWindowActions::FilterTemplates);
    QObject::connect(categoryFilter,
                     QOverload<int>::of(&QComboBox::currentIndexChanged),
                     actions,
                     &MainWindowActions::FilterTemplates);
    QObject::connect(
        searchButton, &QPushButton::clicked, actions, &MainWindowActions::FilterTemplates);
    actions->FilterTemplates();
}
