# Multithreader

## Logic for  single loop parallel for

- For the single loop parallel_for(), the function first performs the necessary error checks to prevent any logical errors such as negative or zero threads, value of high being lesser than low and empty lambda function etc.
  
- After this, the thread id array is created for storage purposes. Further, the  chunk size of computation to be allocated to each thread is calculated by dividing the total number of elements by number of threads and rounding off(if needed) to the nearest greatest integer. After this, a for loop is run where the bounds(indexes) of the computation are stored in a struct which is then stored in an array. After the creation of the thread, the execution function begins wherein the thread runs a for loop on bounds allocated to it and for each of those indexes, the lambda function is called. Meanwhile, in the parent process, the parent process waits for the threads to terminate, records and stores the time in the array of threads.

- After the execution is finished, the array of threads is iterated over and the execution time of all the threads is printed.

## Logic for double loop parallel for

- For the double loop parallel_for(), the function first performs the necessary error checks to prevent any logical errors such as negative or zero threads, value of high being lesser than low and empty lambda function etc. 

- After this, the thread id array is created for storage purposes. Further, the chunk size of computation to be allocated to each thread is calculated by dividing the total number of elements by number of threads and rounding off(if needed) to the nearest greatest integer. After this, a for loop is run where the bounds(indexes) of the computation are stored in a struct which is then stored in an array. After the creation of the thread, the execution function begins wherein the thread runs a for loop on bounds allocated to it and for each of those indexes, the lambda function is called. Meanwhile, in the parent process, the parent process waits for the threads to terminate, records and stores the time in the array of threads.

- After the execution is finished, the array of threads is iterated over and the execution time of all the threads is printed.

