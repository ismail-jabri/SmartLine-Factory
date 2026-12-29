#include <QCoreApplication>
#include <QTemporaryDir>
#include <iostream>
#include "app/LineService.h"
#include "data/BaseDeDonnee.h"
#include "data/SqliteLineRepository.h"

using namespace smartline;

static void check(bool condition, const char* message) {
    if (!condition) throw SmartLineError(message);
}

int main(int argc, char* argv[]) {
    QCoreApplication application(argc, argv);
    try {
        QTemporaryDir folder;
        const QString path = folder.filePath("test.db");
        const AutomotiveFactory factory;
        {
            BaseDeDonnee database(path);
            SqliteLineRepository repository(database);
            LineService(repository, factory).createLine("Line A");
        }
        BaseDeDonnee database(path);   // reopen, like a restart
        SqliteLineRepository repository(database);
        LineService service(repository, factory);

        auto lines = service.lines();
        check(lines.size() == 1, "line not saved");
        check(lines.front().name() == "Line A", "wrong name");
        check(lines.front().equipment().size() == 4, "equipment missing");

        QSqlQuery trigger(database.handle());
        BaseDeDonnee::prepare(trigger,
            "CREATE TRIGGER fail_sensor BEFORE INSERT ON equipment "
            "WHEN NEW.type = 2 BEGIN SELECT RAISE(ABORT, 'forced'); END");
        BaseDeDonnee::exec(trigger);

        bool failed = false;
        try {
            service.createLine("Line B");
        } catch (const SmartLineError&) {
            failed = true;
        }
        check(failed, "save should fail");
        check(service.lines().size() == 1, "partial line left in database");
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
