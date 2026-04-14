#include<iostream>
#include<iomanip>
using namespace std;
#define N 4
#define MAX 1000000
#define L 8
int main ()
{
	int i,j,S;
	double s[N][N];
	for(i=0;i<N;i++)
		for(j=0;j<N;j++)s[i][j]=MAX;
	for(i=0;i<N;i++)s[i][i]=0;
	int I,J,d;
	for(i=0;i<L;i++)
	{cin>>I>>J>>d;s[I][J]=d;}
	for(S=0;S<N;S++)
		for(i=0;i<N;i++)
			for(j=0;j<N;j++)
				if(s[i][j]>(s[i][S]+s[S][j]))s[i][j]=s[i][S]+s[S][j];
	for(i=0;i<N;i++)
	{
		for(j=0;j<N;j++)cout<<char('A'+i)<<"=>"<<char('A'+j)<<": "<<left<<setw(4)<<s[i][j];
		cout<<endl;
	}
	return 0;
	

}