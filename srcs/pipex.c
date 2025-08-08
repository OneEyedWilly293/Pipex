/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgueon <jgueon@student.hive.fi>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 22:45:33 by jgueon            #+#    #+#             */
/*   Updated: 2025/08/08 14:24:46 by jgueon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

static void	child_process(char **argv, char **envp, int *fd)
{
	int	filein;

	filein = open(argv[1], O_RDONLY);
	if (filein == -1)
	{
		perror(argv[1]);
		exit(EXIT_FAILURE);
	}
	dup2(filein, STDIN_FILENO);
	dup2(fd[1], STDOUT_FILENO);
	close(fd[0]);
	close(fd[1]);
	close(filein);
	execute(argv[2], envp);
}

static void	parent_process(char **argv, char **envp, int *fd)
{
	int	fileout;

	fileout = open(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0666);
	if (fileout == -1)
	{
		perror(argv[4]);
		exit(EXIT_FAILURE);
	}
	dup2(fd[0], STDIN_FILENO);
	dup2(fileout, STDOUT_FILENO);
	close(fd[0]);
	close(fd[1]);
	close(fileout);
	execute(argv[3], envp);
}

static void	create_pipes(pid_t *pid1, pid_t *pid2)
{
	*pid1 = fork();
	if (*pid1 == -1)
		error();
	if (*pid1 == 0)
		return ;
	*pid2 = fork();
	if (*pid2 == -1)
		error();
}

static void	close_and_wait(int *fd)
{
	int	status;
	int	exit_code;

	exit_code = 0;
	close(fd[0]);
	close(fd[1]);
	while (waitpid(-1, &status, 0) > 0)
	{
		if (WIFEXITED(status))
			exit_code = WEXITSTATUS(status);
	}
	exit(exit_code);
}

int	main(int argc, char **argv, char **envp)
{
	int		fd[2];
	pid_t	pid1;
	pid_t	pid2;

	if (argc != 5)
	{
		ft_putstr_fd("Error: Bad arguments\n", 2);
		ft_putstr_fd("Example: ./pipex <file1> <cmd1> <cmd2> <file2>\n", 2);
		exit(EXIT_FAILURE);
	}
	if (pipe(fd) == -1)
		error();
	create_pipes(&pid1, &pid2);
	if (pid1 == 0)
		child_process(argv, envp, fd);
	if (pid2 == 0)
		parent_process(argv, envp, fd);
	close_and_wait(fd);
}
