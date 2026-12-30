#include <QApplication>
#include <QMessageBox>
#include <exception>
#include "app/Catalog.h"
#include "app/LineService.h"
#include "data/BaseDeDonnee.h"
#include "data/SqliteLineRepository.h"
#include "ui/MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication application(argc, argv);
    try {
        using namespace smartline;
        BaseDeDonnee database(QApplication::applicationDirPath() + "/smartline.db");
        SqliteLineRepository repository(database);
        const FactoryMap factories = makeFactories();
        PrototypeRegistry registry;
        registerModels(registry);
        LineService service(repository, factories, registry);
        MainWindow window(service);
        window.show();
        return application.exec();
    } catch (const std::exception& error) {
        QMessageBox::critical(nullptr, "Fatal error", error.what());
    } catch (...) {
        QMessageBox::critical(nullptr, "Fatal error", "Unknown error");
    }
    return 1;
}
