/*******************************************************************************
 * Name        : utils.c
 * Author      : Justin Synnott
 * Pledge      : I pledge my honor that I have abided by the Stevens Honor System
 ******************************************************************************/
#include "utils.h"

int cmpr_int(void* int_a, void* int_b){
    if(*(int*)int_a > *(int*)int_b)
        return 1;
    else if(*(int*)int_a < *(int*)int_b)
        return -1;
    else return 0;
}

int cmpr_float(void* float_a, void* float_b){
    if(*(float*)float_a > *(float*)float_b)
        return 1;
    else if(*(float*)float_a < *(float*)float_b)
        return -1;
    else return 0;
}

void print_int(void* int_a){
    printf("%d%s", *(int*)int_a, " ");
}

void print_float(void* float_a){
    printf("%f%s", *(float*)float_a, " ");
}