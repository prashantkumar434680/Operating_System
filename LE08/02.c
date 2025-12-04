#include<stdio.h>
#include<signal.h>
#include<unistd.h>


int main(){
    printf("programm 1st is running in background PID: %d\n",getpid());

    for(;;)
    {
        pause();
    }
}