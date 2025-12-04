#include <iostream>
using namespace std;
int **create_metrix(int rows)
{
    int **arr = new int *[rows];
    for (int i = 0; i < rows; i++)
    {
        arr[i] = new int[rows];
    }
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < rows; j++)
        {
            arr[i][j] = 0;
        }
    }

    return arr;
}
void get_input(int **p, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cout << "Enter a[" << i << "][" << j << "] element: ";
            cin >> p[i][j];
        }
    }
}

void display(int **p, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cout << p[i][j] << " ";
        }
        cout << endl;
    }
}

void multiply(int **p1,int**p2, int n)
{
    int **a = create_metrix(n);

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            for (int k = 0; k < n; k++)
            {
                a[i][j] += p1[i][k] * p2[k][j];
            }
        }
    }
    display(a, n);
}
void smm(int**a,int**b,int n){
    
    int p1=(a[0][0]+a[1][1])*(b[0][0]+b[1][1]);
    int p2=(a[1][0]+a[1][1])*b[0][0];
    int p3=a[0][0]*(b[0][1]-b[1][1]);
    int p4=a[1][1]*(b[1][0]-b[0][0]);
    int p5=(a[0][0]+a[0][1])*b[1][1];
    int p6=(a[1][0]-a[0][0])*(b[0][0]+b[0][1]);
    int p7=(a[0][1]-a[1][1])*(b[1][0]+b[1][1]);

    int c11=p1+p4-p5+p7;
    int c12=p3+p5;
    int c21=p2+p4;
    int c22=p1+p3-p2+p6;
    
    int **c=create_metrix(2);
    c[0][0]=c11; c[0][1]=c12; c[1][0]=c21;
    c[1][1]=c22;
    display(c,2);
    
    
    
}
int main()
{
    int n;
    cout << "Enter number of rows in metrix: ";
    cin >> n;
    int**arr1=create_metrix(n);

    get_input(arr1, n);
    display(arr1, n);

    int**arr2=create_metrix(n);
    get_input(arr2,n);
    display(arr2,n);

    multiply(arr1,arr2,n);

    smm(arr1,arr2,n);


}