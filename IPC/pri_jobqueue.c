/*
 * Replace the following string of 0s with your student number
 * 240406334
 */
#include <stdlib.h>
#include <stdbool.h>
#include "pri_jobqueue.h"

/* 
 * TODO: you must implement this function that allocates a job queue and 
 * initialise it.
 * Hint:
 * - see job_new in job.c
 */
pri_jobqueue_t* pri_jobqueue_new() {
    pri_jobqueue_t *new_queue;
    new_queue = malloc(sizeof(pri_jobqueue_t));

    if (new_queue==NULL){
        return NULL;
    }
    pri_jobqueue_init(new_queue);
    return new_queue;
}

/* 
 * TODO: you must implement this function.
 */
void pri_jobqueue_init(pri_jobqueue_t* pjq) {
    int i=0;

    if (pjq==NULL){
        return;
    }

    pjq->buf_size= JOB_BUFFER_SIZE;
    pjq->size=0;

    while (i < JOB_BUFFER_SIZE){
        job_init(&pjq->jobs[i]);
        i=i+1;
    }
}

/* 
 * TODO: you must implement this function.
 * Hint:
 *      - if a queue is not empty, and the highest priority job is not in the 
 *      last used slot on the queue, dequeueing a job will result in the 
 *      jobs on the queue having to be re-arranged
 *      - remember that the job returned by this function is a copy of the job
 *      that was on the queue
 */
job_t* pri_jobqueue_dequeue(pri_jobqueue_t* pjq, job_t* dst) {
    int i=0;
    int min_pri=0;
    int min_pos=-1;
    int this_pri;


    if (pjq==NULL){
        return NULL;
    }
    if (pri_jobqueue_is_empty(pjq)){
        return NULL;
    }

    while (i < pjq->size) {
        this_pri = pjq->jobs[i].priority;

        if (this_pri >= 1) {
            if (min_pos == -1 || this_pri < min_pri) {
                min_pri = this_pri;
                min_pos = i;
            }
        }

        i = i + 1;
    }



    if (min_pos<0){
        return NULL;
    }
    
    if (dst==NULL){
        dst=malloc(sizeof(job_t));
        if (dst==NULL){
            return NULL;
        }
    }
    *dst = pjq->jobs[min_pos];
    pjq->size = pjq->size -1;
    i =min_pos;
    while (i< pjq->size){
        pjq->jobs[i] = pjq->jobs[i+1];
        i=i+1;
    }
    job_init(&pjq->jobs[pjq->size]);
    return dst;
}

/* 
 * TODO: you must implement this function.
 * Hints:
 * - if a queue is not full, and if you decide to store the jobs in 
 *      priority order on the queue, enqueuing a job will result in the jobs 
 *      on the queue having to be re-arranged. However, it is not essential to
 *      store jobs in priority order (it simplifies implementation of dequeue
 *      at the expense of extra work in enqueue). It is your choice how 
 *      you implement dequeue (and enqueue) to ensure that jobs are dequeued
 *      by highest priority job first (see pri_jobqueue.h)
 * - remember that the job passed to this function is copied to the 
 *      queue
 */
void pri_jobqueue_enqueue(pri_jobqueue_t* pjq, job_t* job) {
    job_t*slot;

    if (pjq==NULL){
        return;
    }
    if (job==NULL){
        return;
    }

    if (pri_jobqueue_is_full(pjq)){
        return;
    }

    if (job->priority<1){
        return;
    }

    slot = &pjq->jobs[pjq->size];
    *slot = *job;
    pjq->size = pjq->size+1;

}   
   
/* 
 * TODO: you must implement this function.
 */
bool pri_jobqueue_is_empty(pri_jobqueue_t* pjq) {
    if (pjq==NULL){
        return true;
    }
    if (pjq->size==0){
        return true;
    }
    return false;

}

/* 
 * TODO: you must implement this function.
 */
bool pri_jobqueue_is_full(pri_jobqueue_t* pjq) {
    if (pjq==NULL){
        return true;
    }
    if (pjq->size == pjq->buf_size){
        return true;

    }
    return false;
}

/* 
 * TODO: you must implement this function.
 * Hints:
 *      - remember that the job returned by this function is a copy of the 
 *      highest priority job on the queue.
 *      - both pri_jobqueue_peek and pri_jobqueue_dequeue require copying of 
 *      the highest priority job on the queue
 */
job_t* pri_jobqueue_peek(pri_jobqueue_t* pjq, job_t* dst) {
    int i=0;
    int min_pos=-1;
    int min_pri=0;
    job_t*result;


    if (pjq==NULL){
        return NULL;
    }
    if (pri_jobqueue_is_empty(pjq)){
        return NULL;
    }

    while (i < pjq->size){
        int this_pri=pjq->jobs[i].priority;

        if (this_pri >=1){
            if (min_pos ==-1 || this_pri < min_pri){
                min_pos=i;
                min_pri=this_pri;
            }
        }
        i=i+1;
    }
    if (min_pos<0){
        return NULL;
    }

    if (dst!=NULL){
        *dst = pjq->jobs[min_pos];
        result=dst;
    }
    else{
        result = (job_t*)malloc(sizeof(job_t));
        if (result==NULL){
            return NULL;
        }
        *result = pjq->jobs[min_pos];
    }
    return result;
}

/* 
 * TODO: you must implement this function.
 */
int pri_jobqueue_size(pri_jobqueue_t* pjq) {
    if (pjq!=NULL){
        return pjq->size;
    }
    return 0;
}

/* 
 * TODO: you must implement this function.
 */
int pri_jobqueue_space(pri_jobqueue_t* pjq) {
    if(pjq!=NULL){
        return (pjq->buf_size-pjq->size);
    }
    return 0;
}

/* 
 * TODO: you must implement this function.
 *  Hint:
 *      - see pri_jobqeue_new
 */
void pri_jobqueue_delete(pri_jobqueue_t* pjq) {
    if (pjq!=NULL){
        free(pjq);
    }
}
