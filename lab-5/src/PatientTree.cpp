#include "PatientTree.hpp"
#include <algorithm>
#include <ostream>
#include <utility>

struct PatientTree::Node {
    std::shared_ptr<Patient> data;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    explicit Node(std::shared_ptr<Patient> patient) : data(std::move(patient)) {}
};

PatientTree::PatientTree() noexcept = default;

PatientTree::PatientTree(PatientTree&& other) noexcept
    : root_(std::move(other.root_)), size_(std::exchange(other.size_, 0)) {}

PatientTree& PatientTree::operator=(PatientTree&& other) noexcept {
    if (this != &other) {
        root_ = std::move(other.root_);
        size_ = std::exchange(other.size_, 0);
    }
    return *this;
}

PatientTree::~PatientTree() = default;

bool PatientTree::insert(const Patient& patient) {
    return insert_shared(std::make_shared<Patient>(patient));
}

bool PatientTree::insert(Patient&& patient) {
    return insert_shared(std::make_shared<Patient>(std::move(patient)));
}

bool PatientTree::insert_shared(std::shared_ptr<Patient> data) {
    if (insert_node(root_, std::move(data))) {
        ++size_;
        return true;
    }
    return false;
}

bool PatientTree::insert_node(std::unique_ptr<Node>& node, std::shared_ptr<Patient> data) {
    if (!node) {
        node = std::make_unique<Node>(std::move(data));
        return true;
    }
    if (*data < *(node->data)) {
        return insert_node(node->left, std::move(data));
    }
    if (*(node->data) < *data) {
        return insert_node(node->right, std::move(data));
    }
    return false;
}

std::weak_ptr<Patient> PatientTree::find(const Patient& key_sample) const noexcept {
    return find_node(root_, key_sample);
}

std::weak_ptr<Patient> PatientTree::find_node(const std::unique_ptr<Node>& node, const Patient& key_sample) noexcept {
    if (!node) {
        return {};
    }
    if (key_sample < *(node->data)) {
        return find_node(node->left, key_sample);
    }
    if (*(node->data) < key_sample) {
        return find_node(node->right, key_sample);
    }
    return node->data;
}

bool PatientTree::remove(const Patient& key_sample) noexcept {
    if (remove_node(root_, key_sample)) {
        --size_;
        return true;
    }
    return false;
}

bool PatientTree::remove_node(std::unique_ptr<Node>& node, const Patient& key_sample) noexcept {
    if (!node) {
        return false;
    }
    if (key_sample < *(node->data)) {
        return remove_node(node->left, key_sample);
    }
    if (*(node->data) < key_sample) {
        return remove_node(node->right, key_sample);
    }

    if (!node->left && !node->right) {
        node.reset();
    } else if (!node->left) {
        node = std::move(node->right);
    } else if (!node->right) {
        node = std::move(node->left);
    } else {
        std::unique_ptr<Node> successor = extract_min(node->right);
        node->data = std::move(successor->data);
    }
    return true;
}

std::unique_ptr<PatientTree::Node> PatientTree::extract_min(std::unique_ptr<Node>& node) noexcept {
    if (!node->left) {
        std::unique_ptr<Node> min_node = std::move(node);
        node = std::move(min_node->right);
        return min_node;
    }
    return extract_min(node->left);
}

std::size_t PatientTree::size() const noexcept {
    return size_;
}

std::size_t PatientTree::height() const noexcept {
    return node_height(root_);
}

std::size_t PatientTree::node_height(const std::unique_ptr<Node>& node) noexcept {
    if (!node) {
        return 0;
    }
    return 1 + std::max(node_height(node->left), node_height(node->right));
}

bool PatientTree::empty() const noexcept {
    return size_ == 0;
}

Selection PatientTree::select(const Criterion& criterion) const {
    Selection result;
    select_inorder(root_, criterion, result);
    return result;
}

void PatientTree::select_inorder(const std::unique_ptr<Node>& node, const Criterion& criterion, Selection& result) {
    if (!node) {
        return;
    }
    select_inorder(node->left, criterion, result);
    if (criterion.matches(*(node->data))) {
        result.push_back(node->data);
    }
    select_inorder(node->right, criterion, result);
}

void PatientTree::print_inorder(std::ostream& os) const {
    inorder_print(root_, os);
}

void PatientTree::inorder_print(const std::unique_ptr<Node>& node, std::ostream& os) {
    if (!node) {
        return;
    }
    inorder_print(node->left, os);
    os << *(node->data) << '\n';
    inorder_print(node->right, os);
}

void PatientTree::print_reverse_inorder(std::ostream& os) const {
    reverse_inorder_print(root_, os);
}

void PatientTree::reverse_inorder_print(const std::unique_ptr<Node>& node, std::ostream& os) {
    if (!node) {
        return;
    }
    reverse_inorder_print(node->right, os);
    os << *(node->data) << '\n';
    reverse_inorder_print(node->left, os);
}
