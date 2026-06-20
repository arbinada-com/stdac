include ../common.mk

CXX = g++
CXXFLAGS = $(COMMON_CXXFLAGS)
LDFLAGS = -L../bin $(COMMON_LDFLAGS) -lgtest_main -lgtest
INCPATH = -I. -I.. -I../include -I../src

BIN_HOME ?= ../bin

EXE_NAME = stdac-tests

OBJ_DIR = ../objs
BIN_DIR = $(BIN_HOME)
SRCDIR = .

SOURCES = \
	dac_fixture.cpp \
	command_test.cpp \
	connection_test.cpp \
	dataset_test.cpp \
	main.cpp \
	variants_test.cpp \
	common/containers_test.cpp \
	common/metadata_test.cpp \
	generators/sql_generators_test.cpp \
	parsers/connection_string_parser_test.cpp \
	parsers/numeric_parser_test.cpp \
	parsers/provider_type_parser_test.cpp \
	parsers/sql_param_parser_test.cpp \
	utils/locale_utils_test.cpp \
	utils/string_utils_test.cpp \
	utils/config_utils_test.cpp

OBJECTS = $(SOURCES:%.cpp=$(OBJ_DIR)/%.o)

all: $(BIN_DIR)/$(EXE_NAME)

$(BIN_DIR)/$(EXE_NAME): $(OBJECTS)
	@echo "Creating executable $@"
# 	@echo "Objects: $(OBJECTS)"
	@mkdir -p $(OBJ_DIR)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(OBJECTS) $(LDFLAGS) -o $@
	@cp -n stdac-test.conf $(BIN_DIR)/stdac-test.conf 2>/dev/null || true

$(OBJ_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INCPATH) -c $< -o $@

# $(BIN_DIR)/$(EXE_NAME):
# 	@echo "Creating executable $@"
# 	$(CXX) $(CXXFLAGS) $(INCPATH) $(SOURCES) $(LDFLAGS) -o $@

clean:
	rm -f $(BIN_DIR)/$(EXE_NAME)
	rm -f $(OBJECTS)

.PHONY: all clean
