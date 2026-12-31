#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

void usage()
{
    printf("\
        gecho is a program that only outputs the input.\n\
        It has several modes:\n\
        -v    output line by line\n\
        -h    show this message\n");
    exit(0);
}

int main(int argc, char ** argv)
{
    if(argc == 0)
    {
        fprintf(stderr, "Error:  no argument, WTF.\n");
        return 1;
    }
    argc --;
    argv ++;
    if(argc == 0)
        usage();
    
    char v_mode = 0; // act as bool
    if(argv[0][0] == '-')
    {
        if(argv[0][1] == 'v')
        {
            v_mode = 1;
            argc--;
            argv++;
        }
        else if(argv[0][1] == 'h')
            usage();
    }
    
    for(int i = 0; i < argc; ++i)
    {
        if(v_mode == 1)
            printf("argv[%d]:  %s\n", i, argv[i]);
        else
        {
            if(i == argc - 1) printf("%s\n", argv[i]);
            else printf("%s ", argv[i]);    
        }
    }
    return 0;
}
