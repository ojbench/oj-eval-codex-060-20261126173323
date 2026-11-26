#ifndef VALIDATOR_LITE_SRC_HPP
#define VALIDATOR_LITE_SRC_HPP

#include <vector>

template <typename T>
class Validator {
    T value_;
    bool valid_;
    bool negated_;

    Validator &check(bool condition) {
        valid_ = valid_ && (condition != negated_);
        return *this;
    }

public:
    explicit Validator(const T &value)
        : value_(value), valid_(true), negated_(false) {}

    operator bool() const { return valid_; }

    Validator &Not() {
        negated_ = !negated_;
        return *this;
    }

    Validator &toBe(const T &other) { return check(value_ == other); }

    Validator &toBeOneOf(const std::vector<T> &choices) {
        for (const auto &choice : choices) {
            if (value_ == choice) {
                return check(true);
            }
        }
        return check(false);
    }

    Validator &le(const T &other) {
        return check(value_ < other || value_ == other);
    }

    Validator &ge(const T &other) {
        return check(other < value_ || value_ == other);
    }

    Validator &lt(const T &other) { return check(value_ < other); }
    Validator &gt(const T &other) { return check(other < value_); }
};

template <typename T>
Validator<T> expect(const T &value) {
    return Validator<T>(value);
}

#endif
