# ЛАБОРАТОРНАЯ РАБОТА 6: ПРИНЦИПЫ SOLID И БИБЛИОТЕКА STL
## Вариант 15: Авиация «Билеты»
* **Предметная область:** система учёта авианаправлений, рейсов и проданных билетов.
* **Три таблицы данных:**
  1. **Направления (`Destination`)** — `std::map<int, Destination>` (ID направления, город, страна).
  2. **Рейсы (`Flight`)** — `std::map<int, Flight>` (ID рейса, ID направления, номер рейса, базовая цена).
  3. **Билеты (`Ticket`)** — `std::vector<std::unique_ptr<Ticket>>` (ID билета, ID рейса, ФИО пассажира, полиморфное поведение класса обслуживания).
* **Основная сущность и её виды:** `Ticket` — эконом (`EconomyTicket`) и бизнес (`BusinessTicket`).
* **Критерии поиска:** по направлению (`DestinationCriterion`) и по максимальной итоговой цене (`MaxPriceCriterion`).

## Архитектурные решения и принципы SOLID

### 1. Single Responsibility Principle (SRP) и CQRS
Обязанности строго разделены между классами, а операции чтения и изменения состояния разведены по паттерну **CQRS**:
* `AviationRepository` — отвечает исключительно за хранение трёх таблиц в памяти и базовый доступ к записям.
* `TicketCommandService` (**Commands**) — выполняет только операции, изменяющие состояние данных (`create_ticket`, `update_passenger`, `update_flight_base_price`, `delete_ticket`, `delete_by_criterion`).
* `TicketQueryService` (**Queries**) — выполняет только запросы на чтение без побочных эффектов (`get_all`, `select_by_criterion`, `count_by_criterion`, `calculate_total_revenue`, `calculate_average_price`, `get_top_n_expensive`).

### 2. Open/Closed Principle (OCP) — два вида расширяемости
Код сервисов и консольного меню закрыт для модификации, но открыт для расширения через единую точку регистрации в `main.cpp`:
* **Добавление нового вида билета:** создаётся новый наследник `Ticket` (например, `FirstClassTicket`) и регистрируется одной строкой в `TicketFactory::register_type(...)`.
* **Добавление нового критерия поиска:** создаётся новый наследник `ITicketCriterion` и добавляется одной строкой в вектор критериев `criteria` в `main.cpp`.

### 3. Liskov Substitution Principle (LSP)
Любой наследник `Ticket` (`EconomyTicket`, `BusinessTicket`) корректно подставляется вместо базового класса `Ticket`: полиморфные методы `calculate_price()`, `class_name()` и `service_details()` соблюдают контракт базового класса и не нарушают инвариантов.

### 4. Interface Segregation Principle (ISP)
Интерфейс фильтрации `ITicketCriterion` является минималистичным и содержит только методы, необходимые для проверки условия (`matches()` и `name()`), не навязывая критериям знание о контейнерах или способах вывода.

### 5. Dependency Inversion Principle (DIP) и Low Coupling
Сервисы и меню зависят от абстракций (`Ticket`, `ITicketCriterion`), а не от конкретных классов. Создание конкретных объектов инкапсулировано в `TicketFactory` и точке сборки (`main.cpp`).

## Использование STL
* **Контейнеры:**
  * `std::map` используется для таблиц направлений и рейсов, обеспечивая уникальность ключей и поиск по ID за время `O(log n)`.
  * `std::vector<std::unique_ptr<Ticket>>` используется для полиморфной коллекции билетов с гарантией отсутствия утечек памяти (RAII).
* **Стандартные алгоритмы (`<algorithm>`, `<numeric>`):**
  * `std::find_if` — поиск билета по ID;
  * `std::remove_if` + `erase` — удаление билета по ID и массовое удаление билетов по критерию;
  * `std::count_if` — подсчёт количества билетов, удовлетворяющих критерию;
  * `std::accumulate` — вычисление общей выручки и средней стоимости билета;
  * `std::sort` — сортировка представлений билетов по убыванию цены для выборки топ-N;
  * `std::for_each` — форматированный вывод списка билетов.

## Структура проекта
```text
lab6_aviation/
├── CMakeLists.txt
├── README.md
├── include/
│   ├── Entities.hpp
│   ├── Ticket.hpp
│   ├── TicketFactory.hpp
│   ├── Criterion.hpp
│   ├── Repository.hpp
│   └── Services.hpp
├── src/
│   ├── Ticket.cpp
│   ├── TicketFactory.cpp
│   ├── Criterion.cpp
│   ├── Repository.cpp
│   ├── Services.cpp
│   └── main.cpp
└── tests/
    └── test_aviation.cpp
```

## Сборка, запуск и тестирование
Проект собирается по стандарту **C++20** с флагами `-Wall -Wextra -Wpedantic` и **AddressSanitizer** (`-fsanitize=address`).

```bash
# 1. Конфигурация и сборка
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build

# 2. Запуск модульных тестов (14 тестов Google Test)
ctest --test-dir build --output-on-failure

# 3. Запуск консольного приложения
./build/app
```

## Запуск
```
# Обычная сборка и запуск
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/app
ctest --test-dir build --output-on-failure
```