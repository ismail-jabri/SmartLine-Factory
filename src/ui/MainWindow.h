#pragma once
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QMainWindow>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QWidget>
#include <functional>
#include <vector>
#include <map>
#include "app/LineService.h"
#include "app/SimulationService.h"

namespace smartline {
class MainWindow : public QMainWindow {
public:
    MainWindow(LineService& service, SimulationService& simulation,
               const IMeasurementRepository& history);
    ~MainWindow() override { simulation_.stopAll(); }

private:
    struct Row {
        long long lineId;
        long long equipmentId;
        QString line, family, equipment;
        bool machine;
        double powerKw;
        int capacity;
    };

    void run(const std::function<void()>& action);
    const Row& selected() const;
    void showSelection();
    void refresh();
    void applyUpdate(const LineUpdate& update);
    void showHistory();

    LineService& service_;
    SimulationService& simulation_;
    const IMeasurementRepository& history_;
    std::map<long long, EquipmentState> live_;
    std::vector<Row> rows_;
    QWidget central_;        // parents are declared before children: destroyed after them
    QVBoxLayout layout_;
    QHBoxLayout lineRow_, modelRow_, editRow_;
    QLineEdit nameEdit_, searchEdit_, equipmentEdit_;
    QComboBox familyBox_, modelBox_;
    QDoubleSpinBox powerBox_;
    QSpinBox capacityBox_;
    QPushButton createButton_, renameButton_, deleteButton_, addButton_, saveButton_;
    QTableWidget table_;
    QPushButton startButton_, stopButton_;
    QTableWidget historyTable_;
};
}
