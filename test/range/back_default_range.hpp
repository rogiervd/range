// SPDX-FileCopyrightText: Copyright 2026 Rogier van Dalen
//
// SPDX-License-Identifier: Apache-2.0

/** \file
Provide a range wrapper for testing the Range library.
*/

#ifndef RANGE_TEST_BACK_DEFAULT_RANGE_HPP_INCLUDED
#define RANGE_TEST_BACK_DEFAULT_RANGE_HPP_INCLUDED

#include <type_traits>
#include <utility>

#include "utility/returns.hpp"

#include "range/core.hpp"
#include "range/direction.hpp"
#include "range/helper/underlying.hpp"

/**
Wrapper range whose default direction is \c range::back instead of
\c range::front.
Everything else is forwarded to the underlying range.
This makes it possible to test whether algorithms pass the direction on
consistently, instead of falling back to the default direction.
*/
template <class Underlying> class back_default_range
{
public:
    typedef Underlying underlying_type;

private:
    Underlying underlying_;

    template <class Wrapper>
    friend class range::helper::callable::get_underlying;

public:
    explicit back_default_range(Underlying const & underlying)
    : underlying_(underlying)
    {}
};

/**
Wrap a view in a back_default_range.
*/
template <class Underlying>
inline back_default_range<typename std::decay<Underlying>::type>
    make_back_default_range(Underlying && underlying)
{
    return back_default_range<typename std::decay<Underlying>::type>(
        std::forward<Underlying>(underlying));
}

/**
Produce a view on the range with default direction \c range::back.
*/
template <class Range> inline auto back_default_view(Range && range)
    RETURNS(make_back_default_range(range::view(std::forward<Range>(range))));

struct back_default_range_tag {};

namespace range {
template <class Underlying>
struct tag_of_qualified<back_default_range<Underlying>>
{
    typedef back_default_range_tag type;
};
}  // namespace range

template <class Range> inline direction::back implement_default_direction(
    back_default_range_tag const &, Range &&)
{
    return range::back;
}

template <class Range, class Direction> auto implement_empty(
    back_default_range_tag const &, Range && range, Direction const & direction)
    RETURNS(
        range::empty(range::helper::get_underlying<Range>(range), direction));

template <class Range, class Direction> auto implement_size(
    back_default_range_tag const &, Range && range, Direction const & direction)
    RETURNS(
        range::size(range::helper::get_underlying<Range>(range), direction));

template <class Range, class Direction> auto implement_first(
    back_default_range_tag const &, Range && range, Direction const & direction)
    RETURNS(
        range::first(range::helper::get_underlying<Range>(range), direction));

template <class Range, class Increment, class Direction> auto implement_drop(
    back_default_range_tag const &, Range && range, Increment const & increment,
    Direction const & direction)
    RETURNS(make_back_default_range(
        range::drop(
            range::helper::get_underlying<Range>(range), increment,
            direction)));

#endif  // RANGE_TEST_BACK_DEFAULT_RANGE_HPP_INCLUDED
