#pragma once
#include <vector>
#include <memory>
#include <algorithm>
#include <concepts>
#include <string>
#include <type_traits>

template <typename T>
concept Identifiable = requires(T entity) {
    requires (
        requires { { entity.getCardCode() } -> std::convertible_to<std::string>; } ||
        requires { { entity.getId() } -> std::convertible_to<std::string>; }
    );
};

template <Identifiable T>
class Repository {
private:
    std::vector<std::shared_ptr<T>> elements;

    std::string extractId(const std::shared_ptr<T>& item) const {
        if constexpr (requires { { item->getCardCode() } -> std::convertible_to<std::string>; }) {
            return item->getCardCode();
        } else {
            return item->getId();
        }
    }

public:
    Repository() = default;
    ~Repository() = default;

    void add(std::shared_ptr<T> element) {
        if (element) {
            elements.push_back(std::move(element));
        }
    }

    const std::vector<std::shared_ptr<T>>& getAll() const {
        return elements;
    }

    std::shared_ptr<T> findById(const std::string& id) const {
        auto it = std::find_if(elements.begin(), elements.end(),
            [this, &id](const std::shared_ptr<T>& item) { 
                return extractId(item) == id; 
            });
        
        return (it != elements.end()) ? *it : nullptr;
    }

    template <typename Predicate>
    std::vector<std::shared_ptr<T>> filter(Predicate pred) const {
        std::vector<std::shared_ptr<T>> matches;
        std::copy_if(elements.begin(), elements.end(), std::back_inserter(matches), pred);
        return matches;
    }

    size_t size() const { 
        return elements.size(); 
    }
};