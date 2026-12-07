#include "MainWindow.h"

#include <QCheckBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QFrame>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QStatusBar>
#include <QStringList>
#include <QAbstractItemView>
#include <QSpinBox>
#include <QTabWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>
#include <climits>
#include <sstream>
#include <stdexcept>

namespace {
QString statusText(TokenStatus status) {
    switch (status) {
        case TokenStatus::Waiting: return QStringLiteral("Waiting");
        case TokenStatus::InConsultation: return QStringLiteral("In consultation");
        case TokenStatus::Completed: return QStringLiteral("Completed");
    }
    return QStringLiteral("Unknown");
}

QTableWidget* makeReadOnlyTable(QWidget* parent) {
    auto* table = new QTableWidget(parent);
    table->setColumnCount(6);
    const QStringList headers{QStringLiteral("Token"), QStringLiteral("Patient ID"),
                              QStringLiteral("Patient"), QStringLiteral("Age"),
                              QStringLiteral("Priority"), QStringLiteral("Status")};
    table->setHorizontalHeaderLabels(headers);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setAlternatingRowColors(true);
    return table;
}
}

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    buildInterface();
    refreshAll();
}

QWidget* MainWindow::createStatCard(const QString& title, QLabel*& valueLabel) {
    auto* card = new QFrame;
    card->setObjectName("statCard");
    auto* layout = new QVBoxLayout(card);
    auto* titleLabel = new QLabel(title);
    titleLabel->setObjectName("statTitle");
    valueLabel = new QLabel("0");
    valueLabel->setObjectName("statValue");
    layout->addWidget(titleLabel);
    layout->addWidget(valueLabel);
    return card;
}

