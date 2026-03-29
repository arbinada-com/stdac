# ST DAC

Database access components for C++ applications

Supported DBMS:

- MySQL
- PostgreSQL
- SQL Server

# How to build

## Dependencies

### FMT library

As GCC/stdlib++ do not support `std::format` yet, you have to install FMT (version 9.1.0 or later)

    sudo apt install libfmt-dev

* [Insatallation guide](https://fmt.dev/latest/get-started/#installation)
* [GitHub repository](https://github.com/fmtlib/fmt)

### Googletest

Google test framework (version 12.x or later) is required only if you want to build also the tests.

* [GitHub repository](https://github.com/google/googletest)

Example:

    cd ~/
    wget https://github.com/google/googletest/archive/refs/tags/release-1.12.1.tar.gz
    tar xf release-1.12.1.tar.gz
    cd googletest-release-1.12.1
    cmake CMakeLists.txt
    sudo make install

### Database connectivity

#### PostgreSQL

PostgreSQL PQ libriry (version 14.9 or later)

* [GitHub repository](https://github.com/lib/pq)

Example:

    sudo apt install libpq-dev

#### MySQL

MySQL C++ connector library (version 7.5 or later)

* [MySQL Connector/C++ Documentation](https://dev.mysql.com/doc/dev/connector-cpp/latest/)

Example:

    sudo apt install libmysqlcppconn-dev

#### Microsoft SQL Server

* FreeTDS library

Example (Ubuntu)

    sudo apt install freetds-dev freetds-bin

## Build

| Variable | Values | Default |
|---|---|---|
| `RELEASE` | `0` (debug), `1` (release) | `0` |
| `PROVIDERS` | `ALL`, `POSTGRESQL`, `SQLSERVER`, `MYSQL` (space-separated) | `ALL` |

### Examples

Build everything (library + tests + examples), debug:

    make

Build library only, release:

    make clean
    make stdac RELEASE=1

Build with PostgreSQL provider only:

    make clean
    make PROVIDERS="POSTGRESQL"

Build with multiple providers:

    make clean
    make PROVIDERS="POSTGRESQL SQLSERVER"

Build tests:

    make stdac_tests

Build examples:

    make examples

Run tests:

    ./bin/stdac-tests