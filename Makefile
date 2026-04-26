CC       := gcc
CPPFLAGS := -Isrc
CFLAGS   := -std=gnu99 -Wall -Wextra -pedantic
LDFLAGS  := -lm

TARGET := ./r3ndr
BUILD  := ./build
SRCS   := $(wildcard src/*.c)
OBJS   := $(patsubst src/%.c,$(BUILD)/%.o,$(SRCS))
DEPS   := $(OBJS:.o=.d)

.PHONY: all clean debug clean_objs

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $^ -o $@ $(LDFLAGS)

$(BUILD)/%.o: src/%.c | $(BUILD)
	$(CC) $(CFLAGS) $(CPPFLAGS) -MMD -MP -c $< -o $@

$(BUILD):
	mkdir -p $@

debug: CFLAGS+=-g
debug: $(TARGET)

clean_objs:
	rm -rf $(OBJS)

clean:
	rm -rf $(BUILD) $(TARGET)

-include $(DEPS)
