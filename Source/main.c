#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"
#include "parser.h"

#define VERSION_RELEASE "Version 0.2, released 29 September, 2025"

lexer* lxr;

int main(int argc, char* argv[]) {
    int fail = 1;
    if (argc > 1 && argv[1][0] == '-') {
	    int mode = atoi(argv[1] + 1);
        if (mode > 0 && mode < 4) fail = 0;
        if (mode == 1) {
            printf("My own C compiler for COMS4400, Fall\nWritten by Andrew Drost (anddrost@iastate.edu)\n%s\n", VERSION_RELEASE);
        } else if (mode == 2) {
            if (argc < 3) {
                fprintf(stderr, "An input file must be provided\n");
                return 1;
            }
            initBitsets();
            lxr = createLexer(argv[2], 0);
            nextToken(lxr);
            while (!lxr->finished) {
                writeToken(lxr);
                nextToken(lxr);
            }
            destroyLexer(lxr);
            destroyBitsets();
        } else if (mode == 3) {
            if (argc < 3) {
                fprintf(stderr, "An input file must be provided\n");
                return 1;
            }
            initBitsets();
            lxr = createLexer(argv[2], 1);
            parse(lxr);
            destroyLexer(lxr);
            destroyBitsets();
        }
    }
    if (fail) {
        fprintf(stderr, "Invlaid command\nUsage: mycc -mode infile\nValid modes:\n    -1: compiler information\n    -2: lexer\n    -3: parser");
        return 1;
    }
    return 0;
}
