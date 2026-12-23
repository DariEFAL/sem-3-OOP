#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>
#include <string>
#include "Criterion.hpp"
#include "Entities.hpp"
#include "Repository.hpp"
#include "Services.hpp"
#include "TicketFactory.hpp"

namespace {

class FirstClassTicket final : public Ticket {
public:
    FirstClassTicket(int id, int flight_id, std::string passenger)
        : Ticket(id, flight_id, std::move(passenger)) {}
    std::string class_name() const override { return "Первый класс"; }
    double calculate_price(double base_price) const override { return base_price * 3.0; }
    std::string service_details() const override { return "Отдельная кабина"; }
};

class PassengerPrefixCriterion final : public ITicketCriterion {
public:
    explicit PassengerPrefixCriterion(std::string prefix) : prefix_(std::move(prefix)) {}
    std::string name() const override { return "По фамилии"; }
    bool matches(const Ticket& ticket, const Flight&, const Destination&) const override {
        return ticket.passenger_name().starts_with(prefix_);
    }

private:
    std::string prefix_;
};

class AviationFixture : public ::testing::Test {
protected:
    void SetUp() override {
        factory.register_type("economy", [](int id, int fid, std::string p) {
            return std::make_unique<EconomyTicket>(id, fid, std::move(p));
        });
        factory.register_type("business", [](int id, int fid, std::string p) {
            return std::make_unique<BusinessTicket>(id, fid, std::move(p));
        });

        repo.add_destination(Destination(1, "Сочи", "Россия"));
        repo.add_destination(Destination(2, "Стамбул", "Турция"));

        repo.add_flight(Flight(10, 1, "SU-100", 10000.0));
        repo.add_flight(Flight(20, 2, "TK-200", 20000.0));

        cmd = std::make_unique<TicketCommandService>(repo, factory);
        qry = std::make_unique<TicketQueryService>(repo);

        cmd->create_ticket("economy", 1, 10, "Иванов");
        cmd->create_ticket("business", 2, 10, "Петров");
        cmd->create_ticket("business", 3, 20, "Сидоров");
    }

    TicketFactory factory;
    AviationRepository repo;
    std::unique_ptr<TicketCommandService> cmd;
    std::unique_ptr<TicketQueryService> qry;
};

}  // namespace

TEST_F(AviationFixture, PolymorphicPriceCalculation) {
    const auto all = qry->get_all();
    ASSERT_EQ(all.size(), 3U);
    EXPECT_DOUBLE_EQ(all[0].final_price, 10000.0);
    EXPECT_DOUBLE_EQ(all[1].final_price, 18000.0);
    EXPECT_DOUBLE_EQ(all[2].final_price, 36000.0);
}

TEST_F(AviationFixture, CreateAndFindTicket) {
    cmd->create_ticket("economy", 4, 20, "Козлов");
    Ticket* found = repo.find_ticket(4);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->passenger_name(), "Козлов");
    EXPECT_EQ(found->class_name(), "Эконом");
}

TEST_F(AviationFixture, RejectInvalidEntitiesAndDuplicates) {
    EXPECT_THROW(cmd->create_ticket("economy", 1, 10, "Дубликат"), std::invalid_argument);
    EXPECT_THROW(cmd->create_ticket("economy", 5, 999, "НеверныйРейс"), std::invalid_argument);
    EXPECT_THROW(cmd->create_ticket("unknown", 6, 10, "НеверныйТип"), std::invalid_argument);
    EXPECT_THROW(Destination(0, "Москва", "Россия"), std::invalid_argument);
    EXPECT_THROW(Flight(30, 1, "SU-300", -500.0), std::invalid_argument);
}

