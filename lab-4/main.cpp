#include <iostream>
#include <stdexcept>
#include "Car.hpp"
#include "Train.hpp"
#include "Plane.hpp"
#include "TransportCollection.hpp"

int main() {
    TransportCollection collection;
    collection.add(new Car(4, 500.0, 40.0, true));
    collection.add(new Train(300, 1200.0, 1500.0, 250.0));
    collection.add(new Plane(180, 3500.0, 9000.0, true));

    std::cout << "All items in collection:\n";
    for (std::size_t i = 0; i < collection.size(); ++i) {
        Transport* item = collection[i];
        std::cout << *item << " | metric = " << item->metric() << "\n";

        if (const auto* car = dynamic_cast<const Car*>(item)) {
            std::cout << "  -> Car is electric: " << std::boolalpha << car->isElectric() << "\n";
        } else if (const auto* train = dynamic_cast<const Train*>(item)) {
            std::cout << "  -> Train is high speed: " << std::boolalpha << train->isHighSpeed() << "\n";
        } else if (const auto* plane = dynamic_cast<const Plane*>(item)) {
            std::cout << "  -> Plane is jet: " << std::boolalpha << plane->isJet() << "\n";
        }
    }

    std::cout << "\nTotal metric: " << collection.totalMetric() << "\n";

    if (const Transport* best = collection.findMaxMetric()) {
        std::cout << "Max metric item: " << *best << " (metric = " << best->metric() << ")\n";
    }

    std::cout << "\nTesting invalid object creation:\n";
    try {
        Car invalid_car(-5, 100.0, 10.0, false);
    } catch (const std::invalid_argument& e) {
        std::cout << "  -> Caught expected exception: " << e.what() << "\n";
    }

    return 0;
}
