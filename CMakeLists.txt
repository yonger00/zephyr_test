cmake_minimum_required(VERSION 3.20)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(apollo5_band_s8)

target_sources(app PRIVATE src/main.c)
