#include <iostream>
#include <list>
#include <functional>
#include <stdlib.h>
#include <cstring>
#include <pthread.h>
#include <ctime>
#include <cmath>

typedef struct thread_details{
  clock_t start;
  clock_t end;
  int low;
  int high;
  std::function<void(int)> func;
}thread_details;

typedef struct doub_thread_details{
  clock_t start;
  clock_t end;
  int low1;
  int high1;
  int low2;
  int high2;
  std::function<void(int,int)>func;
}doub_thread_details;

void* exec_singlefor(void* thread_det){
  thread_details* details=(thread_details*)thread_det;
  int low=details->low;
  int high=details->high;
  std::function<void(int)> lambda_inst=details->func;

  for(int i=low;i<high;i++){
    lambda_inst(i);
  }
  return (void*)details;

}

void* exec_doubfor(void* thread_det){
  //starting the measurement 
  clock_t start=clock();

  doub_thread_details* recastptr=(doub_thread_details*)thread_det;
  recastptr->start=start;
  std::function<void(int,int)> lambda=recastptr->func;
  int low1=recastptr->low1;
  int high1=recastptr->high1;
  int low2=recastptr->low2;
  int high2=recastptr->high2;

  for(int i=low1;i<high1;i++){
    for(int j=low2;j<high2;j++){
      lambda(j,i);
    }
  }
  //ending the measurement
  recastptr->end=clock();
  return thread_det;
}


thread_details* newthdet(int low,int high,std::function<void(int)>lambda){

  thread_details* threadblk=(thread_details*)malloc(sizeof(thread_details));
  threadblk->low=low;
  threadblk->high=high;
  threadblk->func=lambda;

  return threadblk;
}

doub_thread_details* newdthedet(int low1,int high1,int low2,int high2,std::function<void(int,int)>lambda){

  doub_thread_details* blk=(doub_thread_details*)malloc(sizeof(doub_thread_details));
  blk->high1=high1;
  blk->high2=high2;
  blk->low1=low1;
  blk->low2=low2;
  blk->start=blk->end=0;
  blk->func=lambda;
  return blk;

}

void parallel_for(int low,int high,std::function<void(int)>&&lambda,int numthreads){

  //error checks
  if(high<low){
    printf("Error occurred: the lowerbound cannot be greater than the upperbound. Kindly enter again\n");
    _Exit(1);
  }

  if(numthreads<=0){
    printf("Error occurred: The number of threads should be atleast one\n");
    _Exit(1);
  }

  if(lambda==NULL){
    printf("Error occurred: Invalid lambda function passed\n");
    _Exit(1);
  }
  //execution

  pthread_t* tids=(pthread_t*)malloc(numthreads*sizeof(pthread_t));
  thread_details** arrayofdets=(thread_details**)malloc(sizeof(thread_details*)*numthreads);
  int counter=0;
  int chunksize=ceil((high-low)/numthreads);
  int lastindex=high;

  for(int i=0;i<high;i+=chunksize){
    int low=i;
    int highi=low+chunksize;
    if(highi>lastindex){
      highi=lastindex;    
    }
    //create the struct instance
    thread_details* object=newthdet(low,highi,lambda); //idk
    pthread_create(&tids[counter],NULL,exec_singlefor,(void*)object);
    object->start=clock();
    arrayofdets[counter]=object;
    counter++;
  }

  for(int j=0;j<numthreads;j++){
    pthread_join(tids[j],NULL);
    arrayofdets[j]->end=clock();
  }

  for(int k=0;k<numthreads;k++){
    printf("Execution time of  single for loop thread %d : %f seconds\n",k+1,(double)(arrayofdets[k]->end-arrayofdets[k]->start)/CLOCKS_PER_SEC);
    free(arrayofdets[k]);
  }
  free(arrayofdets);
  free(tids);



}

void parallel_for(int low1,int high1,int low2,int high2,std::function<void(int,int)>&&lambda,int numthreads){

  if(high1<low1||high2<low2){
    printf("Error occurred: the lowerbound cannot be greater than the upperbound. Kindly enter again\n");
    _Exit(1);
  }

  if(numthreads<=0){
    printf("Error occurred: The number of threads should be atleast one\n");
    _Exit(1);
  }

  if(lambda==NULL){
    printf("Error occurred: Invalid lambda function passed\n");
    _Exit(1);
  }
  
  pthread_t*tids=(pthread_t*)malloc(sizeof(pthread_t)*numthreads);
  doub_thread_details** arrayofdets=(doub_thread_details**)malloc(sizeof(doub_thread_details*)*numthreads);

  int counter=0;

  int rowchunksize=ceil((high1-low1)/numthreads);
  int colchunksize=rowchunksize;   //assuming that only valid and multipliable arrays are being passed
  
  int rlastind=high1;
  int clastind=high2;

  // int colsize=high2-low2;
  // int coliter=low2; //iterator for the columns

  for(int i=low1;i<high1;i+=rowchunksize){


    int clowbound=i;
    int chighbound=((i+rowchunksize)>rlastind)?high1:i+rowchunksize;

    int rlowbound=clowbound;
    int rhighbound=chighbound;

    doub_thread_details* tblk=newdthedet(clowbound,chighbound,low2,high2,lambda);
    //create the thread
    pthread_create(&tids[counter],NULL,exec_doubfor,(void*)tblk);
    tblk->start=clock();
    arrayofdets[counter]=tblk;

    //and do it here
    // coliter=coliter+colchunksize;
    counter++;
  }
  
  for(int j=0;j<numthreads;j++){
    pthread_join(tids[j],NULL);
    arrayofdets[j]->end=clock();
  }

  for(int k=0;k<numthreads;k++){
    printf("Execution time of  double for loop thread %d : %f seconds\n",k+1,(double)(arrayofdets[k]->end-arrayofdets[k]->start)/CLOCKS_PER_SEC);
    free(arrayofdets[k]);
  }
  free(arrayofdets);
  free(tids);

}




