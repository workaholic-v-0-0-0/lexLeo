#!/bin/bash

for i in {1..50} ; do printf "\n" ; done
cmake --build build --target deploy_docs
