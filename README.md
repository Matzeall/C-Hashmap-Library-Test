# C - Library Test Project

This is just a Test Project where I can get familiar with writing libaries in C.
The library is split into the include/ & src/ folders and the program that uses this library is stored in apps/
The main app is a WordCounter which analyses any plain-text file using the hashmap library to do it's counting.

# Build

```bash
cmake --build build/                  # <-- builds library and program
cd build/ && make                     #    (the same)

cmake -B build/                       # <-- updates the Makefile e.g. after adding new files
cd build/ && cmake ..                 #    (the same)

valgrind --leak-check=full ./build/program {args} # memory leak check
```
