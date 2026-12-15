// SPDX-FileCopyrightText: Copyright 2014 Rogier van Dalen
//
// SPDX-License-Identifier: Apache-2.0

#define BOOST_TEST_MODULE test_range_shared_list_full
#include "utility/test/boost_unit_test.hpp"
#include "utility/test/boost_unit_test_command_line.hpp"

#include "container/shared_list.hpp"

#include <memory>
#include "utility/test/test_allocator.hpp"
#include "utility/test/tracked.hpp"

BOOST_AUTO_TEST_SUITE (test_suite_range_shared_list_full)

typedef utility::tracked <int> object_type;
typedef utility::test_allocator <std::allocator <object_type>, false>
    allocator_type;

typedef range::shared_list <object_type, direction::front, allocator_type>
    shared_list;

BOOST_AUTO_TEST_CASE (allocators) {
    std::vector <allocator_type> allocators;
    // utility::thrower thrower;
    utility::tracked_registry r;
    {
        allocators.emplace_back();
        shared_list l1 (allocators.back());
        l1.push (object_type (r, 4));

        allocators.emplace_back();
        shared_list l2 (l1, allocators.back());
        l2.push (object_type (r, 5));
    }
}

BOOST_AUTO_TEST_SUITE_END()
