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
#include "app/LineService.h"

namespace smartline {
class MainWindow : public QMainWindow {
public:
    explicit MainWindow(LineService& service);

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

    LineService& service_;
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
};
}
