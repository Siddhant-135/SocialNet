#!/bin/bash

# Compile the SocialNet Simulator
# g++ -std=c++17 -02 -Wall -Wextra -Iinclude -o socialnet main.cpp socialnet.cpp friends.cpp posts.cpp hashmap.cpp input.cpp 
g++ -std=c++17 -O2 -Wall -Wextra main.cpp socialnet.cpp friends.cpp posts.cpp hashmap.cpp input.cpp -o socialnet

if [ $? -eq 0 ]; then
    echo "Compilation successful! Executable 'socialnet' created."
else
    echo "Compilation failed!"
    exit 1
fi
