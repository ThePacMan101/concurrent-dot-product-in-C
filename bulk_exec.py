from os import system
from itertools import product
import re


if __name__== "__main__":
    # numero de threads diferentes que vao ser utilizadas
    nthreads = [1,4,8,10,20,100] 

    # numero de dimensoes diferentes do vetor que vao ser utilizadas
    dims = [100, 200_000, 1_000_000, 50_000_000]

    system("build")
    system("echo Respostas: > answer.txt")
    for nthread,dim in product(nthreads,dims):
        system(f"run {dim} {nthread} >> answer.txt")
        