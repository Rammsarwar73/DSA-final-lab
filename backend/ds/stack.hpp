#pragma once
#include <vector>
#include <stdexcept>

template<typename T>
class Stack {
public:
    void push(const T& item) {
        data_.push_back(item);
    }

    T pop() {
        if (empty()) throw std::underflow_error("Stack is empty");
        T top = data_.back();
        data_.pop_back();
        return top;
    }

    const T& peek() const {
        if (empty()) throw std::underflow_error("Stack is empty");
        return data_.back();
    }

    bool empty() const { return data_.empty(); }
    int  size()  const { return static_cast<int>(data_.size()); }

    // Returns items bottom-to-top (index 0 = bottom of rack)
    const std::vector<T>& items() const { return data_; }

private:
    std::vector<T> data_;
};
