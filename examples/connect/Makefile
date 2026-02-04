include ../../common.mk

CXX = g++
CXXFLAGS = $(COMMON_CXXFLAGS)
LDFLAGS = -L../../bin $(COMMON_LDFLAGS)
INCPATH = -I. -I../../include

EXE_NAME = connect

SOURCES = connect.cpp

all: $(EXE_NAME)

$(EXE_NAME):
	@echo "Creating executable $@"
	$(CXX) $(CXXFLAGS) $(INCPATH) $(SOURCES) $(LDFLAGS) -o $@

clean:
	rm -f $(EXE_NAME)

.PHONY: all clean
