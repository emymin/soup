#ifndef BFF_H
#define BFF_H

#define TAPE_SIZE 20000

struct bff_state {
    unsigned int in_ptr;
    unsigned int head0;
    unsigned int head1;
};

struct bff_tape{
    char tape[TAPE_SIZE];
    unsigned int length;
};

void bff_initialize(struct bff_state* state);
void tape_initialize(struct bff_tape* tape);

int bff_update(struct bff_tape* tape, struct bff_state* state);

#endif