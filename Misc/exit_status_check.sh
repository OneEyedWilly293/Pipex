#!/bin/bash

#check if <some_command> worked/failed
if [ $? -eq 0 ]; then
  echo "It worked!"
else
  echo "There was an error."
fi


<<comments
ls
echo $?
 	Output: 0 (if ls ran successfully)

ls non_existent_file
echo $?
	Output: 2 (since ls returns 2 for “no such file or directory”)
comments
