# ST DAC

Database access components for C++ applications

Supported DBMS:

- MySQL
- PostgreSQL
- SQL Server

# How to build

## Dependencies

### FMT library

As GCC/stdlib++ do not support `std::format` yet, you have to install FMT

* [Insatallation guide](https://fmt.dev/latest/usage.html)
* [GitHub repository](https://github.com/fmtlib/fmt)

Example (static library):

    cd ~/
    git clone https://github.com/fmtlib/fmt.git
    mkdir build
    cd build
    cmake -DCMAKE_POSITION_INDEPENDENT_CODE=TRUE ..
    make
    sudo make install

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

* [Install the Microsoft ODBC driver for SQL Server (Linux)](https://learn.microsoft.com/en-us/sql/connect/odbc/linux-mac/installing-the-microsoft-odbc-driver-for-sql-server)
* [Download for Windows](https://learn.microsoft.com/en-us/sql/connect/odbc/download-odbc-driver-for-sql-server)

Example (Ubuntu)

    curl https://packages.microsoft.com/keys/microsoft.asc | sudo tee /etc/apt/trusted.gpg.d/microsoft.asc
    curl https://packages.microsoft.com/config/ubuntu/$(lsb_release -rs)/prod.list | sudo tee /etc/apt/sources.list.d/mssql-release.list
    sudo apt-get update
    sudo ACCEPT_EULA=Y apt-get install -y msodbcsql18 unixodbc-dev mssql-tools
    
* FreeTDS library

Example (Ubuntu)

    sudo apt install freetds-dev freetds-bin

## Build library only

Build configuration is "Release" by default. Go to `stdac-lib` directory.

    mkdir build
    cd build
    cmake ..
    make

## Build with tests

Same as for library but use the `stdac-test` directory

