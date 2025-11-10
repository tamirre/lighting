#!/bin/bash

# gcc asteroids.c -Wall -o asteroids -Ithird_party/include -lraylib -lm -ldl -lpthread -lGL
gcc -fsanitize=address -g main.c -Wall -o light -Ithird_party/include -lraylib -lm -ldl -lpthread -lGL
