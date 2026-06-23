NAME        := ft_nm
BUILD_DIR   := ./build
SRC_DIR     := ./srcs
SRC			:= 		main.c \
					open_64.c \
					print_section_64.c \
					type_64.c \
					utils_64.c \
					merge-sort_64.c \
					open_32.c \
					print_section_32.c \
					type_32.c \
					utils_32.c \
					merge-sort_32.c \
					ft_strcasecmp.c \
					ft_printf.c 
# Transform .c files into their respective .o files in the build directory
OBJS        := $(SRC:%.c=$(BUILD_DIR)/%.o)

INC_DIRS    := ./include
INC_FLAGS   := $(addprefix -I, $(INC_DIRS))
CFLAGS      := $(INC_FLAGS) -g -Wall -Wextra -Werror -D DEBUG=1 -D CORRUPT=0
CC          := gcc

# Targets that don't correspond to filenames
.PHONY: all clean fclean re

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(OBJS) -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Rule for compiling C source files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all
