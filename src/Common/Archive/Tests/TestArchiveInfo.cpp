#include "ArchiveInfo.h"
#include <doctest.h>

namespace slxio
{
    namespace
    {
        // get the full path to the test data directory data/
        fs::path TestDataDir()
        {
            return fs::path(__FILE__).parent_path().parent_path() / "Tests/data";
        }
    } // namespace
    TEST_CASE("Get archive information return valid struct test")
    {
        fs::path file = TestDataDir() / "Asset1.zip";
        ArchiveInfo info = GetArchiveInfo(file);
        CHECK(!info.m_empty);
        CHECK(info.m_extension == "zip");
        CHECK(info.m_size == 63574);
    }
} // namespace slxio