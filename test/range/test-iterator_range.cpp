// SPDX-FileCopyrightText: Copyright 2013-2015, 2026 Rogier van Dalen
//
// SPDX-License-Identifier: Apache-2.0

#define BOOST_TEST_MODULE test_range_iterator_range
#include "boost/test/unit_test.hpp"

#include "range/iterator_range.hpp"

#include <cstddef>
#include <forward_list>
#include <iterator>
#include <list>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "rime/core.hpp"

#include "range/core.hpp"
#include "range/direction.hpp"
#include "range/tuple.hpp"


BOOST_AUTO_TEST_SUITE(test_range_iterator_range)

typedef std::vector<int> random_access_container_type;
typedef std::list<double> bidirectional_container_type;
typedef std::forward_list<char> forward_container_type;
typedef std::istream_iterator<float> input_iterator_type;

typedef range::iterator_range<random_access_container_type::iterator>
    random_access_type;
typedef range::iterator_range<bidirectional_container_type::iterator>
    bidirectional_type;
typedef range::iterator_range<bidirectional_container_type::const_iterator>
    const_bidirectional_type;
typedef range::iterator_range<forward_container_type::iterator> forward_type;
typedef range::iterator_range<input_iterator_type> input_type;

// If the standard library used has a debug iterator mode and it is switched on,
// the following will trigger an error.
// Even normal debugging does not normally switch on this mode, because it is so
// slow.
// The Jamfile in this directory tests this file with iterator debug mode on
// where it is available.
/*
BOOST_AUTO_TEST_CASE (test_range_iterator_debug_mode) {
    std::vector <int> v;
    std::vector <int>::iterator i = v.begin();
    // Increment an iterator beyond its limits.
    ++ i;
}
*/

