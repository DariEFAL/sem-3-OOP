#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Car.hpp"
#include "Plane.hpp"
#include "Train.hpp"
#include "Transport.hpp"
#include "TransportCollection.hpp"

TEST(TransportMetricsTest, CalculatesMetricsCorrectly) {
    Car car(4, 500.0, 25.0, false);
    Train train(200, 1000.0, 500.0, 180.0);
    Plane plane(150, 3000.0, 4500.0, true);

    EXPECT_DOUBLE_EQ(car.metric(), 80.0);
    EXPECT_DOUBLE_EQ(train.metric(), 400.0);
    EXPECT_DOUBLE_EQ(plane.metric(), 100.0);
}

TEST(TransportDefaultTest, DefaultConstructorsProduceValidMetrics) {
    Car car;
    Train train;
    Plane plane;

    EXPECT_DOUBLE_EQ(car.metric(), 1.0);
    EXPECT_DOUBLE_EQ(train.metric(), 1.0);
    EXPECT_DOUBLE_EQ(plane.metric(), 1.0);
}

TEST(TransportSpecificMethodsTest, SpecificMethodsWork) {
    Car electric_car(4, 400.0, 20.0, true);
    Car gas_car(5, 600.0, 40.0, false);
    EXPECT_TRUE(electric_car.isElectric());
    EXPECT_FALSE(gas_car.isElectric());

    Train fast_train(300, 1000.0, 800.0, 250.0);
    Train slow_train(300, 1000.0, 800.0, 200.0);
    EXPECT_TRUE(fast_train.isHighSpeed());
    EXPECT_FALSE(slow_train.isHighSpeed());

    Plane jet_plane(180, 3000.0, 5000.0, true);
    Plane prop_plane(50, 1000.0, 800.0, false);
    EXPECT_TRUE(jet_plane.isJet());
    EXPECT_FALSE(prop_plane.isJet());
}

TEST(DynamicCastTest, ValidCastReturnsNonNull) {
    Transport* t = new Train(250, 900.0, 450.0, 240.0);
    auto* train_ptr = dynamic_cast<Train*>(t);

    ASSERT_NE(train_ptr, nullptr);
    EXPECT_TRUE(train_ptr->isHighSpeed());

    delete t;
}

TEST(DynamicCastTest, InvalidCastReturnsNullptr) {
    Transport* t = new Car(4, 500.0, 25.0, true);

    EXPECT_EQ(dynamic_cast<Train*>(t), nullptr);
    EXPECT_EQ(dynamic_cast<Plane*>(t), nullptr);

    delete t;
}

TEST(CollectionTest, TotalAndMaxMetric) {
    TransportCollection col;
    col.add(new Car(4, 500.0, 25.0, false));     // metric = 80
    col.add(new Train(200, 1000.0, 500.0, 220.0)); // metric = 400
    col.add(new Plane(150, 3000.0, 4500.0, true)); // metric = 100

    EXPECT_EQ(col.size(), 3u);
    EXPECT_DOUBLE_EQ(col.totalMetric(), 580.0);

    const Transport* best = col.findMaxMetric();
    ASSERT_NE(best, nullptr);
    EXPECT_DOUBLE_EQ(best->metric(), 400.0);
    EXPECT_NE(dynamic_cast<const Train*>(best), nullptr);
}

TEST(StreamIOTest, OutputContainsClassNameAndFields) {
    Car car(4, 500.0, 25.0, true);
    std::ostringstream oss;
    oss << car;

    EXPECT_EQ(oss.str(), "Car: seats 4 range 500 fuel 25 electric 1");
}

TEST(StreamIOTest, InputReadsObjectAndComputesMetric) {
    Plane plane;
    std::istringstream iss("Plane: seats 100 range 2000 fuel 500 jet 0");
    iss >> plane;

    ASSERT_FALSE(iss.fail());
    EXPECT_DOUBLE_EQ(plane.metric(), 400.0);
    EXPECT_FALSE(plane.isJet());
}

TEST(ComparisonTest, EqualityByMetricWithTolerance) {
    Car car(4, 500.0, 20.0, false);         // metric = 100.0
    Plane plane(100, 1000.0, 1000.0, true); // metric = 100.0
    Train train(100, 1000.0, 500.0, 150.0); // metric = 200.0

    EXPECT_TRUE(car == plane);
    EXPECT_FALSE(car == train);
}

TEST(ConversionTest, ExplicitCastToDoubleReturnsMetric) {
    Train train(50, 800.0, 200.0, 160.0); // metric = 200.0
    const Transport& ref = train;

    EXPECT_DOUBLE_EQ(static_cast<double>(ref), 200.0);
}

TEST(EdgeCasesTest, InvalidArgumentsAndEmptyCollection) {
    EXPECT_THROW(Car(0, 100.0, 10.0, false), std::invalid_argument);
    EXPECT_THROW(Car(-3, 100.0, 10.0, false), std::invalid_argument);
    EXPECT_THROW(Car(4, -10.0, 10.0, false), std::invalid_argument);
    EXPECT_THROW(Car(4, 100.0, 0.0, false), std::invalid_argument);
    EXPECT_THROW(Train(10, 100.0, -5.0, 100.0), std::invalid_argument);
    EXPECT_THROW(Train(10, 100.0, 10.0, -50.0), std::invalid_argument);
    EXPECT_THROW(Plane(10, 100.0, 0.0, true), std::invalid_argument);

    std::istringstream bad_bool("Car: seats 4 range 100 fuel 10 electric 2");
    Car c;
    EXPECT_THROW(bad_bool >> c, std::invalid_argument);

    TransportCollection empty_col;
    EXPECT_TRUE(empty_col.empty());
    EXPECT_DOUBLE_EQ(empty_col.totalMetric(), 0.0);
    EXPECT_EQ(empty_col.findMaxMetric(), nullptr);
    EXPECT_THROW(empty_col.add(nullptr), std::invalid_argument);
    EXPECT_THROW(empty_col[0], std::out_of_range);
}

TEST(MemoryAndRuleOfFiveTest, PolymorphicDeletionAndCollectionCopyMove) {
    Transport* base_ptr = new Plane(120, 2400.0, 3000.0, true);
    delete base_ptr;

    TransportCollection original;
    original.add(new Car(4, 400.0, 20.0, true));
    original.add(new Train(100, 500.0, 250.0, 210.0));
    original.add(new Plane(200, 4000.0, 8000.0, true));
    original.add(new Car(2, 300.0, 15.0, false));
    original.add(new Train(150, 600.0, 300.0, 120.0));

    TransportCollection copy_col(original);
    EXPECT_EQ(copy_col.size(), 5u);
    EXPECT_DOUBLE_EQ(copy_col.totalMetric(), original.totalMetric());

    TransportCollection assigned_col;
    assigned_col = copy_col;
    assigned_col.removeAt(1);
    EXPECT_EQ(assigned_col.size(), 4u);
    EXPECT_EQ(copy_col.size(), 5u);

    TransportCollection moved_col(std::move(assigned_col));
    EXPECT_EQ(moved_col.size(), 4u);
    EXPECT_TRUE(assigned_col.empty());
}