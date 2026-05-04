#include<iostream>
#include<math.h>
using namespace std;
bool f(int n)//n>=2
{
    int i;
    for(i=2;i<=sqrt(n);i++)
    {
        if(n%i==0)return 0;
    }
    return 1;
}
int main()
{
    int n,i,a;
    cin>>n;
    for(i=6;i<=n;i+=2)
    {
        for(a=2;!(f(a)&&f(i-a));a++){}

        cout<<i<<"="<<a<<"+"<<i-a<<endl;
    }
}