#include <iostream>
#include <string>
using namespace std;
string s;
int p;
int v[3];
int expr();
int term();
int factor(){
 if(s[p]=='!'){p++;return !factor();}
 if(s[p]=='('){p++;int x=expr();p++;return x;}
 char c=s[p++];
 if(c>='A'&&c<='C')return v[c-'A'];
 return c-'0';
}
int term(){
 int x=factor();
 while(p<(int)s.size()&&s[p]=='&'){p++;x=x&factor();}
 return x;
}
int expr(){
 int x=term();
 while(p<(int)s.size()&&s[p]=='|'){p++;x=x|term();}
 return x;
}
int eval(string e,int a,int b,int c){
 s=e;p=0;v[0]=a;v[1]=b;v[2]=c;
 return expr();
}
int main(){
 string a,b;
 int again=1;
 while(again){
 again=0;
 cout<<"Original expression: ";
 cin>>a;
 cout<<"Simplified expression: ";
 cin>>b;
 cout<<"A B C Original Simplified\n";
 int same=1;
 int sat1=0;
 int sat2=0;
 int all1=1;
 int all2=1;
 for(int i=0;i<8;i++){
  int x=(i>>2)&1;
  int y=(i>>1)&1;
  int z=i&1;
  int r1=eval(a,x,y,z);
  int r2=eval(b,x,y,z);
  cout<<x<<" "<<y<<" "<<z<<" "<<r1<<" "<<r2<<"\n";
  if(r1!=r2)same=0;
  if(r1)sat1=1;
  if(r2)sat2=1;
  if(!r1)all1=0;
  if(!r2)all2=0;
 }
 if(same)cout<<"Equivalent\n";
 else cout<<"Not equivalent\n";
 cout<<"Original satisfiable inputs:\n";
 for(int i=0;i<8;i++){
  int x=(i>>2)&1;
  int y=(i>>1)&1;
  int z=i&1;
  if(eval(a,x,y,z))cout<<x<<" "<<y<<" "<<z<<"\n";
 }
 cout<<"Simplified satisfiable inputs:\n";
 for(int i=0;i<8;i++){
  int x=(i>>2)&1;
  int y=(i>>1)&1;
  int z=i&1;
  if(eval(b,x,y,z))cout<<x<<" "<<y<<" "<<z<<"\n";
 }
 if(!sat1)cout<<"Original is unsatisfiable\n";
 if(!sat2)cout<<"Simplified is unsatisfiable\n";
 if(all1)cout<<"Original is tautology\n";
 if(all2)cout<<"Simplified is tautology\n";
 if(!sat1||!sat2||all1||all2){
  cout<<"Change one gate to make it satisfiable, then enter the new expressions\n";
  again=1;
 }
 }
 return 0;
}
