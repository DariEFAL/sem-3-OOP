#pragma once
#include <cstddef>
#include <iosfwd>
#include <memory>
#include "Criterion.hpp"
#include "Patient.hpp"
#include "Selection.hpp"

class PatientTree {
private:
    struct Node;

    bool insert_shared(std::shared_ptr<Patient> data);
    static bool insert_node(std::unique_ptr<Node>& node, std::shared_ptr<Patient> data);
    static std::weak_ptr<Patient> find_node(const std::unique_ptr<Node>& node,
                                            const Patient& key_sample) noexcept;
    static bool remove_node(std::unique_ptr<Node>& node, const Patient& key_sample) noexcept;
    static std::unique_ptr<Node> extract_min(std::unique_ptr<Node>& node) noexcept;

    static std::size_t node_height(const std::unique_ptr<Node>& node) noexcept;
    static void select_inorder(const std::unique_ptr<Node>& node,
                               const Criterion& criterion,
                               Selection& result);
    static void inorder_print(const std::unique_ptr<Node>& node, std::ostream& os);
    static void reverse_inorder_print(const std::unique_ptr<Node>& node, std::ostream& os);

    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;
    
public:
    PatientTree() noexcept;
    PatientTree(const PatientTree&) = delete;
    PatientTree& operator=(const PatientTree&) = delete;
    PatientTree(PatientTree&& other) noexcept;
    PatientTree& operator=(PatientTree&& other) noexcept;
    ~PatientTree();

    bool insert(const Patient& patient);
    bool insert(Patient&& patient);

    std::weak_ptr<Patient> find(const Patient& key_sample) const noexcept;
    bool remove(const Patient& key_sample) noexcept;

    std::size_t size() const noexcept;
    std::size_t height() const noexcept;
    bool empty() const noexcept;

    Selection select(const Criterion& criterion) const;

    void print_inorder(std::ostream& os) const;
    void print_reverse_inorder(std::ostream& os) const;
};
