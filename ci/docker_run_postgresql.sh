#!/bin/bash

sudo docker run -d --rm -e 'POSTGRES_PASSWORD=PassW0rd' -p 5432:5432 --name postgres_stdac library/postgres:latest