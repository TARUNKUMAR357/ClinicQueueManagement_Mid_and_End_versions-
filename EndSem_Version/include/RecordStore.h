#ifndef CLINIC_RECORD_STORE_H
#define CLINIC_RECORD_STORE_H

#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

// Class template: reusable value storage for any copyable record type.
template <typename T>
class RecordStore {
private:
    std::vector<T> records_;

public:
    void add(const T& record) { records_.push_back(record); }
    void add(T&& record) { records_.push_back(std::move(record)); }
    std::size_t size() const noexcept { return records_.size(); }
    bool empty() const noexcept { return records_.empty(); }

    typename std::vector<T>::iterator begin() noexcept { return records_.begin(); }
    typename std::vector<T>::iterator end() noexcept { return records_.end(); }
    typename std::vector<T>::const_iterator begin() const noexcept { return records_.begin(); }
    typename std::vector<T>::const_iterator end() const noexcept { return records_.end(); }
    const std::vector<T>& data() const noexcept { return records_; }
};

// Function template: works with iterator ranges and caller-supplied predicates.
template <typename Iterator, typename Predicate>
Iterator findMatching(Iterator first, Iterator last, Predicate predicate) {
    return std::find_if(first, last, predicate);
}

#endif
