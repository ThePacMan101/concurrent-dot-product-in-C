#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include "vec.h"

static float random_number(){
    return ((float)rand()/RAND_MAX);
}

float* random_vec(int length){
    srand((unsigned)time(NULL));
    float *vec = (float*)malloc(sizeof(float)*length);
    for(int i = 0 ; i < length ; ++i){
        float x = random_number();
        vec[i] = x;
    }
    return vec;
}

void print_vec(float *x, int length){
    printf("+-------------------------------+\n");
    for(int i = 0 ; i < length ; ++i)
        printf("| %8d:\t%f\t|\n",i,x[i]);
    printf("+-------------------------------+\n");
}

float dot(float* x,float *y,int length){
    float sum = 0;
    for(int i = 0 ; i < length ; ++i){
        sum += x[i]*y[i];
    }
    return sum;
}

typedef struct{
    float **x,**y;
    int length,nthreads;
    short int id;
} __thread_args_t;
void* __thread_dot_concurrent(void* void_args){
    // inicializa as variaveis necessarias
    __thread_args_t *args = (__thread_args_t*) void_args;
    int slice_size = args->length/args->nthreads;
    int start = args->id*slice_size;
    int end = start+slice_size;
    if(end>args->length) end = args->length;
    float *x = *(args->x);
    float *y = *(args->y);

    
    // computa essa parcela do produto interno
    float *sum = calloc(sizeof(float),1);
    for(int i = start ; i < end ; ++i){
        *sum += x[i]*y[i];
    }

    // retorna essa parcela do produto interno e desaloca 
    // memoria do argumento

    free(args);

    pthread_exit((void*)sum);
}

float dot_concurrent(float* x,float *y,int length,int nthreads){
    // inicializa as threads
    pthread_t *tid = (pthread_t*) calloc(sizeof(pthread_t),nthreads); 
    if(!tid){
        fprintf(stderr,"ERRO: Nao pude inicializar as threads!");
        exit(13);
    }
    // cria as threads
    for(int i = 0 ; i < nthreads ; ++i){
        __thread_args_t *args;
        args = (__thread_args_t*) malloc(sizeof(__thread_args_t));
        args->id = i;
        args->length=length;
        args->nthreads=nthreads;
        args->x=&x;
        args->y=&y;
        pthread_create(&tid[i],NULL,__thread_dot_concurrent,(void*)args);
    }

    // junta as threads
    float dot_product = 0.0;
    for(int i = 0 ; i < nthreads ; ++i){
        float *result;
        pthread_join(tid[i],(void**)&result);
        dot_product += *result;
        free(result);
    }

    return dot_product;
}