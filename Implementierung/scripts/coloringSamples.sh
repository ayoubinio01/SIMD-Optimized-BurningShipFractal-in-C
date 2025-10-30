#!/usr/bin/env bash

# Generiert Samples for die Färbungsstrategien

mkdir outputs

../main -o outputs/coloringSample0.bmp -V1 -C0
../main -o outputs/coloringSample1.bmp -V1 -C1
../main -o outputs/coloringSample2.bmp -V1 -C2
