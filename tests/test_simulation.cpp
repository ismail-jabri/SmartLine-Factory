#include <QCoreApplication>
#include <QTemporaryDir>
#include <iostream>
#include <thread>
#include "app/Catalog.h"
#include "app/SimulationService.h"
#include "data/SqliteLineRepository.h"
#include "data/SqliteMeasurementRepository.h"

using namespace smartline;

static void check(bool condition, const char* message) {
    if (!condition) throw SmartLineError(message);
}

int main(int argc, char* argv[]) {
    QCoreApplication application(argc, argv);
    try {
        BlockingQueue<int> queue;
        std::optional<int> first, last;
        std::thread consumer([&] { first = queue.pop(); last = queue.pop(); });
        queue.push(7);
        queue.stop();
        consumer.join();
        check(first == 7 && !last, "queue or stop failed");

        QTemporaryDir folder;
        const QString path = folder.filePath("test.db");
        BaseDeDonnee database(path);
        SqliteLineRepository repository(database);
        const FactoryMap factories = makeFactories();
        PrototypeRegistry registry;
        LineService lines(repository, factories, registry);
        lines.createLine("Line A", "Automotive");
        const long long id = lines.lines().front().id();
        {
            SimulationService simulation(lines,
                [path] { return std::make_unique<SqliteMeasurementRepository>(path); },
                std::chrono::milliseconds(10));
            simulation.start(id, {});
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
        }   // destroyed while running: must join cleanly
        check(!SqliteMeasurementRepository(path).history(id, 10).empty(), "history not saved");
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
