/*
 * Replace the following string of 0s with your student number
 * 240406334
 */
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>
#include "joblog.h"

/* 
 * DO NOT EDIT the new_log_name function. It is a private helper 
 * function provided for you to create a log name from a process 
 * descriptor for use when reading, writing and deleting a log file.
 * 
 * You must work out what the function does in order to use it properly
 * and to clean up after use.
 */
static char* new_log_name(proc_t* proc) {
    static char* joblog_name_fmt = "%s/%.31s%07d.txt";
                                // string format for the name of a log file
                                // declared static to have only one instance

    if (!proc)
        return NULL;

    char* log_name;
            
    asprintf(&log_name, joblog_name_fmt, JOBLOG_PATH, proc->type_label,
        proc->id);

    return log_name;
}

/* 
 * DO NOT EDIT the joblog_init function that sets up the log directory 
 * if it does not already exist.
 */
int joblog_init(proc_t* proc) {
    if (!proc) {
        errno = EINVAL;
        return -1;
    }
        
    int r = 0;
    if (proc->is_init) {
        struct stat sb;
    
        if (stat(JOBLOG_PATH, &sb) != 0) {
            errno = 0;
            r = mkdir(JOBLOG_PATH, 0777);
        }  else if (!S_ISDIR(sb.st_mode)) {
            unlink(JOBLOG_PATH);
            errno = 0;
            r = mkdir(JOBLOG_PATH, 0777);
        }
    }

    joblog_delete(proc);    // in case log exists for proc
    
    return r;
}

/* 
 * TODO: you must implement this function.
 * Hints:
 * - you have to go to the beginning of the line represented
 *      by entry_num to read the required entry
 * - see job.h for a function to create a job from its string representation
 */
job_t* joblog_read(proc_t* proc, int entry_num, job_t* job) {
    int saved_error = errno;
    char *log_name;
    char line[JOB_STR_SIZE +3];
    FILE *file_pointer;
    int counter =0;
    int i=0;


    if (proc == NULL || entry_num <0){
        errno = saved_error;
        return NULL;
    }

    log_name = new_log_name(proc);
    if (log_name == NULL){
        errno= saved_error;
        return NULL;
    }
    

    file_pointer = fopen(log_name, "r");
    if (file_pointer == NULL){
        free(log_name);
        errno =saved_error;
        return NULL;
    }

    while(counter <=entry_num){
        if (fgets(line, sizeof(line), file_pointer)== NULL){
            free(log_name);
            fclose(file_pointer);
            errno = saved_error;
            return NULL;

        }
        counter=counter +1;
    }

    i=0;
    while (line[i] != '\0'){
        if (line[i] =='\n'){
            line[i] = '\0';
            break;
        }
        i=i+1;
    }

    if (job == NULL){
        job = (job_t*) malloc(sizeof(job_t));
        if (job== NULL) {
            fclose(file_pointer);
            free(log_name);
            errno = saved_error;
            return NULL;
        }
    }

    if (str_to_job(line,job)== NULL){
        fclose(file_pointer);
        free(log_name);
        errno = saved_error;
        return NULL;
    }

    fclose(file_pointer);
    free(log_name);
    errno= saved_error;
    return job;
    
}

/* 
 * TODO: you must implement this function.
 * Hints:
 * - remember new entries are appended to a log file
 * - see the hint for joblog_read
 */
void joblog_write(proc_t* proc, job_t* job) {
    int saved_error = errno;
    FILE *log_file_pointer;
    char *job_text_string;
    char *log_name;

    if (proc == NULL || job == NULL){

        errno= saved_error;
        return;

    }

    log_name = new_log_name(proc);

    if (log_name == NULL){
        errno = saved_error;
        return;
    }

    log_file_pointer = fopen(log_name, "a");

    if (log_file_pointer == NULL){
        free(log_name);
        errno = saved_error;
        return;
    }

    job_text_string = job_to_str(job,NULL);
    if (job_text_string != NULL){
        fprintf(log_file_pointer,"%s\n", job_text_string);
        free(job_text_string);
    }

    fclose(log_file_pointer);
    free(log_name);
    errno= saved_error;

    return;
}

/* 
 * TODO: you must implement this function.
 */
void joblog_delete(proc_t* proc) {
    int saved_error = errno;
    char *log_name;

    if (proc==NULL){
        errno = saved_error;
        return;
    }

    log_name = new_log_name(proc);

    if (log_name != NULL){
        unlink(log_name);
        free(log_name);
    }

    errno = saved_error;
    return;
}