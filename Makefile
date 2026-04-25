CFLAGS := -std=gnu99 -Wall -Wextra -pedantic -lm

main: main.c

.PHONY: debug
debug: CFLAGS+=-g
debug: main