BOOST_AUTO_TEST_CASE(test_range_iterator_range_static)
{
    // is_homogeneous
    static_assert(range::is_homogeneous<random_access_type>::value);
    static_assert(
        range::is_homogeneous<random_access_type, direction::front>::value);
    static_assert(range::is_homogeneous<
                  random_access_type const, direction::back>::value);

    static_assert(range::is_homogeneous<bidirectional_type &>::value);
    static_assert(range::is_homogeneous<forward_type, direction::front>::value);
    static_assert(range::is_homogeneous<input_type, direction::front>::value);
    static_assert(range::is_homogeneous<
                  const_bidirectional_type, direction::back>::value);

    // has::
    {
        // view
        static_assert(
            range::has<range::callable::view(random_access_type)>::value);
        static_assert(
            !range::has<range::callable::view(random_access_type, int)>::value);
        static_assert(
            range::has<range::callable::view(
                random_access_type const &, direction::front)>::value);
        static_assert(range::has<range::callable::view(
                          random_access_type, direction::back &)>::value);

        static_assert(range::has<range::callable::view(forward_type)>::value);
        static_assert(range::has<range::callable::view(input_type)>::value);

        // empty
        static_assert(
            range::has<range::callable::empty(random_access_type)>::value);
        static_assert(!range::has<range::callable::empty(
                          random_access_type, int)>::value);
        static_assert(
            range::has<range::callable::empty(
                random_access_type const &, direction::front)>::value);
        static_assert(range::has<range::callable::empty(
                          random_access_type, direction::back)>::value);

        static_assert(
            range::has<range::callable::empty(bidirectional_type)>::value);
        static_assert(range::has<range::callable::empty(
                          const_bidirectional_type)>::value);
        static_assert(range::has<range::callable::empty(
                          bidirectional_type, direction::front)>::value);
        static_assert(range::has<range::callable::empty(
                          bidirectional_type, direction::back)>::value);

        static_assert(
            range::has<range::callable::empty(forward_type &)>::value);
        static_assert(range::has<range::callable::empty(
                          forward_type, direction::front)>::value);
        static_assert(range::has<range::callable::empty(
                          forward_type, direction::back)>::value);

        static_assert(range::has<range::callable::empty(input_type)>::value);
        static_assert(range::has<range::callable::empty(
                          input_type const &, direction::front)>::value);
        static_assert(range::has<range::callable::empty(
                          input_type &&, direction::back)>::value);

        // size
        static_assert(
            range::has<range::callable::size(random_access_type)>::value);
        static_assert(range::has<range::callable::size(
                          random_access_type, direction::front)>::value);
        static_assert(range::has<range::callable::size(
                          random_access_type, direction::back)>::value);

        static_assert(
            !range::has<range::callable::size(bidirectional_type)>::value);
        static_assert(!range::has<range::callable::size(
                          const_bidirectional_type)>::value);
        static_assert(!range::has<range::callable::size(
                          bidirectional_type, direction::front)>::value);
        static_assert(!range::has<range::callable::size(
                          bidirectional_type const &, direction::back)>::value);

        static_assert(
            !range::has<range::callable::size(forward_type const)>::value);
        static_assert(!range::has<range::callable::size(
                          forward_type, direction::front)>::value);
        static_assert(!range::has<range::callable::size(
                          forward_type, direction::back)>::value);

        static_assert(
            !range::has<range::callable::size(input_type const)>::value);
        static_assert(!range::has<range::callable::size(
                          input_type &, direction::front)>::value);
        static_assert(!range::has<range::callable::size(
                          input_type, direction::back)>::value);

        // first
        static_assert(
            range::has<range::callable::first(random_access_type)>::value);
        static_assert(range::has<range::callable::first(
                          random_access_type, direction::front)>::value);
        static_assert(range::has<range::callable::first(
                          random_access_type, direction::back)>::value);

        static_assert(
            range::has<range::callable::first(bidirectional_type)>::value);
        static_assert(range::has<range::callable::first(
                          bidirectional_type, direction::front)>::value);
        static_assert(range::has<range::callable::first(
                          bidirectional_type, direction::back)>::value);

        static_assert(range::has<range::callable::first(forward_type)>::value);
        static_assert(range::has<range::callable::first(
                          forward_type, direction::front)>::value);
        static_assert(!range::has<range::callable::first(
                          forward_type, direction::back)>::value);

        // Only for rvalue ranges.
        static_assert(std::is_constructible<input_type, input_type &&>::value);
        static_assert(range::has<range::callable::first(input_type)>::value);
        static_assert(range::has<range::callable::first(
                          input_type &&, direction::front)>::value);
        static_assert(!range::has<range::callable::first(
                          input_type, direction::back)>::value);

        // Not for lvalue ranges.
        static_assert(!range::has<range::callable::first(input_type &)>::value);
        static_assert(!range::has<range::callable::first(
                          input_type const &, direction::front)>::value);
        static_assert(!range::has<range::callable::first(
                          input_type &, direction::back)>::value);

        // drop without increment
        static_assert(
            range::has<range::callable::drop(random_access_type)>::value);
        static_assert(range::has<range::callable::drop(
                          random_access_type, direction::front)>::value);
        static_assert(range::has<range::callable::drop(
                          random_access_type, direction::back)>::value);

        static_assert(
            range::has<range::callable::drop(bidirectional_type)>::value);
        static_assert(range::has<range::callable::drop(
                          bidirectional_type, direction::front)>::value);
        static_assert(range::has<range::callable::drop(
                          bidirectional_type, direction::back)>::value);

        static_assert(range::has<range::callable::drop(forward_type)>::value);
        static_assert(range::has<range::callable::drop(
                          forward_type, direction::front)>::value);
        static_assert(!range::has<range::callable::drop(
                          forward_type, direction::back)>::value);

        // Only for rvalue input.
        static_assert(range::has<range::callable::drop(input_type)>::value);
        static_assert(range::has<range::callable::drop(
                          input_type &&, direction::front)>::value);
        static_assert(!range::has<range::callable::drop(
                          input_type, direction::back)>::value);

        static_assert(!range::has<range::callable::drop(input_type &)>::value);
        static_assert(!range::has<range::callable::drop(
                          input_type &, direction::front)>::value);
        static_assert(!range::has<range::callable::drop(
                          input_type &, direction::back)>::value);

        // drop with increment of 1
        static_assert(range::has<range::callable::drop(
                          random_access_type, rime::int_<1>)>::value);
        static_assert(
            range::has<range::callable::drop(
                random_access_type, rime::int_<1>, direction::front)>::value);
        static_assert(
            range::has<range::callable::drop(
                random_access_type, rime::int_<1>, direction::back)>::value);

        static_assert(range::has<range::callable::drop(
                          bidirectional_type, rime::int_<1>)>::value);
        static_assert(
            range::has<range::callable::drop(
                bidirectional_type, rime::int_<1>, direction::front)>::value);
        static_assert(
            range::has<range::callable::drop(
                bidirectional_type, rime::int_<1>, direction::back)>::value);

        static_assert(range::has<range::callable::drop(
                          forward_type, rime::int_<1>)>::value);
        static_assert(
            range::has<range::callable::drop(
                forward_type, rime::int_<1>, direction::front)>::value);
        static_assert(
            !range::has<range::callable::drop(
                forward_type, rime::int_<1>, direction::back)>::value);

        static_assert(range::has<range::callable::drop(
                          input_type, rime::int_<1>)>::value);
        static_assert(range::has<range::callable::drop(
                          input_type, rime::int_<1>, direction::front)>::value);
        static_assert(!range::has<range::callable::drop(
                          input_type, rime::int_<1>, direction::back)>::value);

        // drop with increment of 2
        static_assert(range::has<range::callable::drop(
                          random_access_type, rime::int_<2>)>::value);
        static_assert(
            range::has<range::callable::drop(
                random_access_type, rime::int_<2>, direction::front)>::value);
        static_assert(
            range::has<range::callable::drop(
                random_access_type, rime::int_<2>, direction::back)>::value);

        static_assert(!range::has<range::callable::drop(
                          bidirectional_type, rime::int_<2>)>::value);
        static_assert(
            !range::has<range::callable::drop(
                bidirectional_type, rime::int_<2>, direction::front)>::value);
        static_assert(
            !range::has<range::callable::drop(
                bidirectional_type, rime::int_<2>, direction::back)>::value);

        static_assert(!range::has<range::callable::drop(
                          forward_type, rime::int_<2>)>::value);
        static_assert(
            !range::has<range::callable::drop(
                forward_type, rime::int_<2>, direction::front)>::value);
        static_assert(
            !range::has<range::callable::drop(
                forward_type, rime::int_<2>, direction::back)>::value);

        static_assert(!range::has<range::callable::drop(
                          input_type, rime::int_<2>)>::value);
        static_assert(!range::has<range::callable::drop(
                          input_type, rime::int_<2>, direction::front)>::value);
        static_assert(!range::has<range::callable::drop(
                          input_type, rime::int_<2>, direction::back)>::value);

        // drop with increment of int
        static_assert(
            range::has<range::callable::drop(random_access_type, int)>::value);
        static_assert(range::has<range::callable::drop(
                          random_access_type, int, direction::front)>::value);
        static_assert(range::has<range::callable::drop(
                          random_access_type, int, direction::back)>::value);

        static_assert(
            !range::has<range::callable::drop(bidirectional_type, int)>::value);
        static_assert(!range::has<range::callable::drop(
                          bidirectional_type, int, direction::front)>::value);
        static_assert(!range::has<range::callable::drop(
                          bidirectional_type, int, direction::back)>::value);

        static_assert(
            !range::has<range::callable::drop(forward_type, int)>::value);
        static_assert(!range::has<range::callable::drop(
                          forward_type, int, direction::front)>::value);
        static_assert(!range::has<range::callable::drop(
                          forward_type, int, direction::back)>::value);

        static_assert(
            !range::has<range::callable::drop(input_type, int)>::value);
        static_assert(!range::has<range::callable::drop(
                          input_type, int, direction::front)>::value);
        static_assert(!range::has<range::callable::drop(
                          input_type, int, direction::back)>::value);

        // chop.
        static_assert(
            range::has<range::callable::chop(random_access_type)>::value);
        static_assert(range::has<range::callable::chop(
                          random_access_type, direction::front)>::value);
        static_assert(range::has<range::callable::chop(
                          random_access_type, direction::back)>::value);

        static_assert(
            range::has<range::callable::chop(bidirectional_type)>::value);
        static_assert(range::has<range::callable::chop(
                          bidirectional_type, direction::front)>::value);
        static_assert(range::has<range::callable::chop(
                          bidirectional_type, direction::back)>::value);

        static_assert(range::has<range::callable::chop(forward_type)>::value);
        static_assert(range::has<range::callable::chop(
                          forward_type, direction::front)>::value);
        static_assert(!range::has<range::callable::chop(
                          forward_type, direction::back)>::value);

        // Only for rvalue input.
        static_assert(range::has<range::callable::chop(input_type)>::value);
        static_assert(range::has<range::callable::chop(
                          input_type &&, direction::front)>::value);
        static_assert(!range::has<range::callable::chop(
                          input_type, direction::back)>::value);

        static_assert(!range::has<range::callable::chop(input_type &)>::value);
        static_assert(!range::has<range::callable::chop(
                          input_type &, direction::front)>::value);
        static_assert(!range::has<range::callable::chop(
                          input_type &, direction::back)>::value);

        // chop_in_place: only for lvalue references.
        static_assert(!range::has<range::callable::chop_in_place(
                          random_access_type)>::value);
        static_assert(range::has<range::callable::chop_in_place(
                          random_access_type &)>::value);
        static_assert(range::has<range::callable::chop_in_place(
                          random_access_type &, direction::front)>::value);
        static_assert(range::has<range::callable::chop_in_place(
                          random_access_type &, direction::back)>::value);

        static_assert(!range::has<range::callable::chop_in_place(
                          bidirectional_type &&)>::value);
        static_assert(range::has<range::callable::chop_in_place(
                          bidirectional_type &)>::value);
        static_assert(range::has<range::callable::chop_in_place(
                          bidirectional_type &, direction::front)>::value);
        static_assert(range::has<range::callable::chop_in_place(
                          bidirectional_type &, direction::back)>::value);

        static_assert(
            !range::has<range::callable::chop_in_place(forward_type)>::value);
        static_assert(
            range::has<range::callable::chop_in_place(forward_type &)>::value);
        static_assert(range::has<range::callable::chop_in_place(
                          forward_type &, direction::front)>::value);
        static_assert(!range::has<range::callable::chop_in_place(
                          forward_type &, direction::back)>::value);

        static_assert(
            !range::has<range::callable::chop_in_place(input_type)>::value);
        static_assert(
            range::has<range::callable::chop_in_place(input_type &)>::value);
        static_assert(range::has<range::callable::chop_in_place(
                          input_type &, direction::front)>::value);
        static_assert(!range::has<range::callable::chop_in_place(
                          input_type &, direction::back)>::value);
    }

    // Spot check result_of::
    {
        // view
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::view(
                          random_access_type)>::type,
                      random_access_type>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::view(
                          bidirectional_type &, direction::back)>::type,
                      bidirectional_type &>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::view(
                          forward_type const &, direction::front &)>::type,
                      forward_type const &>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::view(
                          input_type, direction::front &)>::type,
                      input_type>);

        // forward_view.
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::forward_view(
                          random_access_type)>::type,
                      random_access_type &&>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::forward_view(
                          bidirectional_type &, direction::back)>::type,
                      bidirectional_type &>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::forward_view(
                          forward_type const &, direction::front &)>::type,
                      forward_type const &>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::forward_view(
                          input_type, direction::front &)>::type,
                      input_type &&>);

        // empty
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::empty(
                          random_access_type)>::type,
                      bool>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::empty(
                          bidirectional_type, direction::back)>::type,
                      bool>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::empty(
                          forward_type, direction::front)>::type,
                      bool>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::empty(
                          input_type, direction::front)>::type,
                      bool>);

        // size returns an unsigned integer.
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::size(
                          random_access_type)>::type,
                      std::size_t>);

        // first
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::first(
                          random_access_type)>::type,
                      int &>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::first(
                          bidirectional_type, direction::back)>::type,
                      double &>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::first(
                          const_bidirectional_type, direction::back)>::type,
                      double const &>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::first(
                          forward_type, direction::front)>::type,
                      char &>);
        // For input ranges, "first" should return the value_type.
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::first(
                          input_type, direction::front)>::type,
                      float>);

        // drop
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::drop(
                          random_access_type)>::type,
                      random_access_type>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::drop(
                          bidirectional_type &, direction::back)>::type,
                      bidirectional_type>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::drop(
                          forward_type)>::type,
                      forward_type>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::drop(
                          input_type)>::type,
                      input_type>);

        // chop.
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::chop(
                          random_access_type)>::type,
                      range::chopped<int &, random_access_type>>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::chop(
                          bidirectional_type &, direction::back)>::type,
                      range::chopped<double &, bidirectional_type>>);
        static_assert(
            std::is_same_v<
                typename range::result_of<range::callable::chop(
                    const_bidirectional_type &, direction::back)>::type,
                range::chopped<double const &, const_bidirectional_type>>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::chop(
                          forward_type)>::type,
                      range::chopped<char &, forward_type>>);
        // For input ranges, return a value, never a reference.
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::chop(
                          input_type &&)>::type,
                      range::chopped<float, input_type>>);

        // chop_in_place returns the same as "first" (and mutates the range).
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::chop_in_place(
                          random_access_type &)>::type,
                      int &>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::chop_in_place(
                          bidirectional_type &, direction::back)>::type,
                      double &>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::chop_in_place(
                          const_bidirectional_type &, direction::back)>::type,
                      double const &>);
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::chop_in_place(
                          forward_type &, direction::front)>::type,
                      char &>);
        // For input ranges, "chop_in_place" should return the value_type.
        static_assert(std::is_same_v<
                      typename range::result_of<range::callable::chop_in_place(
                          input_type &, direction::front)>::type,
                      float>);
    }
}

