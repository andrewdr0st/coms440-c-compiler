#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"
#include "parser.h"
#include "codeGen.h"

#define VERSION_RELEASE "Version 0.5, released 17 December, 2025"

lexer* lxr;

int main(int argc, char* argv[]) {
    int fail = 1;
    if (argc > 1 && argv[1][0] == '-') {
	    int mode = atoi(argv[1] + 1);
        if (mode > 0 && mode < 7) fail = 0;
        if (mode > 1 && argc < 3) {
            fprintf(stderr, "An input file must be provided\n");
            return 1;
        }
        if (mode == 1) {
            printf("My own C compiler for COMS4400, Fall\nWritten by Andrew Drost (anddrost@iastate.edu)\n%s\n", VERSION_RELEASE);
        } else if (mode == 2) {
            initBitsets();
            lxr = createLexer(argv[2], 0);
            nextToken(lxr);
            while (!lxr->finished) {
                writeToken(lxr);
                nextToken(lxr);
            }
            destroyLexer(lxr);
            destroyBitsets();
        } else if (mode == 3 || mode == 4) {
            initBitsets();
            lxr = createLexer(argv[2], 1);
            parse(lxr);
            destroyLexer(lxr);
            destroyBitsets();
        } else if (mode == 5 || mode == 6) {
            initBitsets();
            lxr = createLexer(argv[2], 1);
            programInfo prog = parse(lxr);
            printf("parse complete\n");
            generateCode(prog, lxr->outfile, lxr->outfilename);
            destroyLexer(lxr);
            destroyBitsets();
        }
    }
    if (fail) {
        fprintf(stderr, "Invlaid command\nUsage: mycc -mode infile\nValid modes:\n    -1: compiler information\n    -2: lexer\n    -3: parser\n    -4: type checking");
        return 1;
    }
    return 0;
}
