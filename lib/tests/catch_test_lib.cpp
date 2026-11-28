#include "catch.hpp"
#include "image_enhancer_lib.hpp"

TEST_CASE("ImageEnhancerLib basic functionality", "[ImageEnhancerLib]") {
    // Example test case
    REQUIRE(img_enh::test_parallel() == 0);
}