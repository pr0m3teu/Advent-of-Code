#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#define ROT_SIZE 10

int main(int argc, char** argv)
{
    if (argc < 2) 
    {
        fprintf(stderr, "You need to provide the dial file!\n");
        exit(1);
    }
    const char *file_name = argv[1];

    FILE *fptr = NULL;
    fptr = fopen(file_name, "rb");

    if (fptr == NULL)
    {
        perror("ERROR: Could not open file because of: %s");
        exit(1);
    }
   
    char rotation[ROT_SIZE] = {0};
    long start_pos = 50;
    long counter = 0;

    while(fgets((char*)&rotation, ROT_SIZE, fptr))
    {
        rotation[strlen(rotation) - 1] = '\0';
        char dir = rotation[0];
        
        long rot_number = strtol((char*)(&rotation)+1, NULL, 10);
        printf("%c", dir);
        printf("%ld\n", rot_number);
        if (dir == 'R') {
            for (int i = 1; i <= rot_number; ++i)
            {
                start_pos++;
                start_pos = start_pos % 100;
                if (start_pos == 0) counter++;
            }
        }
        else {
            for (int i = 1; i <= rot_number; ++i)
            {
                start_pos--;
                start_pos = start_pos % 100;
                if (start_pos == 0) counter++;
            }
        }
    }
    printf("Password: %ld\n", counter);

    fclose(fptr);
    fptr = NULL;
    return 0;
}
