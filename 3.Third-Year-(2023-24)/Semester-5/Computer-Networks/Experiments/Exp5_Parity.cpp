#include <iostream>
#include <string>

using namespace std;

int main()
{
    string bitStream;
    cout << "Enter the bit stream (0s and 1s): ";
    cin >> bitStream;

    int onesCount = 0;
    for (char bit : bitStream)
    {
        if (bit == '1')
        {
            onesCount++;
        }
    }

    string parity;
    int P;
    if (onesCount % 2 == 0)
    {
        parity = "even";
        P=0;
    }
    else
    {
        parity = "odd";
        P=1;
    }

    cout << "Parity of the bit stream is " << parity << "." << endl;
    cout << "Therefore assigned parity, P = " << P << endl << endl;

    return 0;
}