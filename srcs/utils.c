/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgueon <jgueon@student.hive.fi>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 22:45:36 by jgueon            #+#    #+#             */
/*   Updated: 2025/08/10 22:01:17 by jgueon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

/**
 * @brief Returns the absolute path of a command if accessible.
 *
 * @param cmd The command string.
 * @return Duplicated string or NULL.
 */
static char	*absolute_path(char *cmd)
{
	if (access(cmd, F_OK) == 0)
		return (ft_strdup(cmd));
	return (NULL);
}

/**
 * @brief Prints a generic error message and exits the program.
 */
void	error(void)
{
	perror("Error");
	exit(EXIT_FAILURE);
}

/**
 * @brief Searches for the command in each path provided.
 *
 * @param cmd Command to search for.
 * @param paths Array of paths from environment.
 * @return Full path if found, NULL otherwise.
 */
static char	*search_in_path(char *cmd, char **paths)
{
	char	*part;
	char	*full;
	int		i;

	i = 0;
	while (paths[i])
	{
		part = ft_strjoin(paths[i], "/");
		full = ft_strjoin(part, cmd);
		free(part);
		if (access(full, F_OK | X_OK) == 0)
			return (full);
		free(full);
		i++;
	}
	return (NULL);
}

/**
 * @brief Extracts and splits the PATH variable from the environment.
 *
 * @param envp Array of environment variables.
 * @return Array of split paths or NULL.
 */
static char	**get_paths(char **envp)
{
	int	i;

	i = 0;
	while (envp[i] && ft_strnstr(envp[i], "PATH=", 5) == 0)
		i++;
	if (!envp[i])
		return (NULL);
	return (ft_split(envp[i] + 5, ':'));
}

/**
 * @brief Finds the executable path for a command. Searches PATH if needed.
 *
 * @param cmd Command to search for.
 * @param envp Array of environment variables.
 * @return Path to executable or NULL.
 */
char	*find_path(char *cmd, char **envp)
{
	char	**paths;
	char	*res;

	if (!cmd || !*cmd)
		return (NULL);
	if (ft_strchr(cmd, '/'))
		return (absolute_path(cmd));
	paths = get_paths(envp);
	if (!paths)
		return (NULL);
	res = search_in_path(cmd, paths);
	ft_free_split(paths);
	return (res);
}
