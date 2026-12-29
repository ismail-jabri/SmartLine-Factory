#pragma once
#include <QLineEdit>
#include <QMainWindow>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QWidget>
#include "app/LineService.h"

namespace smartline {
class MainWindow : public QMainWindow {
public:
    explicit MainWindow(LineService& service);

private:
    void createLine();
    void refresh();

    LineService& service_;
    QWidget central_;        // declared before its children: destroyed after them
    QVBoxLayout layout_;
    QLineEdit nameEdit_;
    QPushButton createButton_;
    QTableWidget table_;
};
}
