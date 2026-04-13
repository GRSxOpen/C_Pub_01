#include <iostream>
using namespace std;
#define Max 1000
int main ()
{
	int t,n,i,j,k,s1=0,s2=0,J,K;
	int mode,T;
	char a[Max][Max];
	char b[3][12]={"Not so fast","White","Black"};
	int c[Max];
	cin>>t;
	for(i=0;i<t;i++)
	{
		s1=0;s2=0;
		c[i]=0;
		for(j=0;j<Max;j++)
			for(k=0;k<Max;k++)
				a[j][k]=0;
		cin>>n;
		for(j=1;j<=n;j++)
			for(k=1;k<=n;k++)
				cin>>a[j][k];//输入完成
		for(mode=0;mode<6;mode++){
		for(j=1;j<=n;j++)//扫描结构开始
		{
			for(k=1;(s1!=5)&&(s2!=5);k++)
			{
				switch(mode){
				case 0:J=j;K=k;break;
				case 1:J=k;K=j;break;
				case 2:J=j+k-1;K=k;break;
				case 3:J=k;K=j+k-1;break;
				case 4:J=j+1-k;K=k;break;
				case 5:J=n+1-k;K=j+k-1;
				}
				if (a[J][K]==0){s1=0;s2=0;break;}
				else if (a[J][K]=='B'){s1++;s2=0;}
				else if (a[J][K]=='W'){s2++;s1=0;}
				else s1=s2=0;
			}
			if (s1==5){c[i]=2;break;}
			else if (s2==5){c[i]=1;break;}
		}
		if(c[i]!=0)break;
		}	
	}//判断完毕
	for(i=0;i<t;i++)cout<<b[c[i]]<<endl;//输出完毕
	return 0;
}