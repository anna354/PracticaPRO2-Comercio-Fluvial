#!/bin/bash

read -p "Cantidad de archivos a comparar: " num_files

differences=()

for((i=0; i < num_files; i++)); do
    input_file="i${i}.inp"
    output_file1="o(${i}).txt"
    output_file2="o2(${i}).txt"

    ./program.exe < "$input_file"> "$output_file1"
    ./program2.exe < "$input_file"> "$output_file2"

    if ! diff -q "$output_file1" "$output_file2"; then
        echo "Diferences found in file $input_file"
        differences+=("$input_file")
    else
        echo "No diferences in file $input_file"
        rm "$input_file"
    fi
done

echo "Diferencias encontradas en los siguientes archivos: "
for file in "${differences[@]}"; do
    echo "$file"
done