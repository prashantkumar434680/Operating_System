#include<stdio.h>
#include<stdlib.h>
#include<signal.h>

int main(){

    int pid ;
    printf("enter the pid of the process to interrupt:");
    scanf("%d",&pid);
    if(kill(pid,SIGINT) == -1)
    {
        perror("error sending signal");
        return 1;
    }

    printf("SIGINT is sent to process %d\n",pid);
    return 0;
}