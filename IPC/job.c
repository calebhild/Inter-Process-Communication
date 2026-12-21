/*
 * Replace the following string of 0s with your student number
 * 240406334
 */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "job.h"

/* 
 * DO NOT EDIT the job_new function.
 */
job_t* job_new(pid_t pid, unsigned int id, unsigned int priority, 
    const char* label) {
    return job_set((job_t*) malloc(sizeof(job_t)), pid, id, priority, label);
}

/* 
 * TODO: you must implement this function
 */
job_t* job_copy(job_t* src, job_t* dst) { 
    int i =0; 
    size_t label_length;

    if (src == NULL){
        return NULL;
    } 

    label_length = strnlen(src->label,MAX_NAME_SIZE);
    if (label_length !=MAX_NAME_SIZE -1){
        return NULL;
    }

    if (dst == NULL) {
        dst = (job_t*) malloc(sizeof(job_t));
        if (dst == NULL){
            return NULL;
        }
    }

    dst->pid =src->pid;
    dst->priority = src->priority;
    dst->id = src->id;

    for (i=0; i < MAX_NAME_SIZE; i=i+1){
        dst->label[i] = src->label[i];
    }
    return dst; 
}

/* 
 * TODO: you must implement this function
 */
void job_init(job_t* job) {
    int i=0;
    if (job==NULL){
        return;
    }
    
    job->pid = 0;
    job->priority =0;
    job->id= 0;
    
    while (i< MAX_NAME_SIZE -1){
        job->label[i] = '*';
        i=i+1;
    }
    job->label[MAX_NAME_SIZE -1] = '\0';
}

/* 
 * TODO: you must implement this function
 */
bool job_is_equal(job_t* j1, job_t* j2) {
    int i;

    if (j1 == NULL && j2 == NULL){
        return true;
    }
    if (j1 == NULL || j2 == NULL){
        return false;
    }

    if (j1->pid != j2->pid){
        return false;
    }
    if (j1->id  != j2->id){
        return false;
    }

    if (j1->priority != j2->priority){
        return false;
    }

    for (i = 0; i < MAX_NAME_SIZE; i=i+1){
        if (j1->label[i] !=j2->label[i]){
            return false;
        }
    }
    return true;
}

/*
 * TODO: you must implement this function.
 * Hint:
 * - read the information in job.h about padding and truncation of job
 *      labels
 */
job_t* job_set(job_t* job, pid_t pid, unsigned int id, unsigned int priority,
    const char* label) {

        int i = 0;
        if (job ==NULL){
            return NULL;
        }
        job->id= id;
        job->pid =pid;
        job->priority = priority;

        if (label ==NULL){
            label="";
        }

        while (i< MAX_NAME_SIZE -1 && label[i] != '\0'){
            job->label[i] = label[i];
            i=i+1;
        }

        while (i < MAX_NAME_SIZE -1){
            job->label[i] = '*';
            i=i+1;
        }
        job->label[MAX_NAME_SIZE - 1] ='\0';

        return job;
}

/*
 * TODO: you must implement this function.
 * Hint:
 * - see malloc and calloc system library functions for dynamic allocation, 
 *      and the documentation in job.h for when to do dynamic allocation
 */
char* job_to_str(job_t* job, char* str) {
    char *out_str;
    int num_characters;
    int label_length;

    if (job==NULL){
        return NULL;  
    }

    label_length = strlen(job->label);
    if (label_length != MAX_NAME_SIZE - 1){
        return NULL;
    }

    if (str!= NULL){
        out_str = str;

    }
    else{
        out_str = (char*) malloc(JOB_STR_SIZE);
        if (out_str == NULL){
            return NULL;
        }
    }
    num_characters = snprintf(out_str,JOB_STR_SIZE, JOB_STR_FMT,job->pid, job->id, job->priority, job->label);

    if (num_characters < 0 || num_characters >= JOB_STR_SIZE){
        if (str==NULL){
            free(out_str);
        }
        return NULL;
    }
    return out_str;

}
/*
 * TODO: you must implement this function.
 * Hint:
 * - see the hint for job_to_str
 */
job_t* str_to_job(char* str, job_t* job) {
    pid_t pid;
    unsigned id;
    unsigned priortiy;
    char label_buf[MAX_NAME_SIZE];
    int num_read;
    job_t*new_job;

    if (str==NULL){
        return NULL;
    }

    if (strlen(str)!= JOB_STR_SIZE-1){
        return NULL;
    }


    if (job==NULL){
        new_job =(job_t*) malloc(sizeof(job_t));
        if (new_job==NULL){
            return NULL;
        }
    }
    else{
        new_job = job;
    }

    num_read = sscanf(str, JOB_STR_FMT, &pid, &id, &priortiy, label_buf);
    if (num_read !=4){
        return NULL;
    }

    

    if (job_set(new_job,pid, id,priortiy,label_buf) == NULL) {
    if (job == NULL) {
        free(new_job);
    }
    return NULL;
}

return new_job;


}


/* 
 * TODO: you must implement this function
 * Hint:
 * - look at the allocation of a job in job_new
 */
void job_delete(job_t* job) {
    if (job != NULL){
        free(job);
    }
    return;
}