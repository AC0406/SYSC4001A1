#!/bin/bash
for i in {1..20}
do
  ./bin/interrupts input_files/trace${i}.txt input_files/vector_table.txt input_files/device_table.txt output_files/execution${i}.txt
done

