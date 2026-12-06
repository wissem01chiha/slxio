#include <doctest.h>
#include "BuildObject.h"

namespace slxio
{
    TEST_CASE("Build object aggregation test")
    {
        BuildObject obj1{ErrorCode::Ok, nullptr, {}};
        BuildObject obj2{ErrorCode::InvalidArgument, nullptr, {}};
        BuildObject obj3{ErrorCode::InvalidDataType, nullptr, {}};

        std::vector<BuildObject> objects = {obj1, obj2, obj3};
        BuildObject aggregated = Aggregate(objects);

        CHECK(aggregated.m_error == ErrorCode::InvalidArgument);
        CHECK(aggregated.m_children.size() == 3);
    }

    TEST_CASE("Build object message test")
    {
        BuildObject obj1{ErrorCode::Ok, nullptr, {}};
        BuildObject obj2{ErrorCode::InvalidArgument, nullptr, {}};
        BuildObject obj3{ErrorCode::InvalidDataType, nullptr, {}};

        std::vector<BuildObject> objects = {obj1, obj2, obj3};
        BuildObject aggregated = Aggregate(objects);
        std::string message = Message(aggregated);
        INFO(message);
        const std::string expect =
            "[2, invalid argument, [[0, success], [2, invalid argument], [3, invalid data type]]]";
        CHECK(message == expect);

        BuildObject nested{ErrorCode::InvalidOperation, nullptr, {obj1, obj2}};
        std::string nestedMessage = Message(nested);
        INFO(nestedMessage);
        CHECK(nestedMessage == "[6, invalid operation or operation not allowed, [[0, success], [2, "
                               "invalid argument]]]");
    }
} // namespace slxio
