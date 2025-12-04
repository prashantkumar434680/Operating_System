#include<iostream>
#include<cmath>
#include<string.h>
#include<regex>
using namespace std;
int main(){
    int a,b,p;
    // cout<<"Enter value of a, b and p: ";
    // cin>>a>>b>>p;

    cout<<"Enter equation in the form T(n)=aT(n/b)+f(n): ";
    string str;
    getline(cin,str);
    double k;

    regex rp("T\\(n\\)=(\\d+)T\\(n/(\\d+)\\)\\+n\\^(\\d+))");
    smatch var;
    
    
    try{
        if(b==0 || b==1){
            throw runtime_error("b can't be 0 or 1");
        }

        k=log(a)/log(b);
    }
    catch(const runtime_error&e){
        cout<<e.what()<<endl;
        return 0;
    }

    if(k>p){
        cout<<"O(n^"<<k<<")"<<endl;
    }
    else if(k==p){
        cout<<"O(n^"<<k<<"logn)"<<endl;
    }
    else{
        cout<<"O(n^"<<p<<")"<<endl;
    }   
}