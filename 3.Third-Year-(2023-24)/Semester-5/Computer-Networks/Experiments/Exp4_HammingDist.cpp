#include <iostream>
#include <string>
using namespace std;

int hammingDistance(const string &str1, const string &str2)
{
    if (str1.length() != str2.length())
    {
        cerr << "Error: Strings must be of equal length." << endl;
        return -1;
    }

    int distance = 0;
    for (size_t i = 0; i < str1.length(); ++i)
    {
        if (str1[i] != str2[i])
        {
            distance++;
        }
    }
    return distance;
}

int main()
{
    string inputs[4];
    for (int i = 0; i < 4; ++i)
    {
        cout << "Enter string " << i + 1 << ": ";
        cin >> inputs[i];
    }

    int minDistance = -1;

    for (int i = 0; i < 4; ++i)
    {
        for (int j = i + 1; j < 4; ++j)
        {
            int distance = hammingDistance(inputs[i], inputs[j]);
            cout << "Hamming distance between string " << i + 1 << " and string " << j + 1 << ": " << distance << endl;

            if (minDistance == -1 || distance < minDistance)
            {
                minDistance = distance;
            }
        }
    }

    if (minDistance >= 0)
    {
        cout << "Minimum Hamming distance: " << minDistance << endl;
    }

    return 0;
}
