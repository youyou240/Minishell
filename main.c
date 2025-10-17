/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:24:33 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:24:33 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_signals(int sig)
{
	if (sig == SIGINT)
	{
		printf("\n");
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
		return ;
	}
	else if (sig == SIGQUIT)
	{
		return ;
	}
	else if (sig == SIGPIPE)
	{
		perror("Broken pipe\n");
		return ;
	}
}

static int	init_shell(t_shell_state *shell_state, char **envp)
{
	char	*shlvl;
	char	*shlvl_value;

	shell_state->last_exit_status = 0;
	shell_state->env = copy_env(envp);
	if (!shell_state->env)
	{
		printf("minishell: failed to initialize environment\n");
		return (1);
	}
	shlvl = ft_strdup("SHLVL");
	shlvl_value = get_env_value(shlvl, shell_state->env);
	shlvl_value = ft_itoa(ft_atoi(shlvl_value, 1) + 1);
	env_set_var(shell_state->env, shlvl, shlvl_value);
	if (shlvl_value)
		free(shlvl_value);
	signal(SIGINT, handle_signals);
	signal(SIGQUIT, SIG_IGN);
	signal(SIGPIPE, handle_signals);
	return (0);
}

static void	process_line(char *line, t_shell_state *shell_state)
{
	char	**tokens;
	t_token	*token_list;
	t_ast	*ast;
	char	*processed_line;
	int		exit_code;

	processed_line = ft_quotes(line);
	if (!processed_line)
		return ;
	tokens = ms_split(processed_line, 0);
	if (processed_line != line)
		free(processed_line);
	token_list = ft_tokenize(tokens);
	free_argv(tokens);
	ast = tokens_to_ast(token_list, shell_state);
	if (ast)
	{
		exit_code = execute_ast(ast, shell_state);
		shell_state->last_exit_status = exit_code;
		free_ast(ast);
	}
	else
		shell_state->last_exit_status = 2;
	free_token_list(token_list);
}

void	start_shell(t_shell_state *shell_state)
{
	char	*line;

	while (1)
	{
		line = readline("minishell> ");
		if (line == NULL)
		{
			printf("exit\n");
			break ;
		}
		if (*line)
		{
			add_history(line);
			process_line(line, shell_state);
		}
		if (line)
			free(line);
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_shell_state	shell_state;

	(void)argc;
	(void)argv;
	if (init_shell(&shell_state, envp) != 0)
		return (1);
	start_shell(&shell_state);
	rl_clear_history();
	free_env(shell_state.env);
	return (shell_state.last_exit_status);
}
