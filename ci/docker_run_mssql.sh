#!/bin/bash

sudo docker run -e "ACCEPT_EULA=Y" -e "MSSQL_SA_PASSWORD=PassW0rd" \
   -p 1433:1433 --name mssql_stdac --hostname mssql_stdac \
   -d --rm \
   mcr.microsoft.com/mssql/server:2022-latest