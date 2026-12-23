#include <iostream>
#include "Criterion.hpp"
#include "Patient.hpp"
#include "PatientTree.hpp"

int main() {
    PatientTree tree;

    tree.insert(Patient("Волков", 45, 135.0));
    tree.insert(Patient("Гусев", 52, 148.5));
    tree.insert(Patient("Ефимов", 38, 120.0));
    tree.insert(Patient("Антонов", 61, 155.0));
    tree.insert(Patient("Борисов", 50, 142.0));
    tree.insert(Patient("Дёмин", 67, 130.0));

    std::cout << "Симметричный обход (" << tree.size() << " записей):\n";
    tree.print_inorder(std::cout);

    AgeAndPressureCriterion criterion(50, 140.0);
    Selection selected = tree.select(criterion);

    std::cout << "\nВыборка по критерию (возраст >= 50 и давление > 140):\n";
    std::cout << selected;

    std::cout << "\nУдаляем пациента с возрастом 52 (Гусев)...\n";
    tree.remove(Patient::make_key_sample(52));

    std::cout << "\nПовторная печать той же выборки:\n";
    std::cout << selected;

    return 0;
}