BOOST_AUTO_TEST_CASE(test_range_iterator_range_not_default_constructible)
{
    // An iterator_range must always be constructed from a begin and an end.
    static_assert(!std::is_default_constructible<random_access_type>::value);
    static_assert(!std::is_default_constructible<bidirectional_type>::value);
    static_assert(
        !std::is_default_constructible<const_bidirectional_type>::value);
    static_assert(!std::is_default_constructible<forward_type>::value);
    static_assert(!std::is_default_constructible<input_type>::value);

    // Construction from begin and end iterators is still possible.
    static_assert(std::is_constructible<
                  random_access_type, random_access_container_type::iterator,
                  random_access_container_type::iterator>::value);
    static_assert(std::is_constructible<
                  input_type, input_iterator_type, input_iterator_type>::value);
}

BOOST_AUTO_TEST_CASE(test_range_iterator_range_dynamic)
{
    using range::back;
    using range::chop;
    using range::chop_in_place;
    using range::drop;
    using range::empty;
    using range::first;
    using range::front;
    using range::size;
    using range::view;

    random_access_container_type random_access_container;
    bidirectional_container_type bidirectional_container;
    forward_container_type forward_container;
    std::string s("");

    {
        random_access_type r(
            random_access_container.begin(), random_access_container.end());
        bidirectional_type b(
            bidirectional_container.begin(), bidirectional_container.end());
        const_bidirectional_type cb(
            bidirectional_container.begin(), bidirectional_container.end());
        forward_type f(forward_container.begin(), forward_container.end());

        std::stringstream stream(s);
        auto i = input_type(input_iterator_type(stream), input_iterator_type());

        BOOST_CHECK(range::empty(view(r)));
        BOOST_CHECK_EQUAL(range::size(r), 0u);
        BOOST_CHECK(range::empty(b));
        BOOST_CHECK(range::empty(cb));
        BOOST_CHECK(range::empty(view(f)));
        BOOST_CHECK(range::empty(i));

        random_access_type r2 = r;
        bidirectional_type b2 = b;
        const_bidirectional_type cb2 = cb;
        forward_type f2 = f;
        // Copying is disabled for input ranges.
        // input_type i2 = i;
        static_assert(
            std::is_constructible<forward_type, forward_type &>::value);
        static_assert(!std::is_constructible<input_type, input_type &>::value);

        BOOST_CHECK(range::empty(view(r2)));
        BOOST_CHECK_EQUAL(range::size(r2), 0u);
        BOOST_CHECK(range::empty(b2));
        BOOST_CHECK(range::empty(cb2));
        BOOST_CHECK(range::empty(view(f2)));
        // BOOST_CHECK (range::empty (i2));

        random_access_type r3 = std::move(r);
        bidirectional_type b3 = std::move(b);
        const_bidirectional_type cb3 = std::move(cb);
        forward_type f3 = std::move(f);
        input_type i3 = std::move(i);

        BOOST_CHECK(range::empty(view(r3)));
        BOOST_CHECK_EQUAL(range::size(r3), 0u);
        BOOST_CHECK(range::empty(b3));
        BOOST_CHECK(range::empty(cb3));
        BOOST_CHECK(range::empty(view(f3)));
        BOOST_CHECK(range::empty(i3));
    }

    random_access_container.push_back(3);
    bidirectional_container.push_back(4.3);
    forward_container.push_front('9');
    s = "19.5";

    {
        random_access_type r(
            random_access_container.begin(), random_access_container.end());
        bidirectional_type b(
            bidirectional_container.begin(), bidirectional_container.end());
        const_bidirectional_type cb(
            bidirectional_container.begin(), bidirectional_container.end());
        forward_type f(forward_container.begin(), forward_container.end());
        std::stringstream stream(s);
        auto i = input_type(input_iterator_type(stream), input_iterator_type());

        BOOST_CHECK(!empty(r));
        BOOST_CHECK_EQUAL(size(r), 1u);
        BOOST_CHECK_EQUAL(first(r), 3);
        BOOST_CHECK_EQUAL(first(r, back), 3);
        BOOST_CHECK(empty(drop(r)));
        BOOST_CHECK(empty(drop(r, front)));
        BOOST_CHECK(empty(drop(r, back)));
        BOOST_CHECK(empty(drop(r, 1, front)));
        BOOST_CHECK(empty(drop(r, 1, back)));
        {
            auto chopped = range::chop(r);
            BOOST_CHECK_EQUAL(chopped.first(), 3);
            BOOST_CHECK(empty(chopped.rest()));
        }
        {
            auto chopped = range::chop(r, back);
            BOOST_CHECK_EQUAL(chopped.first(), 3);
            BOOST_CHECK(empty(chopped.rest()));
        }
        {
            auto element = chop_in_place(r, back);
            BOOST_CHECK_EQUAL(element, 3);
            BOOST_CHECK(empty(r));
        }

        BOOST_CHECK(!empty(b));
        BOOST_CHECK_EQUAL(first(view(b, front)), 4.3);
        BOOST_CHECK_EQUAL(first(b, back), 4.3);
        BOOST_CHECK(empty(drop(b)));
        BOOST_CHECK(empty(drop(b, front)));
        BOOST_CHECK(empty(drop(b, back)));
        {
            auto chopped = range::chop(b, back);
            BOOST_CHECK_EQUAL(chopped.first(), 4.3);
            BOOST_CHECK(empty(chopped.rest()));
        }
        {
            auto chopped = range::chop(b);
            BOOST_CHECK_EQUAL(chopped.first(), 4.3);
            BOOST_CHECK(empty(chopped.rest()));
        }
        {
            auto element = chop_in_place(b);
            BOOST_CHECK_EQUAL(element, 4.3);
            BOOST_CHECK(empty(b));
        }

        BOOST_CHECK(!empty(cb));
        BOOST_CHECK_EQUAL(first(cb), 4.3);
        BOOST_CHECK_EQUAL(first(cb, back), 4.3);
        BOOST_CHECK(empty(drop(cb)));
        BOOST_CHECK(empty(drop(cb, front)));
        BOOST_CHECK(empty(drop(cb, back)));
        {
            auto chopped = range::chop(cb, back);
            BOOST_CHECK_EQUAL(chopped.first(), 4.3);
            BOOST_CHECK(empty(chopped.rest()));
        }
        {
            auto chopped = range::chop(cb);
            BOOST_CHECK_EQUAL(chopped.first(), 4.3);
            BOOST_CHECK(empty(chopped.rest()));
        }
        {
            auto element = chop_in_place(cb);
            BOOST_CHECK_EQUAL(element, 4.3);
            BOOST_CHECK(empty(cb));
        }

        BOOST_CHECK(!empty(f));
        BOOST_CHECK_EQUAL(first(f), '9');
        BOOST_CHECK(empty(drop(view(f, back))));
        BOOST_CHECK(empty(drop(f, front)));
        {
            auto chopped = range::chop(f);
            BOOST_CHECK_EQUAL(chopped.first(), '9');
            BOOST_CHECK(empty(chopped.rest()));
        }
        {
            auto chopped = range::chop(f);
            BOOST_CHECK_EQUAL(chopped.first(), '9');
            BOOST_CHECK(empty(chopped.rest()));
        }
        {
            auto element = chop_in_place(f);
            BOOST_CHECK_EQUAL(element, '9');
            BOOST_CHECK(empty(f));
        }

        BOOST_CHECK(!empty(i));
        {
            auto chopped = range::chop(std::move(i));
            BOOST_CHECK_EQUAL(chopped.first(), 19.5f);
            BOOST_CHECK(empty(chopped.rest()));
        }
    }

    // Test input iterator separately: it can only be moved.
    {
        std::stringstream stream(s);
        auto i = input_type(input_iterator_type(stream), input_iterator_type());
        BOOST_CHECK(!empty(i));
        BOOST_CHECK_EQUAL(first(std::move(i)), 19.5f);
    }
    {
        std::stringstream stream(s);
        auto i = input_type(input_iterator_type(stream), input_iterator_type());
        BOOST_CHECK(!empty(i));
        BOOST_CHECK(empty(drop(std::move(i))));
    }

    random_access_container.push_back(5);
    random_access_container.push_back(7);
    random_access_container.push_back(9);

    bidirectional_container.push_back(4.5);
    bidirectional_container.push_back(4.7);
    bidirectional_container.push_back(4.9);

    forward_container.push_front('7');
    forward_container.push_front('5');
    forward_container.push_front('3');

    {
        random_access_type r(
            random_access_container.begin(), random_access_container.end());
        bidirectional_type b(
            bidirectional_container.begin(), bidirectional_container.end());
        const_bidirectional_type cb(
            bidirectional_container.begin(), bidirectional_container.end());
        forward_type f(forward_container.begin(), forward_container.end());

        // Extensive checks on random_access_type.
        BOOST_CHECK(!empty(r));
        BOOST_CHECK_EQUAL(size(r), 4u);
        BOOST_CHECK_EQUAL(first(r), 3);
        BOOST_CHECK_EQUAL(first(r, back), 9);
        BOOST_CHECK(!empty(drop(r)));
        BOOST_CHECK(!empty(drop(r, back)));
        BOOST_CHECK(empty(drop(r, 4)));
        BOOST_CHECK(empty(drop(r, 4, back)));

        BOOST_CHECK_EQUAL(first(drop(r)), 5);
        BOOST_CHECK_EQUAL(first(drop(drop(r))), 7);
        BOOST_CHECK_EQUAL(first(drop(drop(drop(r)))), 9);
        BOOST_CHECK_EQUAL(first(drop(r, 1)), 5);
        BOOST_CHECK_EQUAL(first(drop(r, rime::int_<1>())), 5);
        BOOST_CHECK_EQUAL(first(drop(r, 2)), 7);
        BOOST_CHECK_EQUAL(first(drop(r, rime::int_<2>())), 7);
        BOOST_CHECK_EQUAL(first(drop(r, 3)), 9);
        BOOST_CHECK_EQUAL(first(drop(r, rime::int_<3>())), 9);

        BOOST_CHECK_EQUAL(first(drop(r), back), 9);
        BOOST_CHECK_EQUAL(first(drop(drop(r)), back), 9);
        BOOST_CHECK_EQUAL(first(drop(drop(drop(r))), back), 9);
        BOOST_CHECK_EQUAL(first(drop(view(r, back), 1), back), 9);
        BOOST_CHECK_EQUAL(first(drop(r, rime::int_<1>()), back), 9);
        BOOST_CHECK_EQUAL(first(drop(r, 2), back), 9);
        BOOST_CHECK_EQUAL(first(drop(r, rime::int_<2>()), back), 9);
        BOOST_CHECK_EQUAL(first(drop(r, 3), back), 9);
        BOOST_CHECK_EQUAL(first(drop(r, rime::int_<3>()), back), 9);

        BOOST_CHECK_EQUAL(first(drop(r, back), back), 7);
        BOOST_CHECK_EQUAL(first(drop(drop(r, back)), back), 7);
        BOOST_CHECK_EQUAL(first(drop(drop(drop(r, back))), back), 7);
        BOOST_CHECK_EQUAL(first(drop(r, 1, back), back), 7);
        BOOST_CHECK_EQUAL(first(drop(r, rime::int_<1>(), back), back), 7);
        BOOST_CHECK_EQUAL(first(drop(r, 2, back), back), 5);
        BOOST_CHECK_EQUAL(first(drop(r, rime::int_<2>(), back), back), 5);
        BOOST_CHECK_EQUAL(first(drop(r, 3, back), back), 3);
        BOOST_CHECK_EQUAL(first(drop(r, rime::int_<3>(), back), back), 3);

        // begin() and end() should be the same as the original container.

        BOOST_CHECK(range::begin(r) == random_access_container.begin());
        BOOST_CHECK(range::end(r) == random_access_container.end());
        BOOST_CHECK(range::begin(b) == bidirectional_container.begin());
        BOOST_CHECK(range::end(b) == bidirectional_container.end());
        BOOST_CHECK(range::begin(cb) == bidirectional_container.begin());
        BOOST_CHECK(range::end(cb) == bidirectional_container.end());
        BOOST_CHECK(range::begin(f) == forward_container.begin());
        BOOST_CHECK(range::end(f) == forward_container.end());

        // begin() and end() should allow C++11 range-based for loops.
        {
            int sum = 0;
            for (int i : r) {
                sum += i;
            }
            BOOST_CHECK_EQUAL(sum, 3 + 5 + 7 + 9);
        }
        {
            double sum = 0;
            for (double d : b) {
                sum += d;
            }
            BOOST_CHECK_EQUAL(sum, 4.3 + 4.5 + 4.7 + 4.9);
        }
        {
            double sum = 0;
            for (double d : cb) {
                sum += d;
            }
            BOOST_CHECK_EQUAL(sum, 4.3 + 4.5 + 4.7 + 4.9);
        }
        {
            int sum = 0;
            for (char c : f) {
                sum += c - '0';
            }
            BOOST_CHECK_EQUAL(sum, 3 + 5 + 7 + 9);
        }

        // Mutate original container.
        first(r) = 30;
        BOOST_CHECK_EQUAL(random_access_container.front(), 30);
        first(drop(r, back), back) = 70;
        BOOST_CHECK_EQUAL(random_access_container[2], 70);

        // 30 5 70 9
        {
            auto value = chop_in_place(r, back);
            BOOST_CHECK_EQUAL(value, 9);

            value = chop_in_place(r, front);
            BOOST_CHECK_EQUAL(value, 30);
            BOOST_CHECK_EQUAL(size(r), 2u);

            auto chopped = chop(r, back);
            BOOST_CHECK_EQUAL(chopped.first(), 70);
            BOOST_CHECK_EQUAL(size(chopped.rest()), 1u);

            // The first element may be a reference to an int, but this should
            // change the reference, not change the original value in the
            // container:
            chopped = chop(chopped.rest());
            BOOST_CHECK_EQUAL(random_access_container[2], 70);
            BOOST_CHECK_EQUAL(chopped.first(), 5);
            BOOST_CHECK(empty(chopped.rest()));
        }

        // Spot checks on (const_)bidirectional_type.
        BOOST_CHECK(!empty(b));
        BOOST_CHECK_EQUAL(first(b), 4.3);
        BOOST_CHECK_EQUAL(first(drop(b)), 4.5);
        BOOST_CHECK_EQUAL(first(drop(drop(b))), 4.7);
        BOOST_CHECK_EQUAL(first(drop(drop(drop(b)))), 4.9);

        BOOST_CHECK_EQUAL(first(cb, back), 4.9);
        BOOST_CHECK_EQUAL(first(drop(cb, back), back), 4.7);
        BOOST_CHECK_EQUAL(first(drop(drop(cb, back), back), back), 4.5);
        BOOST_CHECK_EQUAL(
            first(drop(drop(drop(cb, back), back), back), back), 4.3);

        BOOST_CHECK(empty(drop(drop(drop(drop(b))))));
        BOOST_CHECK(empty(drop(drop(drop(drop(cb), back)), back)));

        first(drop(b, back), back) = 123.4;
        BOOST_CHECK_EQUAL(
            *std::prev(std::prev(bidirectional_container.end())), 123.4);

        // Spot checks on forward_type.
        BOOST_CHECK(!empty(f));
        BOOST_CHECK_EQUAL(first(f), '3');
        BOOST_CHECK_EQUAL(first(drop(f)), '5');
        BOOST_CHECK_EQUAL(first(drop(drop(f))), '7');
        BOOST_CHECK_EQUAL(first(drop(drop(drop(f)))), '9');

        BOOST_CHECK(!empty(f));
        BOOST_CHECK(!empty(drop(f)));
        BOOST_CHECK(!empty(drop(drop(f))));
        BOOST_CHECK(!empty(drop(drop(drop(f)))));
        BOOST_CHECK(empty(drop(drop(drop(drop(f))))));

        first(drop(f)) = 'a';
        BOOST_CHECK_EQUAL(*std::next(forward_container.begin()), 'a');

        // Check assignable without changing original container.
        random_access_container_type random_access_container_2(
            random_access_container);
        r = random_access_type(
            random_access_container_2.begin(), random_access_container_2.end());
        BOOST_CHECK_EQUAL(random_access_container[0], 30);
        BOOST_CHECK_EQUAL(random_access_container[1], 5);
        BOOST_CHECK_EQUAL(random_access_container[2], 70);
        BOOST_CHECK_EQUAL(random_access_container[3], 9);

        // Change entries in random_access_container_2.
        first(r) = 90;
        first(drop(r)) = 91;
        BOOST_CHECK_EQUAL(random_access_container_2[0], 90);
        BOOST_CHECK_EQUAL(random_access_container_2[1], 91);
        // random_access_container should be unchanged.
        BOOST_CHECK_EQUAL(random_access_container[0], 30);
        BOOST_CHECK_EQUAL(random_access_container[1], 5);
    }

    // Check input_type separately.
    s = "19.5 18 17.25 16";
    {
        std::stringstream stream(s);
        auto i = input_type(input_iterator_type(stream), input_iterator_type());

        auto chopped = chop(std::move(i));
        BOOST_CHECK_EQUAL(chopped.first(), 19.5f);
        BOOST_CHECK(!empty(chopped.rest()));

        input_type i2 = chopped.move_rest();
        BOOST_CHECK(!empty(i2));

        chopped = chop(std::move(i2));
        BOOST_CHECK_EQUAL(chopped.first(), 18.f);
        BOOST_CHECK(!empty(chopped.rest()));

        i2 = chopped.move_rest();

        auto value = chop_in_place(i2);
        BOOST_CHECK_EQUAL(value, 17.25f);
        BOOST_CHECK(!empty(i2));

        value = chop_in_place(i2);
        BOOST_CHECK_EQUAL(value, 16);
        BOOST_CHECK(empty(i2));
    }
    // first and drop: only possible with temporaries.
    {
        std::stringstream stream(s);
        BOOST_CHECK_EQUAL(
            first(
                input_type(input_iterator_type(stream), input_iterator_type())),
            19.5f);
    }
    {
        std::stringstream stream(s);
        BOOST_CHECK_EQUAL(
            first(drop(input_type(
                input_iterator_type(stream), input_iterator_type()))),
            18.f);
    }
    {
        std::stringstream stream(s);
        BOOST_CHECK_EQUAL(
            first(drop(drop(input_type(
                input_iterator_type(stream), input_iterator_type())))),
            17.25f);
    }
    {
        std::stringstream stream(s);
        BOOST_CHECK_EQUAL(
            first(drop(drop(drop(input_type(
                input_iterator_type(stream), input_iterator_type()))))),
            16.f);
    }

    // begin() and end() work.
    s = "19.5 18 17.25 16";
    {
        std::stringstream stream(s);
        auto i = input_type(input_iterator_type(stream), input_iterator_type());

        float sum = 0;
        for (float f : i) {
            sum += f;
        }
        BOOST_CHECK_EQUAL(sum, 19.5f + 18.f + 17.25f + 16.f);
    }
}

