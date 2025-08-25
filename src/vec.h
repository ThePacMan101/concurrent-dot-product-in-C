#ifndef VEC_H 
#define VEC_H

float* random_vec(int length);
/* retorna um vetor aleatorio de float entre 0 e 1 de tamanho length*/

float dot(float* x,float *y,int length);
/* retorna o produto interno de dois vetores de float de tamanho length*/

void print_vec(float *x, int length);
/* mostra os elementos no vetor */

float dot_concurrent(float* x,float *y,int length,int nthreads);
/* retorna o produto interno de dois vetores de float de tamanho length 
   de forma concorrente, usando nthreads número de threads */
#endif