void MainWindow::buildInterface() {
    setWindowTitle("Clinic Queue and Token Management System");
    resize(1220, 820);
    setMinimumSize(980, 680);

    auto* central = new QWidget(this);
    auto* root = new QVBoxLayout(central);
    root->setContentsMargins(22, 18, 22, 18);
    root->setSpacing(14);

    auto* headingRow = new QHBoxLayout;
    auto* titleColumn = new QVBoxLayout;
    auto* title = new QLabel("Clinic Queue Management");
    title->setObjectName("pageTitle");
    auto* subtitle = new QLabel("Patient registration, token tracking and consultation workflow");
    subtitle->setObjectName("subtitle");
    titleColumn->addWidget(title);
    titleColumn->addWidget(subtitle);
    doctorStatus_ = new QLabel("Doctor available");
    doctorStatus_->setObjectName("statusPill");
    headingRow->addLayout(titleColumn);
    headingRow->addStretch();
    headingRow->addWidget(doctorStatus_, 0, Qt::AlignVCenter);
    root->addLayout(headingRow);

    auto* statsRow = new QHBoxLayout;
    statsRow->addWidget(createStatCard("TOTAL REGISTERED", totalValue_));
    statsRow->addWidget(createStatCard("WAITING", waitingValue_));
    statsRow->addWidget(createStatCard("IN CONSULTATION", activeValue_));
    statsRow->addWidget(createStatCard("COMPLETED", completedValue_));
    root->addLayout(statsRow);

    auto* registrationBox = new QFrame;
    registrationBox->setObjectName("panel");
    auto* registrationLayout = new QVBoxLayout(registrationBox);
    auto* registrationTitle = new QLabel("Register a patient");
    registrationTitle->setObjectName("sectionTitle");
    registrationLayout->addWidget(registrationTitle);
    auto* formRow = new QHBoxLayout;
    nameEdit_ = new QLineEdit;
    nameEdit_->setPlaceholderText("Enter patient full name");
    auto* ageColumn = new QVBoxLayout;
    ageColumn->addWidget(new QLabel("Age"));
    ageSpin_ = new QSpinBox;
    ageSpin_->setRange(0, 120);
    ageSpin_->setValue(18);
    ageColumn->addWidget(ageSpin_);
    priorityCheck_ = new QCheckBox("Priority (demonstration only)");
    auto* addButton = new QPushButton("Register patient");
    addButton->setObjectName("primaryButton");
    formRow->addWidget(nameEdit_, 3);
    formRow->addLayout(ageColumn, 1);
    formRow->addWidget(priorityCheck_, 2);
    formRow->addWidget(addButton);
    registrationLayout->addLayout(formRow);
    root->addWidget(registrationBox);

    auto* actionRow = new QHBoxLayout;
    auto* callButton = new QPushButton("Call next patient");
    callButton->setObjectName("primaryButton");
    auto* completeButton = new QPushButton("Complete consultation");
    auto* searchButton = new QPushButton("Search token");
    auto* exportButton = new QPushButton("Export clinic report");
    auto* refreshButton = new QPushButton("Refresh view");
    actionRow->addWidget(callButton);
    actionRow->addWidget(completeButton);
    actionRow->addStretch();
    actionRow->addWidget(searchButton);
    actionRow->addWidget(exportButton);
    actionRow->addWidget(refreshButton);
    root->addLayout(actionRow);

    auto* activePanel = new QFrame;
    activePanel->setObjectName("activePanel");
    auto* activeLayout = new QHBoxLayout(activePanel);
    auto* activeTitle = new QLabel("CURRENT CONSULTATION");
    activeTitle->setObjectName("activeTitle");
    activePatient_ = new QLabel("No patient is currently in consultation.");
    activeLayout->addWidget(activeTitle);
    activeLayout->addWidget(activePatient_, 1);
    root->addWidget(activePanel);

    auto* tabs = new QTabWidget;
    waitingTable_ = makeReadOnlyTable(tabs);
    completedTable_ = makeReadOnlyTable(tabs);
    directoryView_ = new QPlainTextEdit(tabs);
    directoryView_->setReadOnly(true);
    tabs->addTab(waitingTable_, "Waiting queue");
    tabs->addTab(completedTable_, "Completed consultations");
    tabs->addTab(directoryView_, "People directory");
    root->addWidget(tabs, 1);

    setCentralWidget(central);
    statusBar()->showMessage("Ready");

    connect(addButton, &QPushButton::clicked, this, &MainWindow::registerPatient);
    connect(callButton, &QPushButton::clicked, this, &MainWindow::callNextPatient);
    connect(completeButton, &QPushButton::clicked, this, &MainWindow::completeConsultation);
    connect(searchButton, &QPushButton::clicked, this, &MainWindow::searchToken);
    connect(exportButton, &QPushButton::clicked, this, &MainWindow::exportReport);
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::refreshAll);

    setStyleSheet(R"(
        QMainWindow, QWidget { background: #f4f7fb; color: #1f2937; font-family: Segoe UI, Arial; font-size: 10pt; }
        #pageTitle { font-size: 22pt; font-weight: 700; color: #172554; }
        #subtitle, #statTitle { color: #64748b; }
        #statCard, #panel { background: white; border: 1px solid #e2e8f0; border-radius: 12px; }
        #statCard { padding: 8px; }
        #statValue { font-size: 23pt; font-weight: 700; color: #1d4ed8; }
        #sectionTitle { font-size: 13pt; font-weight: 650; }
        #statusPill { background: #dcfce7; color: #166534; padding: 8px 14px; border-radius: 12px; font-weight: 600; }
        #activePanel { background: #eff6ff; border: 1px solid #bfdbfe; border-radius: 10px; }
        #activeTitle { color: #1d4ed8; font-size: 9pt; font-weight: 700; }
        QPushButton { background: white; border: 1px solid #cbd5e1; border-radius: 8px; padding: 9px 14px; font-weight: 600; }
        QPushButton:hover { background: #eff6ff; border-color: #93c5fd; }
        #primaryButton { background: #1d4ed8; color: white; border: 0; }
        #primaryButton:hover { background: #1e40af; }
        QLineEdit, QSpinBox { background: white; border: 1px solid #cbd5e1; border-radius: 7px; padding: 8px; }
        QTabWidget::pane { background: white; border: 1px solid #e2e8f0; border-radius: 8px; }
        QTabBar::tab { padding: 9px 15px; background: #e2e8f0; border-top-left-radius: 7px; border-top-right-radius: 7px; }
        QTabBar::tab:selected { background: white; color: #1d4ed8; font-weight: 700; }
        QTableWidget { background: white; alternate-background-color: #f8fafc; gridline-color: #e2e8f0; border: 0; }
        QHeaderView::section { background: #f1f5f9; padding: 8px; border: 0; font-weight: 700; }
    )");
}

void MainWindow::populateTokenTable(QTableWidget* table, const std::vector<TokenView>& records) {
    table->setRowCount(static_cast<int>(records.size()));
    for (int row = 0; row < static_cast<int>(records.size()); ++row) {
        const TokenView& item = records[static_cast<std::size_t>(row)];
        const QStringList values{
            QString::number(item.tokenNumber), QString::number(item.patientId),
            QString::fromStdString(item.patientName), QString::number(item.age),
            item.priority ? QStringLiteral("Yes") : QStringLiteral("No"), statusText(item.status)
        };
        const int columnCount = static_cast<int>(values.size());
        for (int col = 0; col < columnCount; ++col) {
            auto* cell = new QTableWidgetItem(values[col]);
            if (col == 0 || col == 3) cell->setTextAlignment(Qt::AlignCenter);
            table->setItem(row, col, cell);
        }
    }
}

void MainWindow::refreshAll() {
    const ClinicStatistics stats = manager_.statistics();
    totalValue_->setText(QString::number(static_cast<qulonglong>(stats.totalRegistered)));
    waitingValue_->setText(QString::number(static_cast<qulonglong>(stats.waiting)));
    activeValue_->setText(QString::number(static_cast<qulonglong>(stats.inConsultation)));
    completedValue_->setText(QString::number(static_cast<qulonglong>(stats.completed)));
    doctorStatus_->setText(stats.doctorAvailable ? "Doctor available" : "Doctor busy");
    populateTokenTable(waitingTable_, manager_.waitingSnapshot());
    populateTokenTable(completedTable_, manager_.completedSnapshot());

    const auto active = manager_.currentSnapshot();
    if (active) {
        activePatient_->setText(QString("Token %1 - %2 (Patient ID %3)")
            .arg(active->tokenNumber).arg(QString::fromStdString(active->patientName)).arg(active->patientId));
    } else {
        activePatient_->setText("No patient is currently in consultation.");
    }

    std::ostringstream directory;
    manager_.displayDirectory(directory);
    directoryView_->setPlainText(QString::fromStdString(directory.str()));
    statusBar()->showMessage("View refreshed", 2500);
}

void MainWindow::registerPatient() {
    try {
        const QString name = nameEdit_->text().trimmed();
        const int token = manager_.registerPatient(name.toStdString(), ageSpin_->value(), priorityCheck_->isChecked());
        nameEdit_->clear();
        priorityCheck_->setChecked(false);
        refreshAll();
        QMessageBox::information(this, "Patient registered",
            QString("Patient registered successfully. Token number: %1").arg(token));
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Registration failed", QString::fromUtf8(error.what()));
    }
}

void MainWindow::callNextPatient() {
    std::ostringstream output;
    if (manager_.callNextPatient(output)) {
        refreshAll();
        QMessageBox::information(this, "Patient called", QString::fromStdString(output.str()));
    } else {
        QMessageBox::information(this, "Queue status", QString::fromStdString(output.str()));
    }
}

void MainWindow::completeConsultation() {
    std::ostringstream output;
    if (manager_.completeConsultation(output)) {
        refreshAll();
        QMessageBox::information(this, "Consultation completed", QString::fromStdString(output.str()));
    } else {
        QMessageBox::information(this, "No active consultation", QString::fromStdString(output.str()));
    }
}

void MainWindow::searchToken() {
    bool accepted = false;
    const int token = QInputDialog::getInt(this, "Search token", "Enter token number:", 1, 1, INT_MAX, 1, &accepted);
    if (!accepted) return;
    std::ostringstream output;
    manager_.searchToken(token, output);
    QMessageBox::information(this, "Token search", QString::fromStdString(output.str()));
}

void MainWindow::exportReport() {
    const QString filename = QFileDialog::getSaveFileName(this, "Export clinic report",
        "clinic_report.txt", "Text files (*.txt)");
    if (filename.isEmpty()) return;
    std::ostringstream status;
    if (manager_.exportReport(filename.toStdString(), status)) {
        QMessageBox::information(this, "Report exported", QString::fromStdString(status.str()));
    } else {
        QMessageBox::warning(this, "Export failed", QString::fromStdString(status.str()));
    }
}
