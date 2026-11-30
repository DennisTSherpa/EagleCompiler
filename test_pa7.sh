#!/bin/sh
# Author: Amittai Aviram - aviram@bc.edu

# Variable definitions
PROG=eagle
HW=pa7
TARGET=input_${HW}
INPUT=${TARGET}.egl
ASSEM=${TARGET}.s
EXPECTED_VALUE=12

# Remove any remaining artifacts from a previous test run.
make clean > /dev/null
rm -f ${OUTPUT} > /dev/null

# Build the executable (with all warnings and with warnings treated as errors).
echo "Building ${PROG} ..."
make || { echo "Building ${PROG}failed."; exit 1; } 
 
# Run the program with a valid argument.
echo "Compiling ${INPUT} ..."
if [ "$(uname -s)" = "Darwin" ]
then
    ./${PROG} -m ${INPUT}
else
    ./${PROG} ${INPUT}
fi

# Build the output Assembly code into an executable program.
echo "Assembling and linking ..."
gcc ${ASSEM} -o ${TARGET} || { echo "Assembling or linking ${ASSEM} failed."; exit 1; }

# Test whether the resulting program runs and returns
# the expected status code.
echo "Running ${TARGET} ..."
./${TARGET}
if [ "$?" -eq ${EXPECTED_VALUE} ]
then
    echo "PASSED"
else
    echo "FAILED"
fi

# Clean up.
make clean > /dev/null
rm -f ${TARGET} ${ASSEM} > /dev/null

