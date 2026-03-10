#include <iostream>
#include <string>
using namespace std;

string generateKey(string str, string key) {
    int x = str.size();
    for (int i = 0; key.size() < str.size(); i++) {
        key += key[i % key.size()];
    }
    return key;
}

string cipherText(string str, string key) {
    string cipher_text = "";
    for (int i = 0; i < str.size(); i++) {
        char x = (str[i] + key[i] - 2 * 'A') % 26 + 'A';
        cipher_text += x;
    }
    return cipher_text;
}

string originalText(string cipher, string key) {
    string original = "";
    for (int i = 0; i < cipher.size(); i++) {
        char x = (cipher[i] - key[i] + 26) % 26 + 'A';
        original += x;
    }
    return original;
}

int main() {
    string str, keyword;
    cout << "Enter the plain text: ";
    cin >> str;
    cout << "Enter the key: ";
    cin >> keyword;
    string key = generateKey(str, keyword);
    string cipher_text = cipherText(str, key);
    cout << "Cipher Text: " << cipher_text << endl;
    cout << "Original Text: " << originalText(cipher_text, key) << endl;
    return 0;
}
