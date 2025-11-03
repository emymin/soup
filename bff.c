#include "bff.h"
#include <stdlib.h>
#include <stdio.h>


void bff_initialize(struct bff_state* state){
    state->in_ptr=0;
    state->head0=0;
    state->head1=0;
}

void tape_initialize(struct bff_tape* tape){
    tape->length = TAPE_SIZE;
    for(int i=0;i<tape->length;i++){
        tape->tape[i] = 32+rand()%95;
    }
}

int bff_update(struct bff_tape* tape, struct bff_state* state){
    char in = tape->tape[state->in_ptr];
    unsigned int length = tape->length;
    switch(in){
        case '<':
            if(state->head0==0) break;
            state->head0--;
            break;
        case '>':
            if(state->head0==length-1) break;
            state->head0++;
            break;
        case '{':
            if(state->head1==0) break;
            state->head1--;
            break;
        case '}':
            if(state->head1==length-1) break;
            state->head1++;
            break;
        case '-':
            if(tape->tape[state->head0]==32) break; //ensure we don't go under SPACE
            tape->tape[state->head0]--;
            break;
        case '+':
            if(tape->tape[state->head0]==126) break; //ensure we don't go over TILDE
            tape->tape[state->head0]++;
            break;
        case '.':
            tape->tape[state->head1]=tape->tape[state->head0];
            break;
        case ',':
            tape->tape[state->head0]=tape->tape[state->head1];
            break;
        case '[':
            if(tape->tape[state->head0]=='0'){
                int depth = 1;
                while(depth>0){
                    state->in_ptr++;
                    if(state->in_ptr>=length){
                        return 0;
                    }
                    char _in = tape->tape[state->in_ptr];
                    if(_in=='['){
                        depth++;
                    }else if(_in==']'){
                        depth--;
                    }
                }
            }
            break;
        case ']':
            if(tape->tape[state->head0!='0']){
                int depth = 1;
                while(depth>0){
                    state->in_ptr--;
                    if(state->in_ptr>=length){
                        return 0;
                    }
                    char _in = tape->tape[state->in_ptr];
                    if(_in=='['){
                        depth--;
                    }else if(_in==']'){
                        depth++;
                    }
                }
            }
            break;
        default:
            break;
    }

    state->in_ptr++;
    if(state->in_ptr>=length){
        return 0;
    }else{
        return 1;
    }
}
