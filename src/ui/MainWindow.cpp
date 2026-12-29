#include "ui/MainWindow.h"
#include <QHeaderView>
#include <QMessageBox>

namespace smartline {
namespace {
QString typeText(EquipmentType type) {
    switch (type) {
    case EquipmentType::Machine: return "Machine";
    case EquipmentType::Robot: return "Robot";
    case EquipmentType::Sensor: return "Sensor";
    case EquipmentType::QualityDevice: return "Quality device";
    }
    return "Unknown";
}

QString stateText(EquipmentState state) {
    switch (state) {
    case EquipmentState::Stopped: return "Stopped";
    case EquipmentState::Running: return "Running";
    case EquipmentState::Fault: return "Fault";
    }
    return "Unknown";
}
}

MainWindow::MainWindow(LineService& service)
    : service_(service), createButton_("Create Automotive line") {
    setWindowTitle("SmartLine Factory");
    resize(800, 450);
    nameEdit_.setPlaceholderText("Line name");

    central_.setLayout(&layout_);
    layout_.addWidget(&nameEdit_);
    layout_.addWidget(&createButton_);
    layout_.addWidget(&table_);
    setCentralWidget(&central_);

    table_.setColumnCount(5);
    table_.setHorizontalHeaderLabels({"Line", "Family", "Equipment", "Type", "State"});
    table_.horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table_.setEditTriggers(QAbstractItemView::NoEditTriggers);

    connect(&createButton_, &QPushButton::clicked, this, [this] { createLine(); });
    refresh();
}

void MainWindow::createLine() {
    try {
        service_.createLine(nameEdit_.text().trimmed().toStdString());
        nameEdit_.clear();
        refresh();
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Error", error.what());
    }
}

void MainWindow::refresh() {
    table_.setRowCount(0);
    for (const auto& line : service_.lines()) {
        for (const auto& item : line.equipment()) {
            const int row = table_.rowCount();
            table_.insertRow(row);
            const QString cells[] = {
                QString::fromStdString(line.name()), QString::fromStdString(line.family()),
                QString::fromStdString(item->name()), typeText(item->type()),
                stateText(item->state())};
            int column = 0;
            for (const QString& text : cells) {
                QTableWidgetItem cell(text);
                table_.setItem(row, column, cell.clone());
                ++column;
            }
        }
    }
}
}
