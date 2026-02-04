all: stdac stdac_tests examples

stdac:
	$(MAKE) -C src

stdac_tests:
	$(MAKE) -C tests

examples:
	$(MAKE) -C examples/connect

clean:
	$(MAKE) -C src clean
	$(MAKE) -C tests clean
	$(MAKE) -C examples/connect clean

test:
	@echo $(wildcard ./src/**/*.cpp ./src/*.cpp)

.PHONY: all clean
