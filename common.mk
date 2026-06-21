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

# Provider selection: set PROVIDERS="POSTGRESQL SQLSERVER MYSQL" or leave empty for ALL.
# Example:
#	make PROVIDERS="POSTGRESQL"
PROVIDERS ?= ALL

PROVIDER_CXXFLAGS :=
PROVIDER_LDFLAGS  :=
PROVIDER_SOURCES  :=

ifneq (,$(filter ALL POSTGRESQL,$(PROVIDERS)))
PROVIDER_CXXFLAGS += -DSTDAC_PROVIDER_POSTGRESQL
PROVIDER_LDFLAGS  += -lpq
PROVIDER_SOURCES  += providers/postgres_data_provider.cpp
endif

ifneq (,$(filter ALL SQLSERVER,$(PROVIDERS)))
PROVIDER_CXXFLAGS += -DSTDAC_PROVIDER_SQLSERVER
PROVIDER_LDFLAGS  += -lsybdb
PROVIDER_SOURCES  += providers/mssql_data_provider.cpp \
	providers/mssql_metadata.cpp \
	providers/mssql_generators.cpp
endif

ifneq (,$(filter ALL MYSQL,$(PROVIDERS)))
PROVIDER_CXXFLAGS += -DSTDAC_PROVIDER_MYSQL
PROVIDER_LDFLAGS  += -lmysqlcppconn
PROVIDER_SOURCES  += providers/mysql_data_provider.cpp
endif

COMMON_CXXFLAGS = -pipe -std=c++20 -pthread -D_REENTRANT -Wall -W -fPIC $(CFG_CXXFLAGS) $(PROVIDER_CXXFLAGS)
COMMON_LDFLAGS  = -l$(LIBNAME) $(PROVIDER_LDFLAGS) -lfmt -lpthread
