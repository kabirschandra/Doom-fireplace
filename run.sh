mkdir -p ./bin
clang ./src/main.c $(pkg-config --cflags --libs sdl3) -Wall -Werror -fsanitize=address -g -o ./bin/main_bin && ./bin/main_bin

