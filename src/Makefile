include ../common.mk

CXX = g++
CXXFLAGS = $(COMMON_CXXFLAGS)
AR = ar
ARFLAGS = rcs
LDFLAGS =
INCPATH = -I. -I../include

BIN_HOME ?= ../bin

OBJ_DIR = ../objs
BIN_DIR = $(BIN_HOME)
SRCDIR = .

SOURCES = command.cpp \
	connection.cpp \
	connection_pool.cpp \
	connection_state.cpp \
	cursor.cpp \
	dataset.cpp \
	exceptions.cpp \
	reader.cpp \
	variants.cpp \
	common/connection_strings.cpp \
	common/metadata.cpp \
	generators/sql_generators.cpp \
	parsers/connection_string_parser.cpp \
	parsers/numeric_parser.cpp \
	parsers/provider_type_parser.cpp \
	parsers/sql_param_parser.cpp \
	providers/data_provider_factory.cpp \
	providers/data_provider_intf.cpp \
	$(PROVIDER_SOURCES) \
	utils/config_utils.cpp \
	utils/locale_utils.cpp \
	utils/string_utils.cpp \
	utils/test_utils.cpp

OBJECTS = $(SOURCES:%.cpp=$(OBJ_DIR)/%.o)

all: $(BIN_DIR)/$(LIB_FILENAME)

$(BIN_DIR)/$(LIB_FILENAME): $(OBJECTS)
	@echo "Creating static library $@"
	@mkdir -p $(OBJ_DIR)
	@mkdir -p $(BIN_DIR)
	$(AR) $(ARFLAGS) $@ $(OBJECTS)

$(OBJ_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INCPATH) -c $< -o $@

clean:
	rm -f $(BIN_DIR)/$(LIB_FILENAME)
	rm -f $(OBJECTS)

.PHONY: all clean
