#!/bin/bash -eu

# This script is meant to be run by
# https://github.com/google/oss-fuzz/blob/master/projects/cci/Dockerfile

mkdir build
cd build
cmake -DBUILD_SHARED_LIBS=OFF -DENABLE_CI_TEST=OFF ..
make -j$(nproc)

$CXX $CXXFLAGS $SRC/cci/fuzzing/cci_read_fuzzer.c -I. \
    -o $OUT/cci_read_fuzzer \
    $LIB_FUZZING_ENGINE $SRC/cci/build/libcci.a

find $SRC/cci/fuzzing/inputs -name "*" | \
     xargs zip $OUT/cci_read_fuzzer_seed_corpus.zip

cp $SRC/cci/fuzzing/ci.dict $OUT/cci_read_fuzzer.dict
