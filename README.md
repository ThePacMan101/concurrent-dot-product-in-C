This program was built as a college assignment where I learn how to use the pthread.h library in C.

to compile (on windows):
```
>> build
```
to run (on windows):
```
>> run <vecdim> <nthreads>
```
where \<vecdim\> is the number of dimensions of the vector (up to 50 mi), and \<nthreads\> is the number of threads you wish to use.
___
Due to github memory limitations the vectors used cannot be published.
To compute them (randomly) just uncomment the following line in src/main.c:
```C
// #define INIT_FILES
```
then compile and run once with any valid input after that, you **should** comment that line again before using bulk_exec.py so you don't recompute the vectors every time.
___
The program was built in a windows enviroment, and my CPU specs are as follows:
![CPU specs from CPU-Z](img/image.png){width=400}

To build the result sheet (outputs to answer.txt), use:
```
>> py bulk_exec.py
```
This program computes the answer for each combination the following inputs:
```python 
nthreads = [1,4,8,10,20,100] 
dims = [100, 200_000, 1_000_000, 50_000_000]
```
The time you see on the output for the concurrent versions is the mean of 5 executions (this part is in the C code, not in the python script).
___
The results, code comments and error messages are in pt-br, but the code itself is in english.