TEST_F(AviationFixture, UpdatePassengerAndFlightPrice) {
    cmd->update_passenger(1, "Иванов-Обновлённый");
    EXPECT_EQ(repo.find_ticket(1)->passenger_name(), "Иванов-Обновлённый");

    cmd->update_flight_base_price(10, 15000.0);
    EXPECT_DOUBLE_EQ(qry->get_all()[0].final_price, 15000.0);
    EXPECT_DOUBLE_EQ(qry->get_all()[1].final_price, 27000.0);
}

TEST_F(AviationFixture, DeleteTicketById) {
    EXPECT_TRUE(cmd->delete_ticket(2));
    EXPECT_FALSE(cmd->delete_ticket(2));
    EXPECT_EQ(repo.tickets().size(), 2U);
    EXPECT_EQ(repo.find_ticket(2), nullptr);
}

TEST_F(AviationFixture, SelectByDestinationCriterion) {
    DestinationCriterion sochi("Сочи");
    const auto selected = qry->select_by_criterion(sochi);
    ASSERT_EQ(selected.size(), 2U);
    EXPECT_EQ(selected[0].ticket_id, 1);
    EXPECT_EQ(selected[1].ticket_id, 2);
}

TEST_F(AviationFixture, SelectByMaxPriceCriterion) {
    MaxPriceCriterion cheap(18000.0);
    const auto selected = qry->select_by_criterion(cheap);
    ASSERT_EQ(selected.size(), 2U);
    EXPECT_EQ(selected[0].passenger, "Иванов");
    EXPECT_EQ(selected[1].passenger, "Петров");
}

TEST_F(AviationFixture, CountByCriterion) {
    DestinationCriterion istanbul("Стамбул");
    EXPECT_EQ(qry->count_by_criterion(istanbul), 1U);
}

TEST_F(AviationFixture, TotalRevenueAndAveragePrice) {
    EXPECT_DOUBLE_EQ(qry->calculate_total_revenue(), 64000.0);
    EXPECT_NEAR(qry->calculate_average_price(), 64000.0 / 3.0, 1e-6);
}

TEST_F(AviationFixture, EmptyRepositoryRevenueAndAverage) {
    AviationRepository empty_repo;
    TicketQueryService empty_qry(empty_repo);
    EXPECT_DOUBLE_EQ(empty_qry.calculate_total_revenue(), 0.0);
    EXPECT_DOUBLE_EQ(empty_qry.calculate_average_price(), 0.0);
}

TEST_F(AviationFixture, TopNExpensiveTickets) {
    const auto top2 = qry->get_top_n_expensive(2);
    ASSERT_EQ(top2.size(), 2U);
    EXPECT_EQ(top2[0].ticket_id, 3);
    EXPECT_EQ(top2[1].ticket_id, 2);
}

TEST_F(AviationFixture, DeleteByCriterion) {
    DestinationCriterion sochi("Сочи");
    const std::size_t deleted = cmd->delete_by_criterion(sochi);
    EXPECT_EQ(deleted, 2U);
    ASSERT_EQ(repo.tickets().size(), 1U);
    EXPECT_EQ(repo.tickets()[0]->id(), 3);
}

TEST_F(AviationFixture, ExtensibilityNewTicketClassWithoutModifyingServices) {
    factory.register_type("first", [](int id, int fid, std::string p) {
        return std::make_unique<FirstClassTicket>(id, fid, std::move(p));
    });

    cmd->create_ticket("first", 10, 20, "VIP-Пассажир");
    const auto top1 = qry->get_top_n_expensive(1);
    ASSERT_EQ(top1.size(), 1U);
    EXPECT_EQ(top1[0].ticket_class, "Первый класс");
    EXPECT_DOUBLE_EQ(top1[0].final_price, 60000.0);
}

TEST_F(AviationFixture, ExtensibilityNewCriterionWithoutModifyingServices) {
    PassengerPrefixCriterion custom_crit("Сид");
    const auto selected = qry->select_by_criterion(custom_crit);
    ASSERT_EQ(selected.size(), 1U);
    EXPECT_EQ(selected[0].passenger, "Сидоров");
}
