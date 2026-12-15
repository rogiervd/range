// SPDX-FileCopyrightText: Copyright 2014 Rogier van Dalen
//
// SPDX-License-Identifier: Apache-2.0

#define BOOST_TEST_MODULE test_container_test
#include "utility/test/boost_unit_test.hpp"

#include "container_test.hpp"

BOOST_AUTO_TEST_SUITE (test_container_test)

BOOST_AUTO_TEST_CASE (test_container_test_choices) {
    range::test::all_choices c;
    bool done = false;
    for (int i = 0; i != 6; ++ i) {
        for (int j = 0; j != 8-i; ++ j) {
            BOOST_CHECK (!done);
            c.start();
            int n = c (6);
            BOOST_CHECK_EQUAL (n, i);
            n = c (8-i);
            BOOST_CHECK_EQUAL (n, j);

            done = !c.next();
        }
    }
    BOOST_CHECK (done);
}

BOOST_AUTO_TEST_SUITE_END()
