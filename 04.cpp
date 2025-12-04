#include <iostream>
#include <cmath>
#include <iomanip>
#include <string>
#include <regex>
#include <stdlib.h>
#include<fstream>
using namespace std;

int main()
{

    cout << "Enter the equation in the form T(n) = aT(n/b) + f(n): ";
    string str;
    getline(cin, str);
    //ifstream filename("a.txt");
    int a, b;
    string f;
    int p;
    double k;

    // string line;
    // if(filename.is_open()){
    //     getline(filename,line);
    //     filename.close();
    // }

   
    regex re("T\\(n\\)=(\\d+)T\\(n/(\\d+)\\)\\+(n\\^\\d+).");
    smatch match;
    if (regex_search(str, match, re))
    {
        a = stoi(match[1]);
        b = stoi(match[2]);
        f = match[3];
    }
    else
    {
        cout << "failed to match";
        exit(1);
    }

    cout<<a<<" "<<b<<" "<<f<<endl;

    regex fn("n\\^(\\d+)");
    smatch s;
    if (regex_match(f, s, fn))
    {
        p = stoi(s[1]);
    }

    else
    {
        cout << "this can't be calculated.";
        exit(1);
    }

    try
    {
        if (b == 0 || b==1)
        {
            throw runtime_error("zero division error");
        }
        k = log(a) / log(b);
        cout << fixed << setprecision(3);
    }
    catch (const runtime_error &e)
    {
        cout << "runtime error: "<<e.what() << endl;
        exit(1);
    }

    if (k > p)
    {
        cout << "O(n^" << k << ")\n";
    }

    else if (k < p)
    {
        cout << "O(n^" << p << ")\n";
    }

    else if (k == p)
    {
        cout << "O(n^" << p << "logn)\n";
    }
}