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
    if(cmd == NULL) perror("malloc() failed");
    for(int argid = 0; argid < argc; argid++)
        strcat(cmd, argv[argid]); 
    strcat(cmd, " > /dev/null 2>&1"); // only work on Linux.
    

    struct timespec t1;
    clock_gettime(CLOCK_MONOTONIC,&t1);
    // if(start_t == (clock_t)-1)
    // {
    //     fprintf(stderr, "Time processor not available.\n");
    //     exit(1);
    // }
    int i = ROUND;
    while(i--) // do a command multiple times for better accurracy.
        system(cmd);
    struct timespec t2;
    clock_gettime(CLOCK_MONOTONIC,&t2);
    // if(end_t == (clock_t)-1)
    // {
    //     fprintf(stderr, "Time processor not available.\n");
    //     exit(1);
    // }
    free(cmd); // malloc(cmd)

    double t_used = ( (t2.tv_sec - t1.tv_sec) * 1000.0 + (t2.tv_nsec - t1.tv_nsec) * 1.0 / 1e6 ) / ROUND;

    printf("%.2f ms used\n", t_used);

    return 0;
}
