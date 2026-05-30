cmake_minimum_required(VERSION 4.2)
project(lcd C)

set(CMAKE_C_STANDARD 17)

add_library(lcd.h STATIC lcd.c)