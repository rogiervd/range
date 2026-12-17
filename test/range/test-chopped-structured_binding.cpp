// SPDX-FileCopyrightText: Copyright 2026 Rogier van Dalen
//
// SPDX-License-Identifier: Apache-2.0

/** \file
Test structured binding for range::chopped, the return type of range::chop.
*/

#define BOOST_TEST_MODULE range_test_chopped_structured_binding
#include <boost/test/unit_test.hpp>

#include "range/core.hpp"

#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#include "range/std/vector.hpp"

#include "unique_range.hpp"

BOOST_AUTO_TEST_SUITE(range_test_chopped_structured_binding)

BOOST_AUTO_TEST_CASE(compile_time)
{
    using range::chopped;

    static_assert(std::tuple_size<chopped<int, std::string>>::value == 2);
    static_assert(std::tuple_size<chopped<int, std::string> const>::value == 2);

    static_assert(std::is_same_v<
                  std::tuple_element<0, chopped<int, std::string>>::type, int>);
    static_assert(std::is_same_v<
                  std::tuple_element<1, chopped<int, std::string>>::type,
                  std::string>);
    static_assert(std::is_same_v<
                  std::tuple_element<0, chopped<int &, std::string>>::type,
                  int &>);
    static_assert(std::is_same_v<
                  std::tuple_element<0, chopped<int, std::string> const>::type,
                  int const>);
}

BOOST_AUTO_TEST_CASE(return_types)
{
    int i = 7;
    using std::get;

    // The checks below mirror those for std::tuple.
    {
        using type = range::chopped<long, std::string>;
        type c(5l, std::string("rest"));

        BOOST_CHECK_EQUAL(get<0>(c), 5l);
        BOOST_CHECK_EQUAL(get<1>(c), "rest");

        static_assert(std::is_same_v<decltype(get<0>(c)), long &>);
        static_assert(std::is_same_v<decltype(get<1>(c)), std::string &>);

        static_assert(std::is_same_v<decltype(get<0>(std::move(c))), long &&>);
        static_assert(
            std::is_same_v<decltype(get<1>(std::move(c))), std::string &&>);

        type const & c_const = c;
        static_assert(std::is_same_v<decltype(get<0>(c_const)), long const &>);
        static_assert(
            std::is_same_v<decltype(get<1>(c_const)), std::string const &>);

        // get on an lvalue can be used to change the contents.
        get<0>(c) = 6;
        get<1>(c) = "changed";
        BOOST_CHECK_EQUAL(c.first(), 6l);
        BOOST_CHECK_EQUAL(c.rest(), "changed");
    }
    {
        // A reference stays a reference.
        using type = range::chopped<int &, std::string>;
        type c(i, std::string("rest"));

        static_assert(std::is_same_v<decltype(get<0>(c)), int &>);
        static_assert(std::is_same_v<decltype(get<0>(std::move(c))), int &>);
        type const & c_const = c;
        static_assert(std::is_same_v<decltype(get<0>(c_const)), int &>);

        BOOST_CHECK_EQUAL(&get<0>(c), &i);
    }
}

BOOST_AUTO_TEST_CASE(binding_values)
{
    range::chopped<int, std::string> c(4, std::string("four"));

    {
        auto [first, rest] = c;
        static_assert(std::is_same_v<decltype(first), int>);
        static_assert(std::is_same_v<decltype(rest), std::string>);
        BOOST_CHECK_EQUAL(first, 4);
        BOOST_CHECK_EQUAL(rest, "four");
        // A copy was made.
        BOOST_CHECK_EQUAL(c.rest(), "four");
    }
    {
        auto & [first, rest] = c;
        first = 5;
        rest = "five";
        BOOST_CHECK_EQUAL(c.first(), 5);
        BOOST_CHECK_EQUAL(c.rest(), "five");
    }
    {
        auto const & [first, rest] = c;
        static_assert(std::is_same_v<decltype(first), int const>);
        static_assert(std::is_same_v<decltype(rest), std::string const>);
        BOOST_CHECK_EQUAL(first, 5);
        BOOST_CHECK_EQUAL(rest, "five");
    }
}

BOOST_AUTO_TEST_CASE(binding_chop)
{
    std::vector<int> v {1, 2, 3};

    // Chop an lvalue vector: the first element is a reference into it.
    auto [first, rest] = range::chop(v);
    static_assert(std::is_same_v<decltype(first), int &>);
    BOOST_CHECK_EQUAL(&first, &v[0]);
    BOOST_CHECK_EQUAL(range::size(rest), 2u);

    auto [second, rest2] = range::chop(rest);
    BOOST_CHECK_EQUAL(second, 2);
    BOOST_CHECK_EQUAL(range::first(rest2), 3);

    auto [third, rest3] = range::chop(rest2, range::back);
    BOOST_CHECK_EQUAL(third, 3);
    BOOST_CHECK(range::empty(rest3));
}

BOOST_AUTO_TEST_CASE(binding_chop_move_only)
{
    // unique_view is move-only and can only be chopped as an rvalue.
    std::vector<int> v {10, 20, 30};
    auto view = unique_view(v);

    int sum = 0;
    while (!range::empty(view)) {
        auto [first, rest] = range::chop(std::move(view));
        sum += first;
        view = std::move(rest);
    }
    BOOST_CHECK_EQUAL(sum, 60);
}

BOOST_AUTO_TEST_SUITE_END()
