#include <bits/stdc++.h>
using namespace std;

int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}


long long modExpo(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) 
            result = (result * base) % mod;
        exp = exp >> 1; 
        base = (base * base) % mod; 
    }
    return result;
}


long long modInverse(long long e, long long phi) {
    long long t = 0, new_t = 1;
    long long r = phi, new_r = e;
    while (new_r != 0) {
        long long quotient = r / new_r;
        t = t - quotient * new_t;
        swap(t, new_t);
        r = r - quotient * new_r;
        swap(r, new_r);
    }
    if (r > 1) return -1; 
    if (t < 0) t = t + phi;
    return t;
}

int main() {
    cout << "21141251 Samyak Gedam \n";
    cout << "Implementation of RSA Algorithm \n";
    
 
    long long num1, num2;
    cout << "Enter two prime numbers:\n";
    cin >> num1 >> num2;

   
    long long n = num1 * num2;

   
    long long phi = (num1 - 1) * (num2 - 1);

    
    long long e = 7;
    while (e < phi) {
        if (gcd(e, phi) == 1)
            break;
        else
            e++;
    }

    
    long long d = modInverse(e, phi);
    if (d == -1) {
        cout << "Modular inverse doesn't exist for e. Choose different primes.\n";
        return 0;
    }

   
    long long message;
    cout << "Enter message (numeric value):\n";
    cin >> message;

   
    long long encryptedMessage = modExpo(message, e, n);

    
    long long decryptedMessage = modExpo(encryptedMessage, d, n);

   
    cout << "Original Message = " << message << '\n';
    cout << "p = " << num1 << '\n';
    cout << "q = " << num2 << '\n';
    cout << "n = p * q = " << n << '\n';
    cout << "phi(n) = " << phi << '\n';
    cout << "Public Key (e) = " << e << '\n';
    cout << "Private Key (d) = " << d << '\n';
    cout << "Encrypted message = " << encryptedMessage << '\n';
    cout << "Decrypted message = " << decryptedMessage << '\n';

    return 0;
}
