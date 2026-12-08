/**
 * Copyright (C) 2025 Brandon Zorn
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#include "../utils/printing.hxx"
#include "../utils/types.hxx"
#include "../utils/values.hxx"

#include "ztd/detail/types.hxx"
#include "ztd/extra/glaze.hxx"

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

namespace test
{
template<typename T> struct json_test final
{
    T value = T::unchecked_create(100);
};
} // namespace test

TEMPLATE_LIST_TEST_CASE("glz::meta", "[integer][glaze]", test::integers)
{
    using Integer = TestType;
    using test_struct = test::json_test<Integer>;

    SECTION("basic")
    {
        test_struct t;

        const auto serialized = glz::write_json(t);
        REQUIRE(serialized.has_value());

        const auto deserialized = glz::read_json<test_struct>(serialized.value());
        REQUIRE(deserialized.has_value());

        CHECK(deserialized->value == t.value);
    }

    SECTION("json text")
    {
        const auto serialized = glz::write_json(test_struct{});

        REQUIRE(serialized.has_value());
        CHECK(serialized.value() == R"({"value":100})");
    }

    SECTION("round trip")
    {
        for (const auto v : test::edge_values<Integer>())
        {
            CAPTURE(+v);

            test_struct t{Integer(v)};

            const auto serialized = glz::write_json(t);
            REQUIRE(serialized.has_value());

            const auto deserialized = glz::read_json<test_struct>(serialized.value());
            REQUIRE(deserialized.has_value());

            CHECK(deserialized->value == t.value);
        }
    }
}
