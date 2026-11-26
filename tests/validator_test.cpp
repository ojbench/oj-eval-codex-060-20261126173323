#include "../src.hpp"
#include <cassert>
#include <string>

struct Value {
    int number;
    explicit Value(int n) : number(n) {}
    bool operator==(const Value &other) const { return number == other.number; }
    bool operator<(const Value &other) const { return number < other.number; }
};

int main() {
    for (int x = -5; x <= 5; ++x) {
        for (int y = -5; y <= 5; ++y) {
            assert(bool(expect(x).le(y)) == (x <= y));
            assert(bool(expect(x).ge(y)) == (x >= y));
            assert(bool(expect(x).lt(y)) == (x < y));
            assert(bool(expect(x).gt(y)) == (x > y));
            assert(bool(expect(x).toBe(y)) == (x == y));
            assert(bool(expect(x).Not().le(y)) == !(x <= y));
            assert(bool(expect(x).Not().ge(y)) == !(x >= y));
            assert(bool(expect(x).Not().lt(y)) == !(x < y));
            assert(bool(expect(x).Not().gt(y)) == !(x > y));
            assert(bool(expect(x).Not().toBe(y)) == (x != y));
            assert(bool(expect(x).ge(-2).Not().toBe(y).lt(0).Not().le(4))
                   == (x >= -2 && x != y && !(x < 0) && x <= 4));
        }
    }
    assert(expect(200).ge(114).lt(514).Not().toBe(321));
    assert(!expect(321).ge(114).lt(514).Not().toBe(321));
    assert(expect(3).Not().toBe(1).toBe(2));
    assert(!expect(1).Not().toBe(1).toBe(2));
    assert(expect(2).toBeOneOf({1, 2, 3}));
    assert(!expect(2).toBeOneOf({}));
    assert(expect(2).Not().toBeOneOf({}));
    assert(!expect(2).Not().toBeOneOf({2, 2}));
    assert(expect(std::string("abc")).ge("aaa").lt("abd").toBe("abc"));
    assert(expect(Value(2)).ge(Value(1)).le(Value(2)).lt(Value(3))
               .gt(Value(0)).toBeOneOf({Value(2)}));
    assert(expect(true).toBeOneOf(std::vector<bool>{false, true}));
    auto saved = expect(std::string("temporary")).toBe("temporary");
    assert(saved.Not().toBe("other"));
    auto failed = expect(1).toBe(2);
    assert(!failed.Not().toBe(3));
}
