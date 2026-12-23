#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include "Criterion.hpp"
#include "Entities.hpp"
#include "Repository.hpp"
#include "Services.hpp"
#include "TicketFactory.hpp"

namespace {

void seed_initial_data(AviationRepository& repo, TicketCommandService& cmd) {
    repo.add_destination(Destination(1, "Сочи", "Россия"));
    repo.add_destination(Destination(2, "Стамбул", "Турция"));
    repo.add_destination(Destination(3, "Казань", "Россия"));

    repo.add_flight(Flight(101, 1, "SU-1120", 12000.0));
    repo.add_flight(Flight(102, 2, "TK-416", 25000.0));
    repo.add_flight(Flight(103, 3, "SU-1276", 8500.0));

    cmd.create_ticket("economy", 1, 101, "Иванов И.И.");
    cmd.create_ticket("business", 2, 101, "Петрова А.С.");
    cmd.create_ticket("business", 3, 102, "Сидоров К.В.");
    cmd.create_ticket("economy", 4, 103, "Смирнова Е.Д.");
}

std::size_t choose_criterion_index(const std::vector<std::unique_ptr<ITicketCriterion>>& criteria) {
    std::cout << "Выберите критерий:\n";
    for (std::size_t i = 0; i < criteria.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << criteria[i]->name() << '\n';
    }
    std::cout << "Номер: ";
    std::size_t choice = 0;

    if (!(std::cin >> choice) || choice == 0 || choice > criteria.size()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw std::out_of_range("Неверный номер критерия");
    }

    return choice - 1;
}

}  // namespace

int main() {
    // Точка регистрации видов основной сущности (OCP)
    TicketFactory factory;
    factory.register_type("economy", [](int id, int flight_id, std::string passenger) {
        return std::make_unique<EconomyTicket>(id, flight_id, std::move(passenger));
    });
    factory.register_type("business", [](int id, int flight_id, std::string passenger) {
        return std::make_unique<BusinessTicket>(id, flight_id, std::move(passenger));
    });

    // Точка регистрации критериев поиска (OCP)
    std::vector<std::unique_ptr<ITicketCriterion>> criteria;
    criteria.push_back(std::make_unique<DestinationCriterion>("Сочи"));
    criteria.push_back(std::make_unique<MaxPriceCriterion>(15000.0));

    AviationRepository repo;
    TicketCommandService commands(repo, factory);
    TicketQueryService queries(repo);

    seed_initial_data(repo, commands);

    while (true) {
        std::cout << "\n=== АВИАЦИЯ: УПРАВЛЕНИЕ БИЛЕТАМИ (ВАРИАНТ 15) ===\n"
                  << "1. Показать все билеты\n"
                  << "2. Найти билет по ID\n"
                  << "3. Создать новый билет\n"
                  << "4. Изменить ФИО пассажира по ID билета\n"
                  << "5. Удалить билет по ID\n"
                  << "6. Выбрать билеты по критерию\n"
                  << "7. Посчитать количество билетов по критерию\n"
                  << "8. Посчитать общую выручку и среднюю цену\n"
                  << "9. Вывести топ-N самых дорогих билетов\n"
                  << "10. Удалить билеты по критерию\n"
                  << "0. Выход\n"
                  << "Выбор: ";

        int action = -1;
        if (!(std::cin >> action) || action == 0) {
            break;
        }

        try {
            if (action == 1) {
                print_views(std::cout, queries.get_all());
            } else if (action == 2) {
                std::cout << "Введите ID билета: ";
                int id = 0;
                std::cin >> id;
                print_views(std::cout, {queries.find_by_id(id)});
            } else if (action == 3) {
                std::cout << "Доступные классы билетов: ";
                for (const auto& t : factory.registered_types()) {
                    std::cout << t << ' ';
                }
                std::cout << "\nВведите класс, ID билета, ID рейса (101-103) и фамилию: ";
                std::string type_key;
                int id = 0;
                int flight_id = 0;
                std::string passenger;
                std::cin >> type_key >> id >> flight_id >> passenger;
                commands.create_ticket(type_key, id, flight_id, passenger);
                std::cout << "Билет успешно создан.\n";
            } else if (action == 4) {
                std::cout << "Введите ID билета и новую фамилию: ";
                int id = 0;
                std::string passenger;
                std::cin >> id >> passenger;
                commands.update_passenger(id, passenger);
                std::cout << "Данные обновлены.\n";
            } else if (action == 5) {
                std::cout << "Введите ID билета для удаления: ";
                int id = 0;
                std::cin >> id;
                if (commands.delete_ticket(id)) {
                    std::cout << "Билет удалён.\n";
                } else {
                    std::cout << "Билет не найден.\n";
                }
            } else if (action == 6) {
                std::size_t idx = choose_criterion_index(criteria);
                print_views(std::cout, queries.select_by_criterion(*criteria[idx]));
            } else if (action == 7) {
                std::size_t idx = choose_criterion_index(criteria);
                std::cout << "Найдено записей: " << queries.count_by_criterion(*criteria[idx]) << '\n';
            } else if (action == 8) {
                std::cout << "Общая выручка: " << queries.calculate_total_revenue()
                          << " | Средняя цена билета: " << queries.calculate_average_price() << '\n';
            } else if (action == 9) {
                std::cout << "Введите N: ";
                std::size_t n = 0;
                std::cin >> n;
                print_views(std::cout, queries.get_top_n_expensive(n));
            } else if (action == 10) {
                std::size_t idx = choose_criterion_index(criteria);
                std::size_t removed = commands.delete_by_criterion(*criteria[idx]);
                std::cout << "Удалено билетов: " << removed << '\n';
            }
        } catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << '\n';
        }
    }

    return 0;
}