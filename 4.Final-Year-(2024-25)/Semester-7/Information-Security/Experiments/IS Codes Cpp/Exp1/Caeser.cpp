#include<bits/stdc++.h>
using namespace std; 
int main(){ 
    cout<<"Caesar Cipher program for encryption \n\n"; 
    cout<<"21141244 Sachit Bhor \n\n"; 
    string s,t; 
    int key; 
    cout<<"Enter the key\n"; 
    cin>>key; 
    cout<<"Enter the message\n"; 
    cin>>s; 
    for(int i=0;i<s.size();i++){ 
        t+=(s[i]-'A'+key)%26+'A'; 
    } 
    cout<<"\n\nEncrypted message is "<<t<<'\n'; 
    return 0; 
}