/* Conversion between iterator_range types. */

/**
Input iterator that behaves exactly like std::istream_iterator<float> but is a
different type, which std::istream_iterator<float> converts to.
The standard library does not seem to have a pair of input iterators where one
converts to the other.
*/
struct converted_input_iterator : input_iterator_type
{
    converted_input_iterator(input_iterator_type const & that)
    : input_iterator_type(that)
    {}
};

BOOST_AUTO_TEST_CASE(test_range_iterator_range_conversion_static)
{
    typedef range::iterator_range<random_access_container_type::const_iterator>
        const_random_access_type;
    typedef range::iterator_range<forward_container_type::const_iterator>
        const_forward_type;
    typedef range::iterator_range<converted_input_iterator>
        converted_input_type;

    // Non-const to const: implicit conversion from lvalues and rvalues.
    static_assert(std::is_convertible<
                  random_access_type &, const_random_access_type>::value);
    static_assert(std::is_convertible<
                  random_access_type const &, const_random_access_type>::value);
    static_assert(std::is_convertible<
                  random_access_type &&, const_random_access_type>::value);
    static_assert(std::is_convertible<
                  bidirectional_type &, const_bidirectional_type>::value);
    static_assert(std::is_convertible<
                  bidirectional_type &&, const_bidirectional_type>::value);
    static_assert(
        std::is_convertible<forward_type const &, const_forward_type>::value);
    static_assert(
        std::is_convertible<forward_type &&, const_forward_type>::value);

    // Const to non-const: not possible.
    static_assert(!std::is_constructible<
                  random_access_type, const_random_access_type>::value);
    static_assert(!std::is_constructible<
                  random_access_type, const_random_access_type &>::value);
    static_assert(!std::is_constructible<
                  bidirectional_type, const_bidirectional_type>::value);
    static_assert(!std::is_constructible<
                  forward_type, const_forward_type const &>::value);

    // Unrelated iterator types: not possible.
    static_assert(
        !std::is_constructible<random_access_type, bidirectional_type>::value);
    static_assert(!std::is_constructible<
                  const_bidirectional_type, random_access_type>::value);

    // Input ranges: only from rvalues, since they cannot be copied.
    static_assert(
        std::is_convertible<input_type &&, converted_input_type>::value);
    static_assert(
        !std::is_constructible<converted_input_type, input_type &>::value);
    static_assert(!std::is_constructible<
                  converted_input_type, input_type const &>::value);

    // Assignment works through the implicit conversion.
    static_assert(std::is_assignable<
                  const_random_access_type &, random_access_type &>::value);
    static_assert(!std::is_assignable<
                  random_access_type &, const_random_access_type &>::value);
    static_assert(
        std::is_assignable<converted_input_type &, input_type &&>::value);
    static_assert(
        !std::is_assignable<converted_input_type &, input_type &>::value);
}

BOOST_AUTO_TEST_CASE(test_range_iterator_range_conversion_dynamic)
{
    using range::back;
    using range::chop;
    using range::drop;
    using range::empty;
    using range::first;
    using range::front;
    using range::size;

    typedef range::iterator_range<random_access_container_type::const_iterator>
        const_random_access_type;

    // Random access: std::vector <int>.
    {
        random_access_container_type v;
        v.push_back(4);
        v.push_back(5);
        v.push_back(6);

        random_access_type r(v.begin(), v.end());

        // Copy-convert from lvalue.
        const_random_access_type cr = r;
        static_assert(std::is_same<decltype(first(cr)), int const &>::value);
        BOOST_CHECK_EQUAL(size(cr), 3u);
        BOOST_CHECK_EQUAL(first(cr), 4);
        BOOST_CHECK_EQUAL(first(cr, back), 6);
        BOOST_CHECK(cr.begin() == v.cbegin());
        BOOST_CHECK(cr.end() == v.cend());

        // The original range is still usable and refers to the same elements.
        BOOST_CHECK_EQUAL(size(r), 3u);
        first(r) = 7;
        BOOST_CHECK_EQUAL(first(cr), 7);
        BOOST_CHECK_EQUAL(&first(cr), &first(r));

        // Convert from rvalue.
        const_random_access_type cr2 = drop(r);
        BOOST_CHECK_EQUAL(size(cr2), 2u);
        BOOST_CHECK_EQUAL(first(cr2), 5);

        // Convert from range::make_iterator_range on a non-const container.
        const_random_access_type cr3 = range::make_iterator_range(v);
        BOOST_CHECK_EQUAL(size(cr3), 3u);
        BOOST_CHECK_EQUAL(first(cr3), 7);

        // Assignment.
        cr3 = drop(r, 2);
        BOOST_CHECK_EQUAL(size(cr3), 1u);
        BOOST_CHECK_EQUAL(first(cr3), 6);
        cr3 = r;
        BOOST_CHECK_EQUAL(size(cr3), 3u);
    }

    // Bidirectional: std::list <double>.
    {
        bidirectional_container_type l;
        l.push_back(1.5);
        l.push_back(2.5);

        bidirectional_type b(l.begin(), l.end());
        const_bidirectional_type cb = b;
        static_assert(std::is_same<decltype(first(cb)), double const &>::value);
        BOOST_CHECK_EQUAL(first(cb), 1.5);
        BOOST_CHECK_EQUAL(first(cb, back), 2.5);

        auto chopped = chop(cb);
        BOOST_CHECK_EQUAL(chopped.first(), 1.5);
        BOOST_CHECK_EQUAL(first(chopped.rest()), 2.5);

        const_bidirectional_type cb2 = std::move(b);
        BOOST_CHECK_EQUAL(first(cb2), 1.5);
        BOOST_CHECK_EQUAL(first(drop(cb2)), 2.5);
        BOOST_CHECK(empty(drop(drop(cb2, back), back)));
    }

    // Forward: std::forward_list <char>.
    {
        typedef range::iterator_range<forward_container_type::const_iterator>
            const_forward_type;

        forward_container_type fl;
        fl.push_front('b');
        fl.push_front('a');

        forward_type f(fl.begin(), fl.end());
        const_forward_type cf = f;
        static_assert(std::is_same<decltype(first(cf)), char const &>::value);
        BOOST_CHECK_EQUAL(first(cf), 'a');
        BOOST_CHECK_EQUAL(first(drop(cf)), 'b');
        BOOST_CHECK(empty(drop(drop(cf))));
    }

    // Input iterators.
    {
        typedef range::iterator_range<converted_input_iterator>
            converted_input_type;

        std::stringstream stream("1.5 2.5 3.5");
        input_type i {input_iterator_type(stream), input_iterator_type()};

        converted_input_type ci = std::move(i);
        static_assert(
            std::is_same<decltype(range::chop_in_place(ci)), float>::value);
        BOOST_CHECK_EQUAL(range::chop_in_place(ci), 1.5f);
        BOOST_CHECK_EQUAL(range::chop_in_place(ci), 2.5f);
        BOOST_CHECK(!empty(ci));
        BOOST_CHECK_EQUAL(range::chop_in_place(ci), 3.5f);
        BOOST_CHECK(empty(ci));
    }
}

