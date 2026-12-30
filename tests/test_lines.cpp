#include <QCoreApplication>
#include <QTemporaryDir>
#include <iostream>
#include "app/Catalog.h"
#include "app/LineService.h"
#include "data/BaseDeDonnee.h"
#include "data/SqliteLineRepository.h"

using namespace smartline;

static void check(bool condition, const char* message) {
    if (!condition) throw SmartLineError(message);
}

template <typename Action>
static bool fails(Action action) {
    try { action(); } catch (const SmartLineError&) { return true; }
    return false;
}

int main(int argc, char* argv[]) {
    QCoreApplication application(argc, argv);
    try {
        QTemporaryDir folder;
        const QString path = folder.filePath("test.db");
        const FactoryMap factories = makeFactories();
        PrototypeRegistry registry;
        registerModels(registry);
        {
            BaseDeDonnee database(path);
            SqliteLineRepository repository(database);
            LineService(repository, factories, registry).createLine("Line A", "Automotive");
        }
        BaseDeDonnee database(path);   // reopen, like a restart
        SqliteLineRepository repository(database);
        LineService service(repository, factories, registry);

        // Step 1
        auto lines = service.lines();
        check(lines.size() == 1, "line not saved");
        check(lines.front().name() == "Line A", "wrong name");
        check(lines.front().equipment().size() == 4, "equipment missing");

        QSqlQuery trigger(database.handle());
        BaseDeDonnee::prepare(trigger,
            "CREATE TRIGGER fail_sensor BEFORE INSERT ON equipment "
            "WHEN NEW.type = 2 BEGIN SELECT RAISE(ABORT, 'forced'); END");
        BaseDeDonnee::exec(trigger);
        check(fails([&] { service.createLine("Line B", "Automotive"); }), "save should fail");
        check(service.lines().size() == 1, "partial line left in database");
        BaseDeDonnee::prepare(trigger, "DROP TRIGGER fail_sensor");
        BaseDeDonnee::exec(trigger);

        // Step 2: compatibility
        const long long id = lines.front().id();
        check(fails([&] { service.addFromModel(id, "Reflow oven"); }), "wrong family accepted");

        // Clone independence
        service.addFromModel(id, "CNC milling machine");
        service.addFromModel(id, "CNC milling machine");
        lines = service.lines();
        const auto& items = lines.front().equipment();
        check(items.size() == 6, "clones missing");
        check(!(*items[4] == *items[5]), "clones share an identifier");
        service.updateEquipment(id, items[4]->id(), "Mill 1", 25, 150);
        const Machine& model = registry.model("CNC milling machine");
        check(model.name() == "CNC milling machine" && model.capacity() == 120, "model changed");

        // Persistence of changes
        service.renameLine(id, "Line Z");
        service.createLine("Board line", "Electronics");
        BaseDeDonnee again(path);
        SqliteLineRepository repository2(again);
        LineService restarted(repository2, factories, registry);
        lines = restarted.lines();
        check(lines.size() == 2 && lines[0].name() == "Board line", "sort or save wrong");
        const auto* mill = dynamic_cast<const Machine*>(lines[1].equipment()[4].get());
        check(mill && mill->name() == "Mill 1" && mill->capacity() == 150, "update lost");
        check(mill->describe("> ") == "> Mill 1", "name hiding example");
        check(restarted.lines("board").size() == 1, "search wrong");

        restarted.deleteLine(id);
        check(restarted.lines().size() == 1, "delete failed");
        QSqlQuery count(again.handle());
        BaseDeDonnee::prepare(count, "SELECT COUNT(*) FROM equipment");
        BaseDeDonnee::exec(count);
        check(count.next() && count.value(0).toInt() == 4, "cascade failed");
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
