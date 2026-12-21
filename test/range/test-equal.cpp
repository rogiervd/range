// SPDX-FileCopyrightText: Copyright 2014, 2015, 2026 Rogier van Dalen
//
// SPDX-License-Identifier: Apache-2.0

#define BOOST_TEST_MODULE range_equal_test
#include "boost/test/unit_test.hpp"

#include "range/equal.hpp"

#include <tuple>
#include <vector>

#include "range/core.hpp"
#include "range/std/tuple.hpp"
#include "range/std/vector.hpp"

#include "rime/check/check_equal.hpp"
#include "rime/core.hpp"

#include "back_default_range.hpp"
#include "weird_count.hpp"
#include "weird_direction.hpp"

BOOST_AUTO_TEST_SUITE(range_equal_test_suite)

bool approximately_equal(int i, int j)
{
    return i - 1 == j || i == j || i + 1 == j;
}

#define CHECK_range_equal(r1, r2, value, approximately_value)            \
    RIME_CHECK_EQUAL(range::equal(r1, r2), value);                       \
    RIME_CHECK_EQUAL(range::equal(r2, r1), value);                       \
    RIME_CHECK_EQUAL(range::equal(r1, r2, range::front), value);         \
    RIME_CHECK_EQUAL(range::equal(r2, r1, range::front), value);         \
    RIME_CHECK_EQUAL(range::equal(r1, r2, range::back), value);          \
    RIME_CHECK_EQUAL(range::equal(r2, r1, range::back), value);          \
                                                                         \
    RIME_CHECK_EQUAL(                                                    \
        range::equal(r1, r2, approximately_equal), approximately_value); \
    RIME_CHECK_EQUAL(                                                    \
        range::equal(r2, r1, approximately_equal), approximately_value); \
    RIME_CHECK_EQUAL(                                                    \
        range::equal(r1, r2, range::front, approximately_equal),         \
        approximately_value);                                            \
    RIME_CHECK_EQUAL(                                                    \
        range::equal(r2, r1, range::front, approximately_equal),         \
        approximately_value);                                            \
    RIME_CHECK_EQUAL(                                                    \
        range::equal(r1, r2, range::back, approximately_equal),          \
        approximately_value);                                            \
    RIME_CHECK_EQUAL(                                                    \
        range::equal(r2, r1, range::back, approximately_equal),          \
        approximately_value)

BOOST_AUTO_TEST_CASE(test_range_equal_homogeneous)
{
    std::vector<int> v1, v2;

    CHECK_range_equal(v1, v2, true, true);

    v1.push_back(1);
    CHECK_range_equal(v1, v2, false, false);

    v2.push_back(2);
    CHECK_range_equal(v1, v2, false, true);

    v2.pop_back();
    v2.push_back(1);
    CHECK_range_equal(v1, v2, true, true);

    v2.push_back(3);
    CHECK_range_equal(v1, v2, false, false);

    v1.push_back(4);
    CHECK_range_equal(v1, v2, false, true);

    v1.pop_back();
    v1.push_back(7);
    CHECK_range_equal(v1, v2, false, false);

    v1.pop_back();
    v1.push_back(3);
    CHECK_range_equal(v1, v2, true, true);
}

BOOST_AUTO_TEST_CASE(test_range_equal_heterogeneous)
{
    CHECK_range_equal(
        std::make_tuple(), std::make_tuple(), rime::true_, rime::true_);

    // Different lengths: known at compile-time.
    CHECK_range_equal(
        std::make_tuple(), std::make_tuple(1), rime::false_, rime::false_);
    CHECK_range_equal(
        std::make_tuple(), std::make_tuple(1, 2), rime::false_, rime::false_);

    CHECK_range_equal(
        std::make_tuple(1, 2), std::make_tuple(1), rime::false_, rime::false_);
    CHECK_range_equal(
        std::make_tuple(1, 2, 3), std::make_tuple(1, 2), rime::false_,
        rime::false_);

    // The same lengths: the result depends on the actual values.
    CHECK_range_equal(
        std::make_tuple(5), std::make_tuple(), rime::false_, rime::false_);
    CHECK_range_equal(std::make_tuple(3), std::make_tuple(4), false, true);
    CHECK_range_equal(std::make_tuple(3), std::make_tuple(7), false, false);

    CHECK_range_equal(std::make_tuple(1, 2), std::make_tuple(1, 2), true, true);
    CHECK_range_equal(
        std::make_tuple(1, 2), std::make_tuple(1, 3), false, true);
    CHECK_range_equal(
        std::make_tuple(1, 2), std::make_tuple(1, 5), false, false);
    CHECK_range_equal(
        std::make_tuple(5, 2), std::make_tuple(1, 2), false, false);
    CHECK_range_equal(
        std::make_tuple(5, 2), std::make_tuple(4, 2), false, true);

    CHECK_range_equal(
        std::make_tuple(1, 2, 3), std::make_tuple(1, 2, 3), true, true);
    CHECK_range_equal(
        std::make_tuple(6, 2, 3), std::make_tuple(5, 2, 3), false, true);
    CHECK_range_equal(
        std::make_tuple(1, 7, 3), std::make_tuple(1, 9, 3), false, false);
    CHECK_range_equal(
        std::make_tuple(1, 2, 3), std::make_tuple(1, 2, 5), false, false);
}

