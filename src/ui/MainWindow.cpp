#include "ui/MainWindow.h"
#include <QDateTime>
#include <QHeaderView>
#include <QMessageBox>
#include <QStatusBar>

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

MainWindow::MainWindow(LineService& service, SimulationService& simulation,
                       const IMeasurementRepository& history)
    : service_(service), simulation_(simulation), history_(history), createButton_("Create line"), renameButton_("Rename line"),
      deleteButton_("Delete line"), addButton_("Add model to line"),
      saveButton_("Save equipment"),
      startButton_("Start simulation"), stopButton_("Stop simulation") {
    setWindowTitle("SmartLine Factory");
    resize(950, 500);
    nameEdit_.setPlaceholderText("Line name");
    searchEdit_.setPlaceholderText("Search lines");
    equipmentEdit_.setPlaceholderText("Equipment name");
    for (const auto& family : service_.families())
        familyBox_.addItem(QString::fromStdString(family));
    powerBox_.setRange(0, 10000);
    powerBox_.setSuffix(" kW");
    capacityBox_.setRange(0, 100000);
    capacityBox_.setSuffix(" parts/h");

    central_.setLayout(&layout_);
    layout_.addLayout(&lineRow_);
    for (QWidget* w : {static_cast<QWidget*>(&nameEdit_), static_cast<QWidget*>(&familyBox_),
                       static_cast<QWidget*>(&createButton_), static_cast<QWidget*>(&renameButton_),
                       static_cast<QWidget*>(&deleteButton_)})
        lineRow_.addWidget(w);
    layout_.addWidget(&searchEdit_);
    layout_.addWidget(&table_);
    layout_.addLayout(&modelRow_);
    modelRow_.addWidget(&modelBox_);
    modelRow_.addWidget(&addButton_);
    layout_.addLayout(&editRow_);
    editRow_.addWidget(&equipmentEdit_);
    editRow_.addWidget(&powerBox_);
    editRow_.addWidget(&capacityBox_);
    editRow_.addWidget(&saveButton_);
    layout_.addWidget(&startButton_);
    layout_.addWidget(&stopButton_);
    layout_.addWidget(&historyTable_);
    setCentralWidget(&central_);
    historyTable_.setColumnCount(3);
    historyTable_.setHorizontalHeaderLabels({"Time", "Sensor", "Value"});
    historyTable_.horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    historyTable_.setEditTriggers(QAbstractItemView::NoEditTriggers);

    connect(&startButton_, &QPushButton::clicked, this, [this] {
        run([this] {
            simulation_.start(selected().lineId, [this](const LineUpdate& update) {
                QMetaObject::invokeMethod(this, [this, update] { applyUpdate(update); },
                                          Qt::QueuedConnection);
            });
        });
    });
    connect(&stopButton_, &QPushButton::clicked, this, [this] {
        run([this] {
            simulation_.stop(selected().lineId);
            live_.clear();   // running lines repaint at their next update
        });
    });

    table_.setColumnCount(7);
    table_.setHorizontalHeaderLabels(
        {"Line", "Family", "Equipment", "Type", "State", "Power (kW)", "Parts/h"});
    table_.horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table_.setEditTriggers(QAbstractItemView::NoEditTriggers);
    table_.setSelectionBehavior(QAbstractItemView::SelectRows);
    table_.setSelectionMode(QAbstractItemView::SingleSelection);

    connect(&createButton_, &QPushButton::clicked, this, [this] {
        run([this] {
            service_.createLine(nameEdit_.text().trimmed().toStdString(),
                                familyBox_.currentText().toStdString());
            nameEdit_.clear();
        });
    });
    connect(&renameButton_, &QPushButton::clicked, this, [this] {
        run([this] {
            service_.renameLine(selected().lineId, nameEdit_.text().trimmed().toStdString());
        });
    });
    connect(&deleteButton_, &QPushButton::clicked, this, [this] {
        run([this] {
            const long long id = selected().lineId;
            if (QMessageBox::question(this, "Delete", "Delete the selected line?")
                    == QMessageBox::Yes)
            {
                simulation_.stop(id);
                service_.deleteLine(id);
            }
        });
    });
    connect(&addButton_, &QPushButton::clicked, this, [this] {
        run([this] {
            simulation_.stop(selected().lineId);   // restart to include the new machine
            service_.addFromModel(selected().lineId, modelBox_.currentText().toStdString());
        });
    });
    connect(&saveButton_, &QPushButton::clicked, this, [this] {
        run([this] {
            const Row& row = selected();
            service_.updateEquipment(row.lineId, row.equipmentId,
                equipmentEdit_.text().trimmed().toStdString(),
                powerBox_.value(), capacityBox_.value());
        });
    });
    connect(&searchEdit_, &QLineEdit::textChanged, this, [this] { run([] {}); });
    connect(&table_, &QTableWidget::itemSelectionChanged, this, [this] { showSelection(); });
    run([] {});
}