BOOST_AUTO_TEST_CASE(test_make_iterator_range)
{
    using range::at;
    using range::empty;
    using range::first;
    using range::size;

    // Silly arguments.
    static_assert(
        !range::has<range::callable::make_iterator_range(int)>::value);
    static_assert(
        !range::has<range::callable::make_iterator_range(int, int)>::value);
    static_assert(
        !range::has<range::callable::make_iterator_range(double, int)>::value);
    static_assert(!range::has<range::callable::make_iterator_range(
                      double, int, int)>::value);

    std::vector<int> v;

    // Pass in a container.
    static_assert(
        range::has<range::callable::make_iterator_range(decltype(v))>::value);
    static_assert(std::is_same_v<
                  range::result_of<range::callable::make_iterator_range(
                      decltype((v)))>::type,
                  random_access_type>);

    // Pass in two iterators.
    static_assert(range::has<range::callable::make_iterator_range(
                      decltype(v.begin()), decltype(v.end()))>::value);
    static_assert(std::is_same_v<
                  range::result_of<range::callable::make_iterator_range(
                      decltype(v.begin()), decltype(v.end()))>::type,
                  random_access_type>);

    auto ir = range::make_iterator_range(v);
    static_assert(std::is_same_v<decltype(ir), random_access_type>);

    BOOST_CHECK(empty(ir));

    BOOST_CHECK(v.begin() == ir.begin());
    BOOST_CHECK(v.end() == ir.end());

    v.push_back(4);
    v.push_back(7);
    ir = range::make_iterator_range(v);

    BOOST_CHECK(v.begin() == ir.begin());
    BOOST_CHECK(v.end() == ir.end());

    BOOST_CHECK_EQUAL(size(ir), 2u);
    BOOST_CHECK_EQUAL(first(ir), 4);
    BOOST_CHECK_EQUAL(at(ir, 1), 7);

    v.push_back(27);

    auto ir2 = range::make_iterator_range(v.begin(), v.end());
    BOOST_CHECK(v.begin() == ir2.begin());
    BOOST_CHECK(v.end() == ir2.end());

    BOOST_CHECK_EQUAL(size(ir2), 3u);
    BOOST_CHECK_EQUAL(first(ir2), 4);
    BOOST_CHECK_EQUAL(at(ir2, 1), 7);
    BOOST_CHECK_EQUAL(at(ir2, 2), 27);

#if !defined(BOOST_NO_INITIALIZER_LISTS)
    auto initializer_list = {6, 32};
    auto ilir = range::make_iterator_range(initializer_list);

    BOOST_CHECK_EQUAL(size(ilir), 2u);
    BOOST_CHECK_EQUAL(first(ilir), 6);
    BOOST_CHECK_EQUAL(at(ilir, 1), 32);
#endif
}


