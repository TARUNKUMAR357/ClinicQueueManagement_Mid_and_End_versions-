#ifndef CLINIC_MAIN_WINDOW_H
#define CLINIC_MAIN_WINDOW_H

#include "QueueManager.h"
#include <QMainWindow>

class QLabel;
class QLineEdit;
class QSpinBox;
class QCheckBox;
class QPushButton;
class QTableWidget;
class QPlainTextEdit;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void registerPatient();
    void callNextPatient();
    void completeConsultation();
    void searchToken();
    void exportReport();
    void refreshAll();

private:
    void buildInterface();
    void populateTokenTable(QTableWidget* table, const std::vector<TokenView>& records);
    QWidget* createStatCard(const QString& title, QLabel*& valueLabel);

    QueueManager manager_;
    QLineEdit* nameEdit_{};
    QSpinBox* ageSpin_{};
    QCheckBox* priorityCheck_{};
    QLabel* totalValue_{};
    QLabel* waitingValue_{};
    QLabel* activeValue_{};
    QLabel* completedValue_{};
    QLabel* doctorStatus_{};
    QLabel* activePatient_{};
    QTableWidget* waitingTable_{};
    QTableWidget* completedTable_{};
    QPlainTextEdit* directoryView_{};
};

#endif
