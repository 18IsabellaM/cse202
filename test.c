#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <wait.h>
#define N 4
void unix_error(char *msg){
  fprintf(stderr, "%s: %s\n", msg, strerror(errno));
  exit(0);
}
pid_t Fork(){
  pid_t pid;
  if((pid=fork()) < 0){
   unix_error("fork error:");
  }
  return pid;
}

int main(){
   pid_t pids[N]; // this intializes an array of process id’s of size N = 4
   int* ptr;
   int child_status, value;
    for(int i=0; i<N; i++){ // this for loop, loops through the array 
        if((pids[i] = Fork()) == 0){ //Per loop iteration its calls fork and sets the return value to the i position in the array

            if(i%2 == 0){ // we check to see if we are in an even iteration 
                ptr = ptr + (1L<<47);
                *ptr = 10;
            }
            else{ // if we are not we set the ptr to the address of value
                ptr = &value;
                *ptr = 0; // and set the value of ptr to 0
            }
            exit(0);
        }
    }
   for(int i=0; i<N; i++){ // if we are in the parent process we 
     pid_t wpid = wait(&child_status); //
     if(WIFEXITED(child_status)){
      printf("Child %d terminated normally with exit status = %d\n ", 
                                    wpid, WEXITSTATUS(child_status));
     } 
     else if(WIFSIGNALED(child_status)){
         printf("Child %d terminated by signal %d\n ", 
                        wpid, WTERMSIG(child_status));
     }
   }
   exit(0);
}