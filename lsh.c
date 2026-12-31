#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <bits/waitflags.h>
#include <sys/wait.h>
#include <string.h>
#include <unistd.h>

char *Read(void)
{
    int bufsize=1024; //Initial allocation of 1024 letters for line
    int posn=0;
    char *buffer=malloc(sizeof(char)*bufsize);
    if(buffer==NULL)
    {
        fprintf(stderr, "allocation error\n");
        exit(EXIT_FAILURE);
    }
    int c;
    while(1)
    {
        c=getchar(); //Read a character from stdin
        if(c==EOF || c=='\n')
        {
            buffer[posn]='\0';
            return buffer;
        }
        else
            buffer[posn]=c;
        posn++;
        
        if(posn>=bufsize) //Reallocation of memory for line if it exceeds initial allocation
        {
            bufsize+=1024;
            buffer=realloc(buffer, bufsize);
            if(buffer==NULL)
            {
                fprintf(stderr, "allocation error\n");
                exit(EXIT_FAILURE);
            }
        }
    } //Could have used getline but this teaches more about memalloc in C
}

#define TOKEN_DELIM " "
char **split(char *line) //parsing line to get arguments using delimiter whitespace
{
    int bufsize=64;
    int posn=0;
    char **tokens=malloc(bufsize*sizeof(char *));
    if(tokens==NULL)
    {
        fprintf(stderr, "allocation error\n");
        exit(EXIT_FAILURE);
    }
    char *token;
    token=strtok(line, TOKEN_DELIM); //make tokens from strings and puts them in an array of tokens ready to execute
    while(token != NULL)
    {
        tokens[posn]=token;
        posn++;

        if(posn>=bufsize)
        {
            bufsize+=64;
            tokens=realloc(tokens, bufsize*sizeof(char *));
            if(tokens==NULL)
            {
                fprintf(stderr, "allocation error\n");
                exit(EXIT_FAILURE);
            }
        }
        token=strtok(NULL, TOKEN_DELIM); //Starts from the character after the null strtok itself put in the string
    }
    tokens[posn]=NULL; //ends the array of pointers with a NULL
    return tokens;
}

int launch(char **args)
{
    pid_t pid, wpid;
    int i; //sees if child process exited normally or was killed
    pid=fork(); //makes child process
    if(pid==0) //child process does this
    {
        if(execvp(args[0], args)==-1) //runs command given by user, only name is given OS will find the path and run the command
            perror("lsh"); //if execvp returns anything there is an error, return lsh so user knows the shell failed
        exit(EXIT_FAILURE);
    }
    else if(pid<0)
    {
        perror("lsh"); //Fork error
    }
    else
    {
        do
        {
            wpid=waitpid(pid, &i, WUNTRACED); //waits for pid to either finish, crash or be stopped by WUNTRACED
        } while (!WIFEXITED(i) && !WIFSIGNALED(i)); //WIFEXITED - child exited normally, WIFSIGNALED - child was killed
    }
    return 1; //next input
}
char *builtin_str[] = {"cd", "help", "Exit"};

int cd(char **args)
{
    if(args[1]==NULL)
    {
        fprintf(stderr, "lsh: expected argument to \"cd\"\n");
    }
    else
    {
        if(chdir(args[1]) != 0) //changes directory only if second arg is given
            perror("lsh");
    }
    return 1;
}

int help(char **args)
{
    printf("Welcome to my shell.\nType programs and arguments and hit enter.\nThese are built in:\n");
    for(int i=0; i<3; i++)
    {
        printf("%s\n", builtin_str[i]);
    }
    return 1;
}

int Exit(char **args)
{
    return 0; //terminates the shell
}

int (*builtin_func[]) (char **) = {&cd, &help, &Exit};

int execute(char **args)
{
    if(args[0]==NULL)
        return 1; //empty command
    for(int i=0; i<3; i++)
    {
        if(strcmp(args[0], builtin_str[i])==0)
            return (*builtin_func[i])(args); //checks if command is a builtin and then executes it
    }
    return launch(args); //if its not a builtin launch a process
}
void loop(void)
{
    char *line;
    char **args;
    int i; //Indicates when to exit do-while loop
    do
    {
        printf("> ");
        line=Read();
        args=split(line);
        i=execute(args);
        free(line);
        free(args);
    } while (i);
    
}
int main(int argc, char **argv)
{   
    //Simple shell without config files
    loop();
    return EXIT_SUCCESS;
}