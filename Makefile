NAME        = cub3D
BONUS_NAME  = cub3D_bonus

CC          = cc
CFLAGS      = -Wall -Wextra -Werror
CSTD        = -std=gnu17

INC         = -I inc/
HEADERS     = inc/cub3d.h $(LIBFT_DIR)includes/libft.h $(MLX_DIR)mlx.h

LIBFT_DIR   = libs/libft/
LIBFT       = $(LIBFT_DIR)libft.a
MLX_DIR     = libs/minilibx-linux/
MLX         = $(MLX_DIR)libmlx.a
LIBS        = $(LIBFT) $(MLX) -lXext -lX11 -lm

SRC_DIR     = src/
OBJ_DIR     = obj/

SRC_FILES   = main.c \
			  parser/parse_scene.c \
			  parser/read_file.c \
			  parser/parse_elements.c \
			  parser/parse_values.c \
			  parser/parse_map.c \
			  parser/check_map.c \
			  init/init_game.c \
			  init/init_player.c \
			  render/raycast.c \
			  render/draw_column.c \
			  render/render.c \
			  render/frame.c \
			  events/hooks.c \
			  events/keys.c \
			  events/controls.c \
			  utils/error.c \
			  utils/cleanup.c \
			  utils/str_utils.c \
			  utils/map_utils.c

OBJS        = $(addprefix $(OBJ_DIR), $(SRC_FILES:.c=.o))
MOVE_OBJ    = $(OBJ_DIR)events/move.o
BONUS_OBJ   = $(OBJ_DIR)events/move_bonus.o

GREEN       = \033[0;32m
YELLOW      = \033[0;33m
RESET       = \033[0m

all: $(NAME)

$(NAME): $(MOVE_OBJ)
$(BONUS_NAME): $(BONUS_OBJ)

$(NAME) $(BONUS_NAME): $(LIBFT) $(MLX) $(OBJS)
	@echo "$(YELLOW)Linking $@...$(RESET)"
	@$(CC) $(CFLAGS) $(filter %.o,$^) $(LIBS) -o $@
	@echo "$(GREEN)Done! ./$@ is ready.$(RESET)"

$(LIBFT): FORCE
	@$(MAKE) -C $(LIBFT_DIR) --no-print-directory

$(MLX): FORCE
	@echo "$(YELLOW)Building minilibx...$(RESET)"
	@$(MAKE) -C $(MLX_DIR) -f Makefile.mk INC=/usr/include \
		CC="$(CC) $(CSTD)" --no-print-directory > /dev/null

$(OBJ_DIR)%.o: $(SRC_DIR)%.c $(HEADERS)
	@mkdir -p $(dir $@)
	@echo "Compiling $<..."
	@$(CC) $(CFLAGS) $(CSTD) $(INC) -c $< -o $@

clean:
	@echo "$(YELLOW)Cleaning objects...$(RESET)"
	@rm -rf $(OBJ_DIR)
	@$(MAKE) -C $(LIBFT_DIR) clean --no-print-directory
	@$(MAKE) -C $(MLX_DIR) -f Makefile.mk clean > /dev/null 2>&1

fclean: clean
	@echo "$(YELLOW)Cleaning executable...$(RESET)"
	@rm -f $(NAME) $(BONUS_NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean --no-print-directory

re:
	@$(MAKE) fclean --no-print-directory
	@$(MAKE) all --no-print-directory

bonus: $(BONUS_NAME)

FORCE:

.PHONY: all clean fclean re bonus FORCE
