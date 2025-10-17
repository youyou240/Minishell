/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jrighi <jrighi@gmail.com>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 00:00:00 by <your_login       #+#    #+#             */
/*   Updated: 2025/09/26 00:00:00 by jrighi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <signal.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <fcntl.h>
# include "libft/libft.h"
# include <string.h>
# include <errno.h>
# include <dirent.h>
# include <sys/stat.h>

typedef struct s_shell_state
{
	int		last_exit_status;
	char	**env;
}	t_shell_state;

typedef enum e_node_type
{
	NODE_CMD,
	NODE_OPT,
	NODE_PIPE,
	NODE_REDIR,
	NODE_VAR,
	NODE_TEXT,
	NODE_AND,
	NODE_OR,
	NODE_LPAREN,
	NODE_RPAREN,
	NODE_HEREDOC
}	t_node_type;

typedef struct s_token
{
	t_node_type		token;
	struct s_token	*prev;
	struct s_token	*next;
	char			*str;
	int				was_in_double_quotes;
	int				was_in_simple_quote;
	int				had_space;
}	t_token;

typedef struct s_ast
{
	t_node_type		type;
	struct s_ast	*left;
	struct s_ast	*right;
	char			**argv;
	char			*redir_type;
	char			*file;
	int				heredoc_quoted;
}					t_ast;

// Redirections context
typedef struct s_redir_ctx
{
	char	*out_file;
	char	*in_file;
	char	*append_file;
	int		heredoc_fd;
}	t_redir_ctx;

// signals / exec entry points
void				handle_signals(int sig);
int					execute_simple_command(char **argv, char **envp);
int					execute_command(char **argv, t_shell_state *shell_state);
int					execute_ast(t_ast *node, t_shell_state *shell_state);
char				**ft_realloc(char **tab, int i);
char				*ft_add_space(char *str, int fri);
char				*ft_rem_space(char *str, int fri);
int					ft_find_next_word(char *next_word, char *c);
char				**ms_split(char *s, int i);
char				*ft_quotes(char *input);
size_t				ft_nb_words(char const *s);
int					ft_setchar(char c, char *set);
char				*ft_charcat(char *str, char c);
int					sanitize_arguments(char **argv);
int					handle_cmd_path_error(void);
int					launch_command(char *cmd_path, char **argv, char **envp);

// tokenization / parsing
struct s_token		*ft_tokenize(char **input);
int					check_is_var(char *str);
int					validate_syntax(t_token *token);
void				process_compact(t_token *token, t_shell_state *shell_state,
						t_ast **left);

// AST builder
t_ast				*tokens_to_ast(t_token *token, t_shell_state *shell_state);
t_ast				*toktoastxcreapipe(t_token *token,
						t_shell_state *shell_state, t_ast *left);
t_ast				*create_pipe_node(t_ast *left, t_ast *right,
						t_node_type op_type);
t_ast				*create_cmd_node(t_token *token,
						t_shell_state *shell_state);
t_ast				*create_redir_node(t_token *redir, t_token *file,
						t_ast *left, t_shell_state *shell_state);

// AST command helpers
int					count_cmd_args(t_token *token);
int					handle_wildcard_expansion(t_ast *node, t_token *token,
						int *i, int *argc);
int					copy_simple_arg(t_ast *node, t_token *token, int *i);
void				cleanup_cmd_node(t_ast *node, int i);
int					realloc_argv_if_needed(t_ast *node, int *argc,
						int needed);

// quotes / expansion

char				*detect_and_remove_quotes(char *str,
						int *was_in_double_quotes, int *was_in_simple_quote);
void				process_token_quotes(t_token *token);
char				*expand_string_variables(const char *input,
						t_shell_state *s);
int					expand_token_if_var(t_token *token,
						t_shell_state *shell_state);
int					get_var_name_length(const char *str);
int					get_var_value_size(const char *name, int name_len,
						t_shell_state *s);						
int					get_new_size(const char *input, t_shell_state *s);

// parentheses
t_token				*find_matching_paren(t_token *start);
t_ast				*parse_parentheses(t_token **current,
						t_shell_state *shell_state);

// wildcards
char				**expand_wildcards(char *pattern);
int					match_pattern(char *str, char *pattern);

// exec nodes
int					handle_pipe(t_ast *node,
						t_shell_state *shell_state);
int					handle_redir(t_ast *node,
						t_shell_state *shell_state);
int					handle_and(t_ast *node,
						t_shell_state *shell_state);
int					handle_or(t_ast *node,
						t_shell_state *shell_state);

// builtins
int					is_builtin(char *cmd);
int					execute_builtin(char **argv, t_shell_state *shell_state);
int					builtin_cd(char **argv);
int					builtin_echo(char **argv);
int					builtin_pwd(char **argv);
int					builtin_env(char **argv, t_shell_state *shell_state);
int					builtin_export(char **argv, t_shell_state *shell_state);
int					builtin_unset(char **argv, t_shell_state *shell_state);
int					builtin_exit(char **argv);

// env manager
int					count_env_vars(char **envp);
char				**copy_env(char **envp);
int					find_var_index(char **envp, char *name);
char				**env_set_var(char **envp, char *name, char *value);
char				**env_unset_var(char **envp, char *name);
void				print_env_vars(char **envp);
void				free_env(char **envp);
char				*get_env_value(char *var_name, char **envp);

// free helpers
void				free_token_list(t_token *head);
void				free_argv(char **argv);
void				free_ast(t_ast *node);

// debug
void				ft_printab(char **tab);
void				ft_printoken(t_token *token);
void				ft_printast(t_ast *ast);

// Redirections (exec) API
int					ms_collect_redirections(t_ast *node, t_redir_ctx *ctx,
						t_shell_state *shell_state);
t_ast				*ms_find_cmd_node(t_ast *node);
int					ms_setup_output_redirection(t_redir_ctx *ctx);
int					ms_setup_input_redirection(t_redir_ctx *ctx);
void				ms_cleanup_redir_ctx(t_redir_ctx *ctx);
char				*ms_read_heredoc_input(char *delimiter);
int					ms_fork_and_execute_redir(t_ast *cmd_node,
						t_redir_ctx *ctx, t_shell_state *shell_state);
int					ms_process_redir_type(t_ast *node, t_redir_ctx *ctx,
						t_shell_state *shell_state);
int					handle_heredoc_expansion(t_ast *node, char **content,
						t_shell_state *shell_state);
int					assign_heredoc_fd(char *content, t_redir_ctx *ctx);
int					handle_heredoc(t_ast *node, t_redir_ctx *ctx,
						t_shell_state *shell_state);
#endif
