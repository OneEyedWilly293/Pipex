/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgueon <jgueon@student.hive.fi>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 22:44:54 by jgueon            #+#    #+#             */
/*   Updated: 2025/08/08 14:24:56 by jgueon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <sys/wait.h>
# include <fcntl.h>
# include "../libft/libft.h"
# include <errno.h>

// try organize comments for reader to follow logic etc
// Function declarations from utils.c
char	*find_path(char *cmd, char **envp);
void	error(void);

// Function declarations from utils_2.c
void	check_empty_command(char *argv);
void	check_split_command(char **cmd);
void	handle_command_not_found(char *cmd, char **cmd_split);
void	handle_execve_failure(char *path, char **cmd);
void	execute(char *argv, char **envp);

#endif
