CC     := gcc
CFLAGS := -Wall -Wextra -g -DUNIT_TEST -I../inc -Iunity 
BUILD  := build
TESTS  := $(patsubst unit/%.c,$(BUILD)/%,$(wildcard unit/test_*.c))

.PHONY: test clean
test: $(TESTS)
	@for t in $(TESTS); do ./$$t || exit 1; done

# test_gpio.c is linked with ../src/gpio.c, if that file exists
.SECONDEXPANSION:
$(BUILD)/test_%: unit/test_%.c unity/unity.c $$(wildcard ../src/$$*.c) | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD):
	mkdir -p $@

clean:
	rm -rf $(BUILD)
