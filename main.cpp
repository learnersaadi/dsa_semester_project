
#include "Rank.h"
#include "Officer.h"
#include "LinkedList.h"
#include "PromotionQueue.h"
#include "UndoStack.h"
#include "Sorting.h"
#include "PromotionHistory.h"

#include <QApplication>
#include <QWidget>
#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QLineEdit>
#include <QStringList>
#include <QInputDialog>
#include <QMessageBox>
#include <QAbstractItemView>
#include <QDir>
#include <QFile>
#include <QStandardPaths>
#include <QTextStream>
#include <QDate>

// Officer rank progression for this academic simulation
QStringList officerRanks = {
    "Sepoy",
    "Lance Naik",
    "Naik",
    "Havildar",
    "Naib Subedar",
    "Subedar",
    "Subedar Major",
    "Second Lieutenant",
    "Lieutenant",
    "Captain",
    "Major",
    "Lieutenant Colonel",
    "Colonel",
    "Brigadier",
    "Major General",
    "Lieutenant General",
    "General"
};

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    LinkedList officers;
    PromotionQueue promotionQueue;
    UndoStack undoStack;
    PromotionUndoStack promotionUndoStack;

    const QString dataDirectory = QStandardPaths::writableLocation(
        QStandardPaths::AppDataLocation
        );
    QDir().mkpath(dataDirectory);
    const QString officerFilePath = dataDirectory + "/officers.txt";
    const QString promotionHistoryPath = dataDirectory + "/promotion_history.txt";
    int approvedPromotions = 0;
    int rejectedPromotions = 0;
    PromotionHistory promotionHistory;

    QFile historyFile(promotionHistoryPath);
    if (historyFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream historyIn(&historyFile);
        while (!historyIn.atEnd())
        {
            const QString line = historyIn.readLine();
            promotionHistory.append(line);
            if (line.startsWith("APPROVED")) ++approvedPromotions;
            else if (line.startsWith("REJECTED")) ++rejectedPromotions;
        }
    }
    auto recordPromotionResult = [&](const QString& result)
    {
        promotionHistory.append(result);
        if (result.startsWith("APPROVED")) ++approvedPromotions;
        else if (result.startsWith("REJECTED")) ++rejectedPromotions;
        QFile file(promotionHistoryPath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text))
        {
            QTextStream out(&file);
            for (const QString& entry : promotionHistory.toStringList()) out << entry << '\n';
        }
    };

    auto saveOfficers = [&]()
    {
        QFile file(officerFilePath);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
            return false;

        QTextStream out(&file);
        for (LinkedList::Node* current = officers.getHead();
             current != nullptr; current = current->next)
        {
            const QByteArray name = current->data.name.toUtf8().toPercentEncoding();
            const QByteArray rank = current->data.rank.toUtf8().toPercentEncoding();
            out << current->data.id << '\t'
                << QString::fromLatin1(name) << '\t'
                << QString::fromLatin1(rank) << '\t'
                << current->data.dateJoined.toString(Qt::ISODate) << '\t'
                << current->data.dateLastPromotion.toString(Qt::ISODate) << '\t'
                << current->data.performanceScore << '\n';
        }
        return out.status() == QTextStream::Ok;
    };

    QFile officerFile(officerFilePath);
    if (officerFile.exists() && officerFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream in(&officerFile);
        while (!in.atEnd())
        {
            const QStringList fields = in.readLine().split('\t');
            if (fields.size() != 3 && fields.size() != 6)
                continue;
            bool idOk = false;
            const int id = fields[0].toInt(&idOk);
            const QString name = QString::fromUtf8(QByteArray::fromPercentEncoding(fields[1].toLatin1()));
            const QString rank = QString::fromUtf8(QByteArray::fromPercentEncoding(fields[2].toLatin1()));
            if (idOk && id > 0 && !name.trimmed().isEmpty() && officerRanks.contains(rank))
            {
                Officer officer{id, name, rank};
                if (fields.size() == 6)
                {
                    officer.dateJoined = QDate::fromString(fields[3], Qt::ISODate);
                    officer.dateLastPromotion = QDate::fromString(fields[4], Qt::ISODate);
                    bool scoreOk = false;
                    officer.performanceScore = fields[5].toDouble(&scoreOk);
                    if (!scoreOk || officer.performanceScore < 0 || officer.performanceScore > 100)
                        officer.performanceScore = 0;
                }
                else
                {
                    // Migration defaults for records saved by the earlier three-field format.
                    officer.dateJoined = QDate::currentDate().addYears(-10);
                    officer.dateLastPromotion = QDate::currentDate().addYears(-5);
                    officer.performanceScore = 75.0;
                }
                officers.addOfficer(officer);
            }
        }
    }
    else
    {
        officers.addOfficer({ 101, "Saad Ahmed", "Captain", QDate(2010, 1, 1), QDate(2023, 1, 1), 90 });
        officers.addOfficer({ 102, "Subhan Naeen", "Major", QDate(2012, 1, 1), QDate(2023, 1, 1), 85 });
        officers.addOfficer({ 103, "Abdul Wahhab", "Lieutenant", QDate(2016, 1, 1), QDate(2023, 1, 1), 75 });
        saveOfficers();
    }

    QWidget window;

    window.setWindowTitle("Pakistan Army Management System");
    window.resize(1100, 700);

    window.setStyleSheet(
        "QWidget { background-color: #F1F3EC; color: #263321; }"
        );

    QHBoxLayout* mainLayout = new QHBoxLayout(&window);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // SIDEBAR

    QWidget* sidebar = new QWidget;
    sidebar->setFixedWidth(220);
    sidebar->setStyleSheet("background-color: #263321;");

    QVBoxLayout* sideLayout = new QVBoxLayout(sidebar);
    sideLayout->setContentsMargins(20, 30, 20, 20);

    QLabel* logo = new QLabel("PAKISTAN ARMY");
    logo->setStyleSheet(
        "color: white; font-size: 21px; font-weight: bold;"
        );

    QLabel* menu = new QLabel("MANAGEMENT");
    menu->setStyleSheet("color: #AAB69B; font-size: 11px;");

    QPushButton* officerButton =
        new QPushButton("Officer Management");

    QPushButton* rankButton =
        new QPushButton("Rank Management");

    QPushButton* promotionButton =
        new QPushButton("Promotion Management");

    QString sidebarButtonStyle =
        "QPushButton {"
        "color: white;"
        "background-color: #34472B;"
        "padding: 12px;"
        "border: none;"
        "border-radius: 6px;"
        "text-align: left;"
        "font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "background-color: #536B42;"
        "}";

    officerButton->setStyleSheet(sidebarButtonStyle);
    rankButton->setStyleSheet(sidebarButtonStyle);
    promotionButton->setStyleSheet(sidebarButtonStyle);

    sideLayout->addWidget(logo);
    sideLayout->addSpacing(35);
    sideLayout->addWidget(menu);
    sideLayout->addWidget(officerButton);
    sideLayout->addWidget(rankButton);
    sideLayout->addWidget(promotionButton);
    sideLayout->addStretch();

    QLabel* footer = new QLabel("DSA PROJECT | C++17");
    footer->setStyleSheet("color: #AAB69B; font-size: 11px;");
    sideLayout->addWidget(footer);

    // MAIN CONTENT

    QWidget* content = new QWidget;

    QVBoxLayout* contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(35, 30, 35, 30);
    contentLayout->setSpacing(18);

    QLabel* heading = new QLabel("Officer Management");
    heading->setStyleSheet(
        "font-size: 27px; font-weight: bold; color: #263321;"
        );

    QLabel* subtitle = new QLabel(
        "Add, search, view, delete, restore and sort officer records."
        );

    subtitle->setStyleSheet("color: #78816F; font-size: 13px;");

    QLabel* countLabel = new QLabel;
    countLabel->setStyleSheet(
        "font-size: 15px; font-weight: bold; color: #34472B;"
        );
    QLabel* dashboardLabel = new QLabel;
    dashboardLabel->setStyleSheet("background-color: #E4E9DC; padding: 10px; border-radius: 6px; color: #34472B; font-weight: bold;");

    // OFFICER BUTTONS

    QHBoxLayout* buttonLayout = new QHBoxLayout;

    QPushButton* addButton = new QPushButton("Add Officer");
    QPushButton* searchButton = new QPushButton("Search Officer");
    QPushButton* deleteButton = new QPushButton("Delete Selected");
    QPushButton* undoButton = new QPushButton("Undo Last Delete");
    QPushButton* showButton = new QPushButton("Show All");
    QPushButton* sortButton = new QPushButton("Sort Officers");

    QString buttonStyle =
        "QPushButton {"
        "background-color: #34472B;"
        "color: white;"
        "padding: 11px;"
        "border: none;"
        "border-radius: 5px;"
        "font-size: 13px;"
        "}"
        "QPushButton:hover {"
        "background-color: #536B42;"
        "}";

    addButton->setStyleSheet(buttonStyle);
    searchButton->setStyleSheet(buttonStyle);
    deleteButton->setStyleSheet(buttonStyle);
    undoButton->setStyleSheet(buttonStyle);
    showButton->setStyleSheet(buttonStyle);
    sortButton->setStyleSheet(buttonStyle);

    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(searchButton);
    buttonLayout->addWidget(deleteButton);
    buttonLayout->addWidget(undoButton);
    buttonLayout->addWidget(showButton);
    buttonLayout->addWidget(sortButton);

    // OFFICER TABLE

    QTableWidget* table = new QTableWidget(0, 6);

    table->setHorizontalHeaderLabels(
        { "Officer ID", "Officer Name", "Army Rank", "Date Joined", "Last Promotion", "Performance" }
        );

    table->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    table->verticalHeader()->setVisible(false);

    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    table->setStyleSheet(
        "QTableWidget {"
        "background-color: white;"
        "border: 1px solid #DDE2D5;"
        "border-radius: 8px;"
        "gridline-color: #E7EADF;"
        "font-size: 13px;"
        "}"
        "QHeaderView::section {"
        "background-color: #34472B;"
        "color: white;"
        "padding: 12px;"
        "border: none;"
        "font-weight: bold;"
        "}"
        );

    // REFRESH OFFICER TABLE

    auto refreshTable = [&]()
    {
        table->setRowCount(0);

        LinkedList::Node* current = officers.getHead();

        while (current != nullptr)
        {
            int row = table->rowCount();
            table->insertRow(row);

            table->setItem(row, 0,
                           new QTableWidgetItem(
                               QString::number(current->data.id)
                               ));

            table->setItem(row, 1,
                           new QTableWidgetItem(current->data.name));

            table->setItem(row, 2,
                           new QTableWidgetItem(current->data.rank));

            table->setItem(row, 3, new QTableWidgetItem(
                current->data.dateJoined.isValid() ? current->data.dateJoined.toString(Qt::ISODate) : "Not set"));
            table->setItem(row, 4, new QTableWidgetItem(
                current->data.dateLastPromotion.isValid() ? current->data.dateLastPromotion.toString(Qt::ISODate) : "Not set"));
            table->setItem(row, 5, new QTableWidgetItem(QString::number(current->data.performanceScore, 'f', 1)));

            current = current->next;
        }

        countLabel->setText(
            "Total Officers: " + QString::number(officers.getCount())
            );
        dashboardLabel->setText(
            "Available Army Ranks: " + QString::number(RankManager().getTotalRanks()) +
            "     Pending Requests: " + QString::number(promotionQueue.getCount()) +
            "     Approved: " + QString::number(approvedPromotions) +
            "     Rejected: " + QString::number(rejectedPromotions));
    };

    // ADD OFFICER

    QObject::connect(addButton, &QPushButton::clicked, [&]()
                     {
                         bool ok;

                         int id = QInputDialog::getInt(
                             &window, "Add Officer",
                             "Enter Officer ID:", 100, 1, 999999, 1, &ok
                             );

                         if (!ok)
                             return;

                         if (officers.findOfficer(id) != nullptr)
                         {
                             QMessageBox::warning(
                                 &window, "Duplicate ID",
                                 "This officer ID already exists."
                                 );
                             return;
                         }

                         QString name = QInputDialog::getText(
                             &window, "Add Officer",
                             "Enter Officer Name:", QLineEdit::Normal, "", &ok
                             );

                         if (!ok)
                             return;

                         if (name.trimmed().isEmpty())
                         {
                             QMessageBox::warning(
                                 &window, "Invalid Name",
                                 "Officer name cannot be empty."
                                 );
                             return;
                         }

                         const QString joinedText = QInputDialog::getText(
                             &window, "Officer Service", "Date joined (YYYY-MM-DD):",
                             QLineEdit::Normal, QDate::currentDate().toString(Qt::ISODate), &ok);
                         if (!ok) return;
                         const QDate joinedDate = QDate::fromString(joinedText, Qt::ISODate);
                         if (!joinedDate.isValid() || joinedDate > QDate::currentDate())
                         {
                             QMessageBox::warning(&window, "Invalid Date", "Enter a valid past or current date in YYYY-MM-DD format.");
                             return;
                         }

                         const QString promotionText = QInputDialog::getText(
                             &window, "Officer Service", "Date of last promotion (YYYY-MM-DD):",
                             QLineEdit::Normal, joinedDate.toString(Qt::ISODate), &ok);
                         if (!ok) return;
                         const QDate promotionDate = QDate::fromString(promotionText, Qt::ISODate);
                         if (!promotionDate.isValid() || promotionDate < joinedDate || promotionDate > QDate::currentDate())
                         {
                             QMessageBox::warning(&window, "Invalid Date", "Last promotion must be a valid date between joining and today.");
                             return;
                         }

                         double performance = QInputDialog::getDouble(
                             &window, "Performance Score", "Enter score (0-100):", 75.0, 0.0, 100.0, 1, &ok);
                         if (!ok) return;

                         QString rank = QInputDialog::getItem(
                             &window, "Select Rank",
                             "Choose Officer Rank:", officerRanks, 0, false, &ok
                             );

                         if (!ok)
                             return;

                         officers.addOfficer({ id, name.trimmed(), rank, joinedDate, promotionDate, performance });
                         saveOfficers();

                         refreshTable();

                         QMessageBox::information(
                             &window, "Success",
                             "Officer added successfully."
                             );
                     });

    // SEARCH OFFICER

    QObject::connect(searchButton, &QPushButton::clicked, [&]()
                     {
                         bool ok;

                         int id = QInputDialog::getInt(
                             &window, "Search Officer",
                             "Enter Officer ID:", 100, 1, 999999, 1, &ok
                             );

                         if (!ok)
                             return;

                         LinkedList::Node* result = officers.findOfficer(id);

                         if (result != nullptr)
                         {
                             refreshTable();

                             for (int row = 0; row < table->rowCount(); row++)
                             {
                                 if (table->item(row, 0)->text() ==
                                     QString::number(id))
                                 {
                                     table->selectRow(row);
                                     table->scrollToItem(table->item(row, 0));
                                     break;
                                 }
                             }

                             QMessageBox::information(
                                 &window, "Officer Found",
                                 "Name: " + result->data.name +
                                     "\nRank: " + result->data.rank
                                 );
                         }
                         else
                         {
                             QMessageBox::warning(
                                 &window, "Not Found",
                                 "No officer exists with this ID."
                                 );
                         }
                     });

    // DELETE OFFICER

    QObject::connect(deleteButton, &QPushButton::clicked, [&]()
                     {
                         int row = table->currentRow();

                         if (row < 0)
                         {
                             QMessageBox::warning(
                                 &window, "Select Officer",
                                 "Please select an officer from the table first."
                                 );
                             return;
                         }

                         int id = table->item(row, 0)->text().toInt();

                         LinkedList::Node* officer = officers.findOfficer(id);

                         if (officer == nullptr)
                             return;

                         Officer deletedOfficer = officer->data;

                         QMessageBox::StandardButton answer =
                             QMessageBox::question(
                                 &window, "Delete Officer",
                                 "Are you sure you want to delete this officer?"
                                 );

                         if (answer == QMessageBox::Yes)
                         {
                             if (!undoStack.push(deletedOfficer))
                             {
                                 QMessageBox::warning(
                                     &window, "Stack Full",
                                     "Undo stack is full. Officer was not deleted."
                                     );
                                 return;
                             }

                             officers.deleteOfficer(id);
                             saveOfficers();
                             refreshTable();

                             QMessageBox::information(
                                 &window, "Deleted",
                                 "Officer deleted successfully.\n"
                                 "You can restore this officer using Undo Last Delete."
                                 );
                         }
                     });

    // UNDO LAST DELETE

    QObject::connect(undoButton, &QPushButton::clicked, [&]()
                     {
                         Officer restoredOfficer;

                         if (!undoStack.pop(restoredOfficer))
                         {
                             QMessageBox::information(
                                 &window, "Nothing to Undo",
                                 "There are no deleted officers to restore."
                                 );
                             return;
                         }

                         if (officers.findOfficer(restoredOfficer.id) != nullptr)
                         {
                             undoStack.push(restoredOfficer);

                             QMessageBox::warning(
                                 &window, "Restore Failed",
                                 "An officer with this ID already exists."
                                 );
                             return;
                         }

                         officers.addOfficer(restoredOfficer);
                         saveOfficers();

                         refreshTable();

                         QMessageBox::information(
                             &window, "Officer Restored",
                             "Officer successfully restored!\n\n"
                             "ID: " + QString::number(restoredOfficer.id) +
                                 "\nName: " + restoredOfficer.name +
                                 "\nRank: " + restoredOfficer.rank
                             );
                     });

    // SORT OFFICERS

    QObject::connect(sortButton, &QPushButton::clicked, [&]()
                     {
                         QStringList options;

                         options << "Officer ID (Ascending)"
                                 << "Officer Name (A-Z)"
                                 << "Army Rank (Hierarchy)";

                         bool ok;

                         QString choice = QInputDialog::getItem(
                             &window,
                             "Sort Officers",
                             "Choose Sorting Method:",
                             options,
                             0,
                             false,
                             &ok
                             );

                         if (!ok)
                             return;

                         if (choice == "Officer ID (Ascending)")
                         {
                             Sorting::sortByID(officers);
                         }
                         else if (choice == "Officer Name (A-Z)")
                         {
                             Sorting::sortByName(officers);
                         }
                         else if (choice == "Army Rank (Hierarchy)")
                         {
                             Sorting::sortByRank(officers, officerRanks);
                         }

                         refreshTable();

                         QMessageBox::information(
                             &window,
                             "Sorting Complete",
                             "Officers have been sorted successfully."
                             );
                     });

    // SHOW ALL OFFICERS

    QObject::connect(showButton, &QPushButton::clicked, [&]()
                     {
                         refreshTable();
                         table->clearSelection();
                     });

    // RANK MANAGEMENT

    QObject::connect(rankButton, &QPushButton::clicked, [&]()
                     {
                         RankManager rankManager;

                         QDialog rankWindow(&window);
                         rankWindow.setWindowTitle("Army Rank Management");
                         rankWindow.resize(650, 550);

                         QVBoxLayout* rankLayout = new QVBoxLayout(&rankWindow);

                         QLabel* rankHeading = new QLabel(
                             "PAKISTAN ARMY RANK HIERARCHY"
                             );

                         rankHeading->setStyleSheet(
                             "font-size: 21px;"
                             "font-weight: bold;"
                             "color: #34472B;"
                             "padding: 10px;"
                             );

                         QLabel* rankCount = new QLabel(
                             "Total Ranks: " +
                             QString::number(rankManager.getTotalRanks())
                             );

                         QTableWidget* rankTable = new QTableWidget(
                             rankManager.getTotalRanks(), 3
                             );

                         rankTable->setHorizontalHeaderLabels(
                             { "Level", "Rank Name", "Minimum Service (Years)" }
                             );

                         rankTable->horizontalHeader()->setSectionResizeMode(
                             QHeaderView::Stretch
                             );

                         rankTable->verticalHeader()->setVisible(false);

                         rankTable->setEditTriggers(
                             QAbstractItemView::NoEditTriggers
                             );

                         rankTable->setStyleSheet(
                             "QTableWidget {"
                             "background-color: white;"
                             "border: 1px solid #DDE2D5;"
                             "font-size: 13px;"
                             "}"
                             "QHeaderView::section {"
                             "background-color: #34472B;"
                             "color: white;"
                             "padding: 10px;"
                             "font-weight: bold;"
                             "}"
                             );

                         for (int i = 0; i < rankManager.getTotalRanks(); i++)
                         {
                             Rank rank = rankManager.getRank(i);

                             rankTable->setItem(
                                 i, 0,
                                 new QTableWidgetItem(
                                     QString::number(rank.level)
                                     )
                                 );

                             rankTable->setItem(
                                 i, 1,
                                 new QTableWidgetItem(rank.name)
                                 );
                             rankTable->setItem(i, 2, new QTableWidgetItem(QString::number(rank.minimumYearsOfService)));
                         }

                         rankLayout->addWidget(rankHeading);
                         rankLayout->addWidget(rankCount);
                         rankLayout->addWidget(rankTable);

                         rankWindow.exec();
                     });

    // PROMOTION MANAGEMENT

    QObject::connect(promotionButton, &QPushButton::clicked, [&]()
                     {
                         QDialog promotionWindow(&window);

                         promotionWindow.setWindowTitle("Promotion Management");
                         promotionWindow.resize(800, 550);

                         QVBoxLayout* promotionLayout =
                             new QVBoxLayout(&promotionWindow);

                         QLabel* promotionHeading = new QLabel(
                             "OFFICER PROMOTION MANAGEMENT"
                             );

                         promotionHeading->setStyleSheet(
                             "font-size: 21px;"
                             "font-weight: bold;"
                             "color: #34472B;"
                             "padding: 10px;"
                             );

                         QLabel* promotionPolicyNote = new QLabel(
                             "Priority queue: higher performance scores are processed first; ties follow submission order. "
                             "Eligibility thresholds are simplified demo values, not official Pakistan Army policy."
                             );
                         promotionPolicyNote->setWordWrap(true);
                         promotionPolicyNote->setStyleSheet("color: #78816F; padding: 4px;");

                         QLabel* pendingLabel = new QLabel;

                         pendingLabel->setStyleSheet(
                             "font-size: 14px;"
                             "font-weight: bold;"
                             "color: #536B42;"
                             "padding: 5px;"
                             );

                         QTableWidget* promotionTable =
                             new QTableWidget(0, 5);

                         promotionTable->setHorizontalHeaderLabels(
                             { "Officer ID", "Officer Name", "Current Rank", "Requested Rank", "Priority Score" }
                             );

                         promotionTable->horizontalHeader()->setSectionResizeMode(
                             QHeaderView::Stretch
                             );

                         promotionTable->verticalHeader()->setVisible(false);

                         promotionTable->setEditTriggers(
                             QAbstractItemView::NoEditTriggers
                             );

                         promotionTable->setSelectionBehavior(
                             QAbstractItemView::SelectRows
                             );

                         promotionTable->setStyleSheet(
                             "QTableWidget {"
                             "background-color: white;"
                             "border: 1px solid #DDE2D5;"
                             "gridline-color: #E7EADF;"
                             "font-size: 13px;"
                             "}"
                             "QHeaderView::section {"
                             "background-color: #34472B;"
                             "color: white;"
                             "padding: 10px;"
                             "font-weight: bold;"
                             "}"
                             );

                         QPushButton* requestButton =
                             new QPushButton("Submit Promotion Request");

                         QPushButton* processButton =
                             new QPushButton("Process Next Request");
                         QPushButton* undoPromotionButton =
                             new QPushButton("Undo Last Approved Promotion");
                         QPushButton* historyButton = new QPushButton("View Promotion History");

                         requestButton->setStyleSheet(buttonStyle);
                         processButton->setStyleSheet(buttonStyle);
                         undoPromotionButton->setStyleSheet(buttonStyle);
                         historyButton->setStyleSheet(buttonStyle);

                         // REFRESH PROMOTION TABLE

                         auto refreshPromotions = [&]()
                         {
                             promotionTable->setRowCount(0);

                             PromotionQueue temporaryQueue;
                             PromotionRequest request;

                             while (promotionQueue.dequeue(request))
                             {
                                 int row = promotionTable->rowCount();

                                 promotionTable->insertRow(row);

                                 promotionTable->setItem(
                                     row, 0,
                                     new QTableWidgetItem(
                                         QString::number(request.officerID)
                                         )
                                     );

                                 promotionTable->setItem(
                                     row, 1,
                                     new QTableWidgetItem(request.officerName)
                                     );

                                 promotionTable->setItem(
                                     row, 2,
                                     new QTableWidgetItem(request.currentRank)
                                     );

                                 promotionTable->setItem(
                                     row, 3,
                                     new QTableWidgetItem(request.requestedRank)
                                     );
                                 promotionTable->setItem(row, 4, new QTableWidgetItem(QString::number(request.performanceScore, 'f', 1)));

                                 temporaryQueue.enqueue(request);
                             }

                             while (temporaryQueue.dequeue(request))
                             {
                                 promotionQueue.enqueue(request);
                             }

                             pendingLabel->setText(
                                 "Pending Promotion Requests: " +
                                 QString::number(promotionQueue.getCount())
                                 );
                         };

                         // SUBMIT PROMOTION REQUEST

                         QObject::connect(
                             requestButton,
                             &QPushButton::clicked,
                             &promotionWindow,
                             [&]()
                             {
                                 bool ok;

                                 int id = QInputDialog::getInt(
                                     &promotionWindow,
                                     "Promotion Request",
                                     "Enter Officer ID:",
                                     100, 1, 999999, 1, &ok
                                     );

                                 if (!ok)
                                     return;

                                 LinkedList::Node* officer =
                                     officers.findOfficer(id);

                                 if (officer == nullptr)
                                 {
                                     QMessageBox::warning(
                                         &promotionWindow,
                                         "Officer Not Found",
                                         "This officer is not registered."
                                         );
                                     return;
                                 }

                                 int currentIndex = officerRanks.indexOf(
                                     officer->data.rank
                                     );

                                 if (currentIndex == -1 ||
                                     currentIndex == officerRanks.size() - 1)
                                 {
                                     QMessageBox::warning(
                                         &promotionWindow,
                                         "Invalid Rank",
                                         "A higher rank is not available in this demonstration."
                                         );
                                     return;
                                 }

                                 QStringList availableRanks;

                                 // Only the next rank is eligible for this promotion request.
                                 availableRanks.append(officerRanks[currentIndex + 1]);

                                 QString requestedRank = QInputDialog::getItem(
                                     &promotionWindow,
                                     "Requested Rank",
                                     "Select Higher Rank:",
                                     availableRanks, 0, false, &ok
                                     );

                                 if (!ok)
                                     return;

                                 // Prevent duplicate pending requests

                                 PromotionQueue temporaryQueue;
                                 PromotionRequest existingRequest;
                                 bool duplicate = false;

                                 while (promotionQueue.dequeue(existingRequest))
                                 {
                                     if (existingRequest.officerID == id)
                                     {
                                         duplicate = true;
                                     }

                                     temporaryQueue.enqueue(existingRequest);
                                 }

                                 while (temporaryQueue.dequeue(existingRequest))
                                 {
                                     promotionQueue.enqueue(existingRequest);
                                 }

                                 if (duplicate)
                                 {
                                     QMessageBox::warning(
                                         &promotionWindow,
                                         "Duplicate Request",
                                         "This officer already has a pending promotion request."
                                         );
                                     return;
                                 }

                                 PromotionRequest newRequest = {
                                     id,
                                     officer->data.name,
                                     officer->data.rank,
                                     requestedRank,
                                     officer->data.performanceScore
                                 };

                                 if (!promotionQueue.enqueue(newRequest))
                                 {
                                     QMessageBox::warning(
                                         &promotionWindow,
                                         "Queue Full",
                                         "The promotion queue is full."
                                         );
                                     return;
                                 }

                                 refreshPromotions();
                                 refreshTable();

                                 QMessageBox::information(
                                     &promotionWindow,
                                     "Request Submitted",
                                     "Promotion request added successfully."
                                     );
                             });

                         // PROCESS NEXT REQUEST

                         QObject::connect(
                             processButton,
                             &QPushButton::clicked,
                             &promotionWindow,
                             [&]()
                             {
                                 PromotionRequest request;

                                 if (!promotionQueue.dequeue(request))
                                 {
                                     QMessageBox::information(
                                         &promotionWindow,
                                         "Empty Queue",
                                         "There are no pending promotion requests."
                                         );
                                     return;
                                 }

                                 LinkedList::Node* officer =
                                     officers.findOfficer(request.officerID);

                                 if (officer != nullptr)
                                 {
                                     if (officer->data.rank != request.currentRank)
                                     {
                                         recordPromotionResult("REJECTED | ID " + QString::number(request.officerID) + " | Officer rank changed before processing.");
                                         QMessageBox::warning(
                                             &promotionWindow,
                                             "Request Outdated",
                                             "The officer's current rank has changed. "
                                             "This request cannot be processed."
                                             );
                                     }
                                     else
                                     {
                                         const int currentIndex = officerRanks.indexOf(officer->data.rank);
                                         const int requestedIndex = officerRanks.indexOf(request.requestedRank);
                                         RankManager rankManager;
                                         const int rankArrayIndex = currentIndex;
                                         const int requiredYears = rankArrayIndex >= 0 && rankArrayIndex < rankManager.getTotalRanks()
                                             ? rankManager.getRank(rankArrayIndex).minimumYearsOfService : 0;
                                         const int yearsServed = officer->data.dateLastPromotion.isValid()
                                             ? officer->data.dateLastPromotion.daysTo(QDate::currentDate()) / 365 : -1;
                                         QString rejectionReason;
                                         if (currentIndex < 0 || currentIndex == officerRanks.size() - 1)
                                             rejectionReason = "Officer is already at the highest rank or has an invalid rank.";
                                         else if (requestedIndex != currentIndex + 1)
                                             rejectionReason = "Only promotion to the next rank is allowed.";
                                         else if (yearsServed < requiredYears)
                                             rejectionReason = "Minimum service requirement not met (" + QString::number(requiredYears) + " years required).";
                                         else if (officer->data.performanceScore < 70.0)
                                             rejectionReason = "Performance score is below the required threshold of 70.";

                                         if (!rejectionReason.isEmpty())
                                         {
                                             recordPromotionResult("REJECTED | ID " + QString::number(request.officerID) + " | " + rejectionReason);
                                             refreshTable();
                                             QMessageBox::warning(
                                                 &promotionWindow,
                                                 "Not Eligible",
                                                 rejectionReason
                                                 );
                                             refreshPromotions();
                                             return;
                                         }

                                         const PromotionUndoRecord undoRecord{officer->data.id, officer->data.rank, officer->data.dateLastPromotion};
                                         if (!promotionUndoStack.push(undoRecord))
                                         {
                                             QMessageBox::warning(&promotionWindow, "Undo History Full", "Promotion was not applied because its undo history is full.");
                                             refreshPromotions();
                                             return;
                                         }
                                         officer->data.rank = request.requestedRank;
                                         officer->data.dateLastPromotion = QDate::currentDate();
                                         saveOfficers();
                                         recordPromotionResult("APPROVED | ID " + QString::number(request.officerID) + " | " + request.currentRank + " -> " + request.requestedRank);

                                         refreshTable();

                                         QMessageBox::information(
                                             &promotionWindow,
                                             "Promotion Processed",
                                             "Officer: " + request.officerName +
                                                 "\nPrevious Rank: " + request.currentRank +
                                                 "\nNew Rank: " + request.requestedRank
                                             );
                                     }
                                 }
                                 else
                                 {
                                     recordPromotionResult("REJECTED | ID " + QString::number(request.officerID) + " | Officer no longer exists.");
                                     QMessageBox::warning(
                                         &promotionWindow,
                                         "Officer Not Found",
                                         "The officer no longer exists."
                                         );
                                 }

                                 refreshPromotions();
                                 refreshTable();
                             });

                         QObject::connect(undoPromotionButton, &QPushButton::clicked, &promotionWindow, [&]()
                         {
                             PromotionUndoRecord record;
                             if (!promotionUndoStack.pop(record))
                             {
                                 QMessageBox::information(&promotionWindow, "Nothing to Undo", "There are no approved promotions to revert.");
                                 return;
                             }
                             LinkedList::Node* officer = officers.findOfficer(record.officerID);
                             if (!officer)
                             {
                                 QMessageBox::warning(&promotionWindow, "Undo Failed", "The officer no longer exists.");
                                 return;
                             }
                             const QString currentRank = officer->data.rank;
                             officer->data.rank = record.previousRank;
                             officer->data.dateLastPromotion = record.previousPromotionDate;
                             saveOfficers();
                             refreshTable();
                             recordPromotionResult("REVERTED | ID " + QString::number(record.officerID) + " | " + currentRank + " -> " + record.previousRank);
                             QMessageBox::information(&promotionWindow, "Promotion Reverted", "The most recent approved promotion has been reversed.");
                         });

                         QObject::connect(historyButton, &QPushButton::clicked, &promotionWindow, [&]()
                         {
                             QMessageBox::information(&promotionWindow, "Promotion History",
                                 promotionHistory.isEmpty() ? "No promotion requests have been processed." : promotionHistory.toStringList().join("\n"));
                         });

                         promotionLayout->addWidget(promotionHeading);
                         promotionLayout->addWidget(promotionPolicyNote);
                         promotionLayout->addWidget(pendingLabel);
                         promotionLayout->addWidget(promotionTable);
                         promotionLayout->addWidget(requestButton);
                         promotionLayout->addWidget(processButton);
                         promotionLayout->addWidget(undoPromotionButton);
                         promotionLayout->addWidget(historyButton);

                         refreshPromotions();

                         promotionWindow.exec();
                     });

    // FINAL LAYOUT

    contentLayout->addWidget(heading);
    contentLayout->addWidget(subtitle);
    contentLayout->addWidget(countLabel);
    contentLayout->addWidget(dashboardLabel);
    contentLayout->addLayout(buttonLayout);
    contentLayout->addWidget(table);

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(content);

    refreshTable();

    window.show();

    return app.exec();
}
