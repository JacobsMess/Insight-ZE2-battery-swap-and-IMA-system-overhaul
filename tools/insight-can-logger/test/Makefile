# Host tests: make -C test
CFLAGS = -std=c11 -Wall -Wextra -Werror -I../main
test: test_main.c ../main/gvret.c ../main/mcp2515_timing.c ../main/diag.c
	$(CC) $(CFLAGS) -o $@ $^
	./test
clean:
	rm -f test
.PHONY: clean
