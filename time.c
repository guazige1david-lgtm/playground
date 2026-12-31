#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

// A CLI tool that mimics 'time' on Linux.

#define ROUND 32

int main(int argc, char ** argv)
{
    // Safety measure when no args.
    if(argc <= 1) 
    {
        fprintf(stderr, "Too few argument!\n");
        exit(1);
    }
    if(!system(NULL)) 
    {
        fprintf(stderr, "Command processor not found!\n");
        return 1;
    }
    //Guard that stops other systems using the program and leads to error.
#ifndef __linux__
    fprintf(stderr, "This program only runs on linux.\n");
    exit(1);
#endif

    // ignore program arg.
    argc--;
    argv++; 

    // construct the command.
    char * cmd = (char*) malloc(sizeof(char) * 512);
    for(int argid = 0; argid < argc; argid++)
        strcat(cmd, argv[argid]); 
    strcat(cmd, " > /dev/null 2>&1"); // only work on Linux.
    

    clock_t start_t = clock();
    if(start_t == (clock_t)-1)
    {
        fprintf(stderr, "Time processor not available.\n");
        exit(1);
    }
    int i = ROUND;
    while(i--) // do a command multiple times for better accurracy.
        system(cmd);
    clock_t end_t = clock();
    if(end_t == (clock_t)-1)
    {
        fprintf(stderr, "Time processor not available.\n");
        exit(1);
    }
    free(cmd); // malloc(cmd)

    double t_used = (end_t - start_t) * 1000.0 / CLOCKS_PER_SEC / ROUND;

    printf("%.2f ms used\n", t_used);

    return 0;
}