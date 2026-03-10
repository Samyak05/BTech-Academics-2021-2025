#include <iostream>
#include <vector>
#include <string>
#include <math.h>
using namespace std;
#define ll long long int
ll power(ll a, ll b, ll P){
    if (b == 1)
        return a;
    else
        return (((ll)pow(a, b)) % P);
}
int main()
{
    cout << "Implementation of Diffie-Hellman Algorithm" << endl;   
    cout << "Samyak Gedam - 21141251" << endl;
    ll P, G, x, a, y, b, ka, kb;
    cout << "Enter value of P\n";
    cin >> P;
    cout << "The value of P : " << P << endl;
    cout << "Enter value of G\n";
    cin >> G;
    cout << "The value of G : " << G << endl;
    cout << "Enter private key for A\n";
    cin >> a;
    cout << "The private key a for A : " << a << endl;
    x = power(G, a, P);
    cout << "Enter private key for b\n";
    cin >> b;
    cout << "The private key b for B : " << b << endl;
    y = power(G, b, P);
    ka = power(y, a, P);
    kb = power(x, b, P);
    cout << "Secret key for the A is : " << ka << endl;
    cout << "Secret key for the B is : " << kb << endl;
    return 0;
}
