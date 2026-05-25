#!/bin/bash

curr_dir=$(pwd)

$curr_dir/docker_run_mssql.sh
$curr_dir/docker_run_postgresql.sh
$curr_dir/docker_run_mysql.sh
