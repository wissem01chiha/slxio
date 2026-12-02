#include <doctest.h>
#include "Color.h"

namespace slxio
{
    TEST_CASE("Construct a color object from vector test")
    {
        std::vector<uint32_t> vec = {1, 2, 3};
        Color c = Color::fromVector(vec);
        Color cc(1, 2, 3);
        CHECK(cc == c);
    }
} // namespace slxio
