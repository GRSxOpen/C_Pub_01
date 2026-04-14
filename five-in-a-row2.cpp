#include<iostream>
#define N 100
using namespace std;
int main ()
{
    int a1[]={1,1,1,0},
    a2[]={1,0,-1,-1};
    char c[N][N];
    int n,i,j;
    cin>>n;
    for(i=0;i<n;i++)
    for(j=0;j<n;j++)
    {
        cin>>c[i][j];
    }
    int I,win=0;
    for(i=0;i<n&&!win;i++)
    for(j=0;j<n&&!win;j++)
    {
        int x=i,y=j;
        if(c[x][y]=='.')continue;
        for(I=0;I<4&&!win;I++)
        {
            int flag=1;
            for(;;)
            {
                if(c[x][y]==c[x+a2[I]][y+a1[I]])
                {
                    flag++;
                    x+=a2[I];y+=a1[I];
                }
                else break;
                if(flag==5){win=1;cout<<c[i][j];break;}
            }
        }
    }
}