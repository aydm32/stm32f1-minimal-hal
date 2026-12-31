#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

void test_unity_works(void) {
    TEST_ASSERT_EQUAL_HEX32(0x60, 0b11 << 5);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_unity_works);
    return UNITY_END();
}
