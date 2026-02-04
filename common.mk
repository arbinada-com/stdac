RELEASE ?= 0

ifeq ($(RELEASE), 0)
	CFG_CXXFLAGS = -DDEBUG -g
	LIBNAME = stdacd
	LIB_FILENAME = libstdacd.a
else
	CFG_CXXFLAGS = -DNDEBUG -o2
	LIBNAME = stdac
	LIB_FILENAME = libstdac.a
endif

COMMON_CXXFLAGS = -pipe -std=c++20 -pthread -D_REENTRANT -Wall -W -fPIC $(CFG_CXXFLAGS)
COMMON_LDFLAGS  = -l$(LIBNAME) -lpq -lsybdb -lfmt -lpthread
