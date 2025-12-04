#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
int main() {
    // Write C code here
    //printf("Try programiz.pro");
   pid_t p1,p2,p3;
   p1=fork();
   p2=fork();
   p3=fork();
   if((p1!=0 && p2!=0 && p3!=0) || (p1==0 && p2==0 && p3==0))
   {
       fork();
   }
   printf("hello\n");
    return 0;
}


// #include <stdio.h>
// #include <sys/types.h>
// #include <unistd.h>

// int main() {
//     pid_t p1,p2,p3;

//     p1=fork(); // First fork
//     p2=fork(); // Second fork
//     p3=fork(); // Third fork
    
//     // if (p1!=0 && p2!=0)

//     printf("hello from process %d\n", getpid());
//     return 0;
// }