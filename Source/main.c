#include <stdio.h>
#include <stdlib.h>

#define VERSION_RELEASE "Version 0.1, released 2 September, 2025"

int main(int argc, char* argv[]) {
    int fail = 1;
    if (argc > 1 && argv[1][0] == '-') {
	int mode = atoi(argv[1] + 1);
        if (mode == 1) {
            printf("My own C compiler for COMS4400, Fall\nWritten by Andrew Drost (anddrost@iastate.edu)\n%s\n", VERSION_RELEASE);
            fail = 0;
        }
    }
    if (fail) {
        fprintf(stderr, "Invlaid command\nUsage: mycc -mode infile\nValid modes:\n    -1: compiler information\n");
        return -1;
    }
    return 0;
}
