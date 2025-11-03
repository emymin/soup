#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include "bff.h"

#define ANSI_COLOR_GREEN "\x1b[32m"
#define ANSI_COLOR_RED "\x1b[31m"
#define ANSI_COLOR_RESET "\x1b[0m"

void print_tape(char arr[], int length) {
    system("clear");
    for (int i = 0; i < length; i++) {
        char c = arr[i];
        bool iscode = (c=='<' || c=='>' || c=='{' || c=='}' || c=='-' || c=='+' || c=='.' || c==',' || c=='[' || c==']' || c=='0');
        if(iscode) printf(ANSI_COLOR_GREEN);
       	printf("%c", c);
        if(iscode) printf(ANSI_COLOR_RESET);
    }
    printf("\n");
}

int main(){
	srand ( time(NULL) );
    struct bff_tape tape;
    tape_initialize(&tape);
    printf("Initialized tape\n");

    struct bff_state state;
    bff_initialize(&state);

    unsigned int iter = 0;
    while(1){
        iter++;

        state.in_ptr=rand()%tape.length;
        int h0 = state.in_ptr-rand()%16;
        state.head0 = h0 <= 0 ? 0 : h0;
        int h1 = state.in_ptr+rand()%16;
        state.head1 = h1 >= tape.length-1 ? tape.length-1 : h1;

        unsigned int i = 0;
        while(bff_update(&tape,&state)&&i<10000){
            if(rand()%1000000==0) { //random mutation
                tape.tape[state.in_ptr] = 32+rand()%95;
            }
            i++;
        }
        
        sleep(0.00001);
        if(iter%750==0){
            print_tape(tape.tape,tape.length);
        }
    }
    return 0;
}
