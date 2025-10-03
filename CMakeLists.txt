cmake_minimum_required(VERSION 3.28.1)

project(mark-sweep-gc)
add_executable(ms-gc stack.c vm.c main.c sneknew.c snekobject.c)