void MainWindow::run(const std::function<void()>& action) {
    try {
        action();
        refresh();
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Error", error.what());
    }
}

const MainWindow::Row& MainWindow::selected() const {
    const int row = table_.currentRow();
    if (row < 0 || row >= static_cast<int>(rows_.size()))
        throw SmartLineError("Select a row first");
    return rows_[row];
}

void MainWindow::showSelection() {
    const int index = table_.currentRow();
    const bool valid = index >= 0 && index < static_cast<int>(rows_.size());
    const bool machine = valid && rows_[index].machine;
    for (QWidget* w : {static_cast<QWidget*>(&renameButton_), static_cast<QWidget*>(&deleteButton_),
                       static_cast<QWidget*>(&addButton_), static_cast<QWidget*>(&saveButton_),
                       static_cast<QWidget*>(&modelBox_), static_cast<QWidget*>(&equipmentEdit_)})
        w->setEnabled(valid);
    powerBox_.setEnabled(machine);
    startButton_.setEnabled(valid);
    stopButton_.setEnabled(valid);
    capacityBox_.setEnabled(machine);
    modelBox_.clear();
    equipmentEdit_.clear();
    powerBox_.setValue(0);
    capacityBox_.setValue(0);
    showHistory();
    if (!valid) return;

    const Row& row = rows_[index];
    for (const auto& model : service_.models(row.family.toStdString()))
        modelBox_.addItem(QString::fromStdString(model));
    nameEdit_.setText(row.line);
    equipmentEdit_.setText(row.equipment);
    powerBox_.setValue(row.powerKw);
    capacityBox_.setValue(row.capacity);
}

void MainWindow::refresh() {
    const auto lines = service_.lines(searchEdit_.text().toStdString());
    const int current = table_.currentRow();
    const long long keep = current >= 0 && current < static_cast<int>(rows_.size())
        ? rows_[current].equipmentId : 0;
    rows_.clear();
    table_.setRowCount(0);
    for (const auto& line : lines) {
        for (const auto& item : line.equipment()) {
            const auto* machine = dynamic_cast<const Machine*>(item.get());
            const Row data{line.id(), item->id(), QString::fromStdString(line.name()),
                QString::fromStdString(line.family()), QString::fromStdString(item->name()),
                machine != nullptr, machine ? machine->powerKw() : 0.0,
                machine ? machine->capacity() : 0};
            const int row = table_.rowCount();
            rows_.push_back(data);
            table_.insertRow(row);
            const QString cells[] = {data.line, data.family, data.equipment,
                typeText(item->type()),
                stateText(live_.count(item->id()) ? live_[item->id()] : item->state()),
                machine ? QString::number(data.powerKw) : QString("-"),
                machine ? QString::number(data.capacity) : QString("-")};
            int column = 0;
            for (const QString& text : cells) {
                QTableWidgetItem cell(text);
                table_.setItem(row, column++, cell.clone());
            }
        }
    }
    for (int row = 0; row < static_cast<int>(rows_.size()); ++row)
        if (rows_[row].equipmentId == keep) table_.selectRow(row);
    showSelection();
}

void MainWindow::applyUpdate(const LineUpdate& update) {
    if (!simulation_.running(update.lineId)) return;   // late event after stop
    for (const auto& [id, state] : update.states) {
        live_[id] = state;
        for (int row = 0; row < static_cast<int>(rows_.size()); ++row)
            if (rows_[row].equipmentId == id)
                table_.item(row, 4)->setText(stateText(state));
    }
    showHistory();
}

void MainWindow::showHistory() {
    historyTable_.setRowCount(0);
    const int index = table_.currentRow();
    if (index < 0 || index >= static_cast<int>(rows_.size())) return;
    try {
        for (const auto& entry : history_.history(rows_[index].lineId, 20)) {
            const int row = historyTable_.rowCount();
            historyTable_.insertRow(row);
            const QString cells[] = {
                QDateTime::fromMSecsSinceEpoch(entry.timeMs).toString("yyyy-MM-dd HH:mm:ss"),
                QString::fromStdString(entry.sensor), QString::number(entry.value, 'f', 2)};
            int column = 0;
            for (const QString& text : cells) {
                QTableWidgetItem cell(text);
                historyTable_.setItem(row, column++, cell.clone());
            }
        }
    } catch (const std::exception& error) {
        statusBar()->showMessage(error.what());   // no dialog on every tick
    }
}
}
