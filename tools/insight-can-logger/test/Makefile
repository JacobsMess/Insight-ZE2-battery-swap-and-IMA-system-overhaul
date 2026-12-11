# Host tests: make -C test
CFLAGS = -std=c11 -Wall -Wextra -Werror -I../main
test: test_main.c ../main/gvret.c ../main/mcp2515_timing.c ../main/diag.c ../main/rewrite.c ../main/ctrl.c $(wildcard ../main/*.h)
	$(CC) $(CFLAGS) -o $@ $(filter %.c,$^)
	./test
# stdin/stdout wrapper used by tools/insight-live's tests to check its Python copy of the overrides
rewrite_cli: rewrite_cli.c ../main/rewrite.c ../main/rewrite.h
	$(CC) $(CFLAGS) -o $@ $(filter %.c,$^)
clean:
	rm -f test rewrite_cli
.PHONY: clean
