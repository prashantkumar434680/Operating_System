#include<stdio.h>
#include<signal.h>


void handle_error(int signo){
    printf("don't divide by Zero\n");
    exit(1);
}
int main(){
    int numerator;
    int denominator;
    signal(SIGFPE,handle_error);

    numerator = 5;
    denominator = 0;

    printf("%d\n",numerator/denominator);
    return 0;
}

