CC = clang
FILES = src/main.c glad/src/glad.c src/readShaderFile.c \
		src/mesh.c src/shader.c src/window.c

FLAGS = -Wall -Wextra -I. -Iglad/include \
		-Werror=implicit-function-declaration
LIBS = -lglfw -lGL -lm -ldl
APP = app

.PHONY: run clean build

build:
	$(CC) $(FLAGS) $(FILES) $(LIBS) -o $(APP)
	@echo "Successfully Compiled"

run: build
	@./$(APP)

clean:
	@if [ -f $(APP) ]; then \
		rm -f $(APP); \
		echo "Removed"; \
	else \
		echo "Nothing to clean"; \
	fi