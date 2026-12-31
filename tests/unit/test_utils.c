#include "utils.h"
#include "unity.h"


char buf[16];

void setUp(void){}
void tearDown(void) {}


void test_itos_positive(void)
{
  TEST_ASSERT_EQUAL_STRING_MESSAGE("1234", itoa(1234, buf, 10), "joly good");
  
}

int main(void)
{
  UNITY_BEGIN();
  RUN_TEST(test_itos_positive);
  return UNITY_END();
}

