# Description
Hi guys!! Welcome to my shell. This shell is implemented using C. It facilitates all the commands supported by the original shell of linux and additionally deals with warp, peek, seek, proclore, pastevents, pastevents execute and pastevents purge. 
All functions have been separated into separate files containing individual function codes.
Libraries and function prototypes have been included in header files.
All errors are colour coded to yellow.

## Commands Implemented
- warp
   - Same functionality as cd
- peek
   - Same functionality as ls
- pastevents
   - Same functionality as history
   - Contains the pastevents_purge, pastevents and pastevents_execute functions.
- proclore
   - Prints info related to a process :
      - pid
      - Process Status (R/R+/S/S+/Z)
      - Process group
      - Virtual Memory
      - Executable path of process
- seek
- activites
   - Same as jobs
- ping
   - Implementation of ping command
   - Also contains functions for handling ctrl+C, ctrl+Z, and ctrl+D.
- fgbg
   - Implementation of fg and bg commands
- iman
   - Similar to man command
- neonate
   - Implementation of neonate command

## Assumptions
Below listed are few assumptions I have made while creating the shell which might be useful for you to know:
1. The shell has a capacity to run a maximum of 20 background processes at a time.
2. Only when the terminal is exited using the 'exit' command is the pastevents written onto the file. Exiting using Ctrl+C might lead to loss of past commands.
3. A newline is printed after printing the contents of a file in case of seek -e.
4. It is recommended to write the command without any unnecessary spaces. However even if you do, the shell has the capacity to handle such cases.
5. Background process for user-defined commands are not handled in this shell.
6. Pastevents has been implements using an array and an external file. Every input from the user is added to the array with track of the index. When the terminal is exited using exit command all the contents of the array are written to the file(file has at max 15 commands). The next time we invoke the shell, these commands are copied back to the array from the file.
7. The message about termination of a background process appears only after user presses enter.
8. Some dummy files have been added to the repository for testing purposes. These can be ignored.

## Part B and C:

1. For pastevents, the commands are stored in a cyclic manner hence the sequence in which the pastevents are printed on the terminal is not the same as that stored in the array. For obtaining index in the array refer to history file or use 15-list index.
2. We are not required to handle multiple inputs and outputs.
   For example: Commands like- echo hi > a.txt > b.txt is considered invalid.
3. It is recommended to give a single space before and after redirection symbols and piping symbols. However the code will work without this also.
4. For activities if the process has current state as "T" that is stopped then the state is printed at Stopped. In all other cases it is printed as "Running" as these are the only two possible states as given in the specification.
5. When a foreground process is running, Ctrl+D will not have any effect. You can forcefully exit a foreground process only using Ctrl+C.
6. The signals will work only for shell commands since the user defined commands implemented by us run very fast to be interrupted.
7. For iman you must have libcurl installed.
8. I have assumed the page size to be maximum of 1000000. Also the structure of page is such that NAME comes first followed by SYNOPSIS and then DESCRIPTION. After DESCRIPTION, comes the AUTHOR section.
9. Content of man page does not have "No matches for".
10. If Ctrl+C is pressed when no foreground process is running, the prompt will not show but any command entered will give the correct output following which prompt will be displayed.
11. In general any command is first tokenised according to ';' and '&' and further executed as required.

## Instructions to run the shell

1. Git clone the following repository.
2. Run make on the terminal.
3. On successfull compilation, run ./a.out