// Caesar Cipher Decryption 
#include<bits/stdc++.h> 
using namespace std; 
int main(){ 
    cout<<"Caesar Cipher program for decryption \n\n"; 
    string s,t; 
    int key; 
    cout<<"Enter the key\n"; 
    cin>>key; 
    cout<<"Enter the message to decrypt\n"; 
    cin>>s; 
    for(int i=0;i<s.size();i++){ 
        t+=(s[i]-'A'-key+26)%26+'A'; 
    } 
    cout<<"\n\nDecrypted message is "<<t<<'\n'; 
    return 0; 
} 