// Mix homogeneous and heterogeneous ranges.
BOOST_AUTO_TEST_CASE(test_range_equal_mixed)
{
    std::vector<int> v1, v2;

    CHECK_range_equal(v1, std::make_tuple(), true, true);
    CHECK_range_equal(v1, std::make_tuple(1), false, false);
    CHECK_range_equal(v1, std::make_tuple(1, 2), false, false);

    v1.push_back(1);
    CHECK_range_equal(v1, std::make_tuple(1), true, true);
    CHECK_range_equal(v1, std::make_tuple(), false, false);
    CHECK_range_equal(v1, std::make_tuple(2), false, true);
    CHECK_range_equal(v1, std::make_tuple(3), false, false);
    CHECK_range_equal(v1, std::make_tuple(1, 3), false, false);

    v1.push_back(4);
    CHECK_range_equal(v1, std::make_tuple(1, 4), true, true);
    CHECK_range_equal(v1, std::make_tuple(), false, false);
    CHECK_range_equal(v1, std::make_tuple(1), false, false);
    CHECK_range_equal(v1, std::make_tuple(1, 3), false, true);
    CHECK_range_equal(v1, std::make_tuple(1, 7), false, false);
    CHECK_range_equal(v1, std::make_tuple(1, 4, 5), false, false);
}

// Mix homogeneous and heterogeneous ranges.
BOOST_AUTO_TEST_CASE(test_range_equal_constants)
{
    rime::int_<1> one;
    rime::int_<3> three;
    rime::int_<4> four;

    RIME_CHECK_EQUAL(
        range::equal(std::make_tuple(), std::make_tuple()), rime::true_);

    RIME_CHECK_EQUAL(
        range::equal(std::make_tuple(one), std::make_tuple(one)), rime::true_);
    RIME_CHECK_EQUAL(
        range::equal(std::make_tuple(one), std::make_tuple(one, three)),
        rime::false_);

    RIME_CHECK_EQUAL(
        range::equal(std::make_tuple(one, three), std::make_tuple(one, three)),
        rime::true_);
    RIME_CHECK_EQUAL(
        range::equal(std::make_tuple(one, three), std::make_tuple(one, four)),
        rime::false_);

    RIME_CHECK_EQUAL(
        range::equal(std::make_tuple(one), std::make_tuple(one, 3)),
        rime::false_);
    RIME_CHECK_EQUAL(
        range::equal(std::make_tuple(1), std::make_tuple(one)), true);
    RIME_CHECK_EQUAL(
        range::equal(std::make_tuple(2), std::make_tuple(one)), false);
    RIME_CHECK_EQUAL(
        range::equal(std::make_tuple(four, 1), std::make_tuple(four, one)),
        true);
    RIME_CHECK_EQUAL(
        range::equal(std::make_tuple(four, 2), std::make_tuple(four, one)),
        false);
}

/*
weird_count has no usable default direction, so this checks that the direction
that is passed in is used for every operation, including drop().
Since weird_count is infinite, the predicate stops the comparison.
*/
BOOST_AUTO_TEST_CASE(test_range_equal_weird_count)
{
    weird_direction direction(7);

    RIME_CHECK_EQUAL(
        range::equal(weird_count(0), weird_count(1), direction), false);

    std::vector<int> left;
    std::vector<int> right;
    auto stop_after_three = [&left, &right](int i, int j) {
        left.push_back(i);
        right.push_back(j);
        return left.size() < 3;
    };
    RIME_CHECK_EQUAL(
        range::equal(
            weird_count(0), weird_count(5), direction, stop_after_three),
        false);
    BOOST_CHECK((left == std::vector<int> {0, 1, 2}));
    BOOST_CHECK((right == std::vector<int> {5, 6, 7}));
}

/*
The direction that is passed in, or the default direction of the first range,
must be used consistently for empty(), first(), and drop().
These ranges only differ in elements that are reached when the direction is
used consistently.
*/
BOOST_AUTO_TEST_CASE(test_range_equal_direction)
{
    // Plain vectors, traversed from the back.
    {
        std::vector<int> v1 {7, 3};
        std::vector<int> v2 {1, 3};

        BOOST_CHECK(!range::equal(v1, v2));
        BOOST_CHECK(!range::equal(v1, v2, range::front));
        BOOST_CHECK(!range::equal(v1, v2, range::back));
        BOOST_CHECK(!range::equal(v1, v2, range::back, approximately_equal));
    }

    // Ranges with default direction "back", traversed from the front.
    {
        std::vector<int> v1 {1, 7};
        std::vector<int> v2 {1, 3};
        auto w1 = back_default_view(v1);
        auto w2 = back_default_view(v2);

        BOOST_CHECK(!range::equal(w1, w2));
        BOOST_CHECK(!range::equal(w1, w2, range::back));
        BOOST_CHECK(!range::equal(w1, w2, range::front));
        BOOST_CHECK(!range::equal(w1, w2, range::front, approximately_equal));
    }

    // Ranges with default direction "back", traversed in their default
    // direction.
    {
        std::vector<int> v1 {7, 3};
        std::vector<int> v2 {1, 3};
        auto w1 = back_default_view(v1);
        auto w2 = back_default_view(v2);

        BOOST_CHECK(!range::equal(w1, w2));
        BOOST_CHECK(!range::equal(w1, w2, approximately_equal));
        // Mixed: the default direction of the first range is used.
        BOOST_CHECK(!range::equal(w1, v2));
        BOOST_CHECK(!range::equal(v1, w2));
    }

    // Equal ranges.
    {
        std::vector<int> v {1, 2, 3};
        auto w = back_default_view(v);
        BOOST_CHECK(range::equal(w, w));
        BOOST_CHECK(range::equal(w, w, range::front));
        BOOST_CHECK(range::equal(w, w, range::back));
        BOOST_CHECK(range::equal(w, v));
        BOOST_CHECK(range::equal(v, w));
    }
}

BOOST_AUTO_TEST_SUITE_END()
