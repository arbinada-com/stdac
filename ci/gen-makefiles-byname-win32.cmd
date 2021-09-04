@echo off

if "%QMAKE_EXE%"=="" (
    echo.Variable QMAKE_EXE is not specified
	exit /b 1
)

echo.Generating stdac library makefiles...
pushd ..\stdac > nul
"%QMAKE_EXE%" stdac.pro -spec win32-msvc "CONFIG+=debug stdac_gen_makefile" -nocache -nodepend
if errorlevel 1 goto error
"%QMAKE_EXE%" stdac.pro -spec win32-msvc "CONFIG+=stdac_gen_makefile" -nocache -nodepend
if errorlevel 1 goto error

echo.
echo.Generating stdac tests makefiles...
cd ..\stdac-test
"%QMAKE_EXE%" stdac-test.pro -spec win32-msvc "CONFIG+=debug stdac_gen_makefile" -nocache -nodepend
if errorlevel 1 goto error
"%QMAKE_EXE%" stdac-test.pro -spec win32-msvc "CONFIG+=stdac_gen_makefile" -nocache -nodepend
if errorlevel 1 goto error

popd
exit /b 0

:error
set err=errorlevel
popd
echo.FAILED
exit /b %err%
