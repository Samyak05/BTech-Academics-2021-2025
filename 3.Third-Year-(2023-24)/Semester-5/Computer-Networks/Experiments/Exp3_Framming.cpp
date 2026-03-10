#include <iostream>
#include <sstream>
#include <string>
using namespace std;

// Character Count
string charCount(const string &data)
{
    int dataLength = data.length();
    stringstream ss;
    ss << dataLength;
    string frame = ss.str() + "|" + data;
    return frame;
}

// Byte Stuffing
string byteStuff(const string &data)
{
    string frame = "ESC" + data + "ESC";
    return frame;
}

// Bit Stuffing
string bitStuff(const string &data)
{
    string stuffedData = "";
    int consecutiveOnes = 0;

    for (int i = 0; i < data.length(); ++i)
    {
        char c = data[i];
        stuffedData += c;

        if (c == '1')
        {
            consecutiveOnes++;
            if (consecutiveOnes == 5)
            {
                stuffedData += '0';
                consecutiveOnes = 0;
            }
        }
        else
        {
            consecutiveOnes = 0;
        }
    }

    return stuffedData;
}

int main()
{
    string input;
    cout << "Enter data to frame: ";
    cin >> input;

    int choice;
    while (1)
    {
        cout << "\nChoose a framing method:" << endl;
        cout << "1. Character Count Framing" << endl;
        cout << "2. Byte Stuffing" << endl;
        cout << "3. Bit Stuffing" << endl;
        cout << "4. Exit" << endl;

        cin >> choice;

        string processedData;

        switch (choice)
        {
        case 1:
            processedData = charCount(input);
            break;
        case 2:
            processedData = byteStuff(input);
            break;
        case 3:
            processedData = bitStuff(input);
            break;
        case 4:
            exit(0);
            break;
        default:
            cout << "Invalid choice." << endl;
            return 1;
        }

        cout << "Processed data: " << processedData << endl;
    }
    return 0;
}
