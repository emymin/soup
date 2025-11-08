#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <emscripten/emscripten.h>
#include "bff.h"

#ifndef __EMSCRIPTEN__

#define ANSI_COLOR_GREEN "\x1b[32m"
#define ANSI_COLOR_RED "\x1b[31m"
#define ANSI_COLOR_RESET "\x1b[0m"

#else

#define ANSI_COLOR_GREEN ""
#define ANSI_COLOR_RED ""
#define ANSI_COLOR_RESET ""

#endif


void print_tape(char arr[], int length) {
    system("clear");
    for (int i = 0; i < length; i++) {
        char c = arr[i];
        int iscode = (c=='<' || c=='>' || c=='{' || c=='}' || c=='-' || c=='+' || c=='.' || c==',' || c=='[' || c==']' || c=='0');
        if(iscode) printf(ANSI_COLOR_GREEN);
       	printf("%c", c);
        if(iscode) printf(ANSI_COLOR_RESET);
    }
    printf("\n");
}


unsigned int iter = 0;
struct bff_tape tape;
struct bff_state state;

void mainloop(){
    for(int i=0;i<=750;i++){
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
    }
    
    //sleep(0.00001);
    print_tape(tape.tape,tape.length);
}

int main(){
	srand ( time(NULL) );
    tape_initialize(&tape);
    printf("Initialized tape\n");
    bff_initialize(&state);

	emscripten_set_main_loop(mainloop, 0, 1);
	
    return 0;
}
