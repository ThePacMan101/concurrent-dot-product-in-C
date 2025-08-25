#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "vec.h"
// #define INIT_FILES

#define abs(x) (x>0)?x:-x

void init_files(const int N);
void read_files(const int N, float**x,float**y);

int main(int argc, char ** argv){
    const int max = 50000000; // 50_000_000
    float *x,*y;
#ifdef INIT_FILES
    init_files(max);
#endif
    // verifica se a entrada foi correta
    if(argc != 3){
        fprintf(stderr,"ERRO: entrada incorreta.\n\tEsperava %s <dimvec> <nthreads>\n",argv[0]);
        exit(12);
    }
    // pega os argumentos da entrada    
    int N = atoi(argv[1]);
    int nthreads = atoi(argv[2]);
    
    // verifica se o tamanho do vetor eh valido
    if(N>max){
        fprintf(stderr,"ERRO: Vetor grande demais\n");
        exit(11);
    }

    // le os vetores do arquivo
    read_files(N,&x,&y);

    
    // calcula o produto interno (anotando o tempo que levou)

    float dot_product,dot_product_seq,time,time_seq;
    clock_t start,end;
    
    start = clock();
    dot_product_seq = dot(x,y,N);
    end = clock();

    time_seq = (end-start)*1000/(CLOCKS_PER_SEC);


    // executa 10 vezes para saber o tempo medio
    time = 0;
    for(int i = 0 ; i < 5 ; ++i){
        start = clock();    
        dot_product += dot_concurrent(x,y,N,nthreads);
        end = clock();
        time += (end-start)*1000/(CLOCKS_PER_SEC);
    }
    time/=5;
    dot_product/=5;
    
    double erro = (dot_product_seq-dot_product)/dot_product_seq;
    erro = abs(erro);
    
    // mostra o produto interno e o tempo que levou para calcular

    printf("Usando %d thread(s) e um vetor de tamanho %d:\n",nthreads,N);
    printf("\n");
    printf("produto interno (sequencial) = %f\ntempo (sequencial): %.2f ms\n",dot_product_seq,time_seq);
    printf("\n");
    printf("produto interno (concorrente) = %f\ntempo (concorrente): %.2f ms\n",dot_product,time);
    printf("erro = %10.10lf\n",erro);
    printf("------------------------------------------------\n");
    exit(0);
}

void read_files(const int N,float** x,float** y){
    FILE *fp = NULL;
    
    // aloca x e y
    *x = (float*) calloc(N,sizeof(float));
    if(!*x){
        fprintf(stderr,"ERRO: Nao pude alocar espaco para x\n");
        exit(9);
    }
    *y = (float*) calloc(N,sizeof(float));
    if(!*y){
        fprintf(stderr,"ERRO: Nao pude alocar espaco para y\n");
        exit(10);
    }

    // le x
    fp = fopen("vecs/x.bin","rb");
    if(!fp){
        fprintf(stderr,"ERRO: Nao pude abrir o arquivo x.bin");
        exit(5);
    } 
    fread(*x,sizeof(float),N,fp);
    if(!*x){
        fprintf(stderr,"ERRO: Nao pude ler x do arquivo x.bin\n");
        exit(6);
    }
    fclose(fp);

    // le y
    fp = fopen("vecs/y.bin","rb");
    if(!fp){
        fprintf(stderr,"ERRO: Nao pude abrir o arquivo y.bin");
        exit(7);
    }
    fread(*y,sizeof(float),N,fp);
    if(!*y){
        fprintf(stderr,"ERRO: Nao pude ler y do arquivo y.bin\n");
        exit(8);
    }
    fclose(fp);
}
void init_files(const int N){
    
    float * x = random_vec(N);
    float * y = random_vec(N);

    FILE * fp = NULL;

    fp = fopen("vecs/x.bin","wb");
    if(!fp){
        fprintf(stderr,"ERRO: Nao pude abrir o arquivo x.bin\n");
        exit(1);
    }else{
        if(!fwrite(x,sizeof(float),N,fp)){
            fprintf(stderr,"ERRO: Nao pude escrever x no arquivo\n");
            exit(2);
        }
        fclose(fp);
    }

    fp = fopen("vecs/y.bin","wb");
    if(!fp){
        fprintf(stderr,"ERRO: Nao pude abrir o arquivo y.bin\n");
        exit(3);
    }else{
        if(!fwrite(y,sizeof(float),N,fp)){
            fprintf(stderr,"ERRO: Nao pude escrever y no arquivo\n");
            exit(4);
        }
        fclose(fp);
    }
}