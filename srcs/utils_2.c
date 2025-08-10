/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgueon <jgueon@student.hive.fi>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 10:52:49 by jgueon            #+#    #+#             */
/*   Updated: 2025/08/10 22:03:18 by jgueon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

/**
 * @brief Exits if the command argument is empty.
 *
 * @param argv The command string.
 */
void	check_empty_command(char *argv)
{
	if (!argv || !*argv)
		exit(0);
}

/**
 * @brief Checks if the split command is invalid; prints error and exits
 * with 127.
 *
 * @param cmd The split command array.
 */
void	check_split_command(char **cmd)
{
	if (!cmd || !cmd[0] || !*cmd[0])
	{
		ft_putstr_fd("command not found\n", 2);
		ft_free_split(cmd);
		exit(127);
	}
}

/**
 * @brief Prints 'command not found' for a missing command and exits with 127.
 *
 * @param cmd The command string.
 * @param cmd_split The split command array.
 */
void	handle_command_not_found(char *cmd, char **cmd_split)
{
	ft_putstr_fd(cmd, 2);
	ft_putstr_fd(": command not found\n", 2);
	ft_free_split(cmd_split);
	exit(127);
}

/**
 * @brief Handles execve() failure, printing permission error or perror output.
 *
 * @param path Path to executable.
 * @param cmd Command split array.
 */
void	handle_execve_failure(char *path, char **cmd)
{
	if (errno == EACCES)
	{
		ft_putstr_fd("Permission denied\n", 2);
		free(path);
		ft_free_split(cmd);
		exit(126);
	}
	perror(path);
	free(path);
	ft_free_split(cmd);
	exit(EXIT_FAILURE);
}

/**
 * @brief Splits argv into command and executes it using execve().
 *
 * @param argv Command line argument string.
 * @param envp Environment variables.
 */
void	execute(char *argv, char **envp)
{
	char	**cmd;
	char	*path;

	check_empty_command(argv);
	cmd = ft_split(argv, ' ');
	check_split_command(cmd);
	path = find_path(cmd[0], envp);
	if (!path)
		handle_command_not_found(cmd[0], cmd);
	if (execve(path, cmd, envp) == -1)
		handle_execve_failure(path, cmd);
}
