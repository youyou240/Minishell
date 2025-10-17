NAME = minishell

CC = cc
CFLAGS = -Wall -Wextra -Werror -g3

LIBFT = libft/libft.a
RM = rm -f
LIBS = -lreadline

SRCS = main.c\
    exec/builtin_long.c exec/builtin.c exec/builtin2.c exec/cmd_exec.c exec/cmd_exec2.c \
    exec/env_manager_utils.c exec/env_manager.c exec/exec.c exec/export.c exec/logical_exec.c \
    exec/memory.c exec/pipe_exec.c exec/redir_collect.c exec/redir_exec.c exec/redir_heredoc.c \
    exec/redir_run.c exec/redir_setup.c exec/redir_types.c exec/redir_types2.c \
    Parsing/Ast/ast_builder_utils.c Parsing/Ast/ast_builder.c Parsing/Ast/create_cmd_node.c \
    Parsing/Ast/create_cmd_utils.c Parsing/Ast/create_pipe_node.c Parsing/Ast/create_redir_node.c \
    Parsing/Ast/parentheses.c Parsing/Ast/wildcards.c \
    Parsing/expand/expand_string_variables.c Parsing/expand/expand_token_if_var.c Parsing/expand/expand_utils.c \
    Parsing/split/ft_quotes.c Parsing/split/ft_split_utils.c Parsing/split/ft_split.c \
    Parsing/Tokenize/quote_utils.c Parsing/Tokenize/tokenize.c
	
OBJ_DIR = obj
OBJS = $(patsubst %.c,$(OBJ_DIR)/%.o,$(SRCS))

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@

all: $(LIBFT) $(NAME)

$(LIBFT):
	@echo "building libft.."
	@$(MAKE) -s -C libft

$(NAME): $(OBJS)
	@@echo "Minishell ready !"
	@$(CC) $(CFLAGS) -o $(NAME) $(OBJS) $(LIBFT) $(LIBS)

clean:
	@$(RM) $(OBJS)
	@$(MAKE) -s -C libft clean

fclean: clean
	@$(RM) $(NAME)
	@$(MAKE) -s -C libft fclean
	@$(RM) -r $(OBJ_DIR)

re: fclean all

.PHONY: all clean fclean re
