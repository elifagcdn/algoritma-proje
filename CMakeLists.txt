cmake_minimum_required(VERSION 3.10)
project(algoritmaproje C)

set(CMAKE_C_STANDARD 11)

add_executable(distance distance.c)
add_executable(position position.c)

# kelime listesi derleme klasörüne kopyalanır
configure_file(words.txt words.txt COPYONLY)
