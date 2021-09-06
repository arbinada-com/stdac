@echo off

::
:: Create "setenv_custom.cmd" file to define initialize variables
::
if exist setenv_custom.cmd @call setenv_custom.cmd

if "%QT_VERSION_HOME%"=="" set QT_VERSION_HOME=C:\Qt\5.15.2
if "%QT_MSVC_W32_HOME%"=="" set QT_MSVC_W32_HOME=%QT_VERSION_HOME%\msvc2019
set QT_MSVC_W32_BIN=%QT_MSVC_W32_HOME%\bin
if "%QT_MSVC_W64_HOME%"=="" set QT_MSVC_W64_HOME=%QT_VERSION_HOME%\msvc2019_64
set QT_MSVC_W64_BIN=%QT_MSVC_W64_HOME%\bin