/*
A container of a type from namespace range makes argument-dependent lookup find
range::begin and range::end as well as std::begin and std::end.
This used to make unqualified calls to begin() ambiguous, so that
make_iterator_range failed on the container.
*/
BOOST_AUTO_TEST_CASE(test_make_iterator_range_container_of_range_types)
{
    random_access_container_type v;
    v.push_back(4);
    v.push_back(7);

    std::vector<random_access_type> ranges;
    ranges.push_back(range::make_iterator_range(v));
    ranges.push_back(range::make_iterator_range(v.begin() + 1, v.end()));

    {
        using std::begin;
        using std::end;
        BOOST_CHECK(begin(ranges) == ranges.begin());
        BOOST_CHECK(end(ranges) == ranges.end());
    }

    auto outer = range::make_iterator_range(ranges);
    BOOST_CHECK_EQUAL(range::size(outer), 2u);
    BOOST_CHECK_EQUAL(range::size(range::first(outer)), 2u);
    BOOST_CHECK_EQUAL(range::first(range::first(outer)), 4);
    BOOST_CHECK_EQUAL(range::first(range::at(outer, 1)), 7);

    auto const_outer = range::make_iterator_range(
        static_cast<std::vector<random_access_type> const &>(ranges));
    BOOST_CHECK_EQUAL(range::size(const_outer), 2u);

    std::vector<range::tuple<int>> tuples;
    tuples.push_back(range::make_tuple(5));
    {
        using std::begin;
        BOOST_CHECK(begin(tuples) == tuples.begin());
    }
    auto tuple_range = range::make_iterator_range(tuples);
    BOOST_CHECK_EQUAL(range::size(tuple_range), 1u);
    BOOST_CHECK_EQUAL(range::first(range::first(tuple_range)), 5);

    // range::begin and range::end, called qualified, still work for types
    // that also have member begin() and end().
    BOOST_CHECK(range::begin(ranges.front()) == v.begin());
    BOOST_CHECK(range::end(ranges.front()) == v.end());
}

BOOST_AUTO_TEST_SUITE_END()
