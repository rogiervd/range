// SPDX-FileCopyrightText: Copyright 2026 Rogier van Dalen
//
// SPDX-License-Identifier: Apache-2.0

/*
Test the test wrapper back_default_range.
*/

#define BOOST_TEST_MODULE test_range_back_default_range
#include "boost/test/unit_test.hpp"

#include <type_traits>
#include <vector>

#include "range/core.hpp"
#include "range/direction.hpp"
#include "range/std/vector.hpp"

#include "back_default_range.hpp"

BOOST_AUTO_TEST_SUITE(test_range_back_default_range)

BOOST_AUTO_TEST_CASE(test_back_default_range)
{
    std::vector<int> v {1, 2, 3};
    auto w = back_default_view(v);

    static_assert(
        std::is_same<
            decltype(range::default_direction(w)), direction::back>::value);
    static_assert(range::is_homogeneous<decltype(w), direction::front>::value);
    static_assert(range::is_homogeneous<decltype(w), direction::back>::value);

    BOOST_CHECK(!range::empty(w));
    BOOST_CHECK_EQUAL(range::size(w), 3u);

    // Default direction: back.
    BOOST_CHECK_EQUAL(range::first(w), 3);
    BOOST_CHECK_EQUAL(range::first(range::drop(w)), 2);
    BOOST_CHECK_EQUAL(range::first(range::drop(w, 2)), 1);
    BOOST_CHECK(range::empty(range::drop(w, 3)));

    // Explicit direction: front.
    BOOST_CHECK_EQUAL(range::first(w, range::front), 1);
    BOOST_CHECK_EQUAL(range::first(range::drop(w, range::front)), 3);
    BOOST_CHECK_EQUAL(
        range::first(range::drop(w, range::front), range::front), 2);
    BOOST_CHECK(range::empty(range::drop(w, 3, range::front), range::front));
}

BOOST_AUTO_TEST_SUITE_END()
