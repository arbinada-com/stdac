#!/bin/bash

function check_last()
{
    if [ $1 -ne 0 ]; then
        popd > /dev/null
        echo "!!! Error(s) occurred !!!"
        exit $1
    fi
}

compiler_spec=linux-g++
for arg; do
    if [ "$arg" = "clang" ]; then
        compiler_spec=linux-clang
    fi
done
echo "Compiler spec: $compiler_spec"

echo "Generating stdac library makefiles..."
pushd ../stdac > /dev/null
qmake stdac.pro -spec $compiler_spec "CONFIG+=debug stdac_gen_makefile" -nocache -nodepend
check_last $?
qmake stdac.pro -spec $compiler_spec "CONFIG+=stdac_gen_makefile" -nocache -nodepend
check_last $?
echo "Done"

echo
echo "Generating stdac tests makefiles..."
cd ../stdac-test
qmake stdac-test.pro -spec $compiler_spec "CONFIG+=debug stdac_gen_makefile" -nocache -nodepend
check_last $?
qmake stdac-test.pro -spec $compiler_spec "CONFIG+=stdac_gen_makefile" -nocache -nodepend
check_last $?
echo "Done"

echo "All makefiles done"

popd > /dev/null
exit 0
