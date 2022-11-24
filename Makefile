#
# ST DAC build (GNU make)
#
ifeq "$(config)" "debug"
	DEBUG = 1
	CONFIG_SUBDIR = debug
else
	RELEASE = 1
	CONFIG_SUBDIR = release
endif

STDAC_HOME = $(dir $(realpath $(firstword $(MAKEFILE_LIST))))
BIN_HOME = $(STDAC_HOME)bin
BIN_OUTPUT = $(BIN_HOME)/$(CONFIG_SUBDIR)
OBJ_HOME = $(STDAC_HOME)obj
OBJ_OUTPUT = $(OBJ_HOME)/$(CONFIG_SUBDIR)
PUBLIC_INC_DIR = $(STDAC_HOME)include
CXX = g++
CXXFLAGS = -std=c++17 -pipe -pthread -fconcepts -g -fPIC -Wall
ifdef DEBUG
	CXXFLAGS += -O0 -DDEBUG
else
	CXXFLAGS += -O2
endif
INCPATH = -I. -I$(PUBLIC_INC_DIR) -I$(STDAC_HOME)src
LINK = g++
LFLAGS =
LIBS = -L/usr/local/lib -L$(BIN_OUTPUT) -lstdac -lgtest -lgtest_main -lpthread
AR = ar rcs

MKDIR_P := mkdir -p

SRC_LIB =
include ./src/module.mk
SRC_LIB2 = $(foreach src_file, $(SRC_LIB), src/$(src_file))
SRC_TEST =
include ./tests/module.mk
SRC_TEST2 = $(foreach src_file, $(SRC_TEST), tests/$(src_file))

OBJS_LIB = $(foreach src_file, $(SRC_LIB2), $(OBJ_OUTPUT)/$(basename $(src_file)).o)
OBJS_TEST = $(foreach src_file, $(SRC_TEST2), $(OBJ_OUTPUT)/$(basename $(src_file)).o)

$(BIN_OUTPUT)/libstdac.a: $(OBJS_LIB)
	$(MKDIR_P) $(dir $@)
	$(AR) $@ $(OBJS_LIB)

$(BIN_OUTPUT)/stdac_tests: $(OBJS_TEST)
	$(MKDIR_P) $(dir $@)
#	$(CXX) $(OBJS_TEST) -o $@ $(LFLAGS)
	$(LINK) $(LFLAGS) $(OBJS_TEST) -o $@ $(LIBS)

$(OBJ_OUTPUT)/%.o: %.cpp
	@echo $(dir $@)
	$(MKDIR_P) $(dir $@)
	$(CXX) $(CXXFLAGS) $(INCPATH) -c $< -o $@

default: debug_info libstdac tests

libstdac: $(BIN_OUTPUT)/libstdac.a

tests: $(BIN_OUTPUT)/stdac_tests

.PHONY: all
all: debug_info clean libstdac tests

debug_info:
	@echo OBJS_LIB: $(OBJS_LIB)
	@echo OBJS_TEST: $(OBJS_TEST)
	@echo LIBS: $(LIBS)
	@echo config: $(config)
	@echo CONFIG_SUBDIR: $(CONFIG_SUBDIR)

.PHONY: clean cleanall help
clean:
	rm -rf $(OBJ_OUTPUT)
	rm -rf $(BIN_OUTPUT)

cleanall:
	rm -rf $(OBJ_HOME)
	rm -rf $(BIN_HOME)

help:
	@echo "Usage:"
	@echo "   make [config=(debug|release)] <target>"
	@echo "config is release by default"
