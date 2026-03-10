#include <iostream>
#include <string>
#include <cstring>
#include <ctime>
#include <fstream>
#include <regex>
using namespace std;

long long int ITprn = 21141200, CIVILprn = 21111200, ENTCprn = 21151200, ELEprn = 21131200, MECHprn = 21121200;
int OBCfees = 44421, OPENfees = 85421, SCfees = 4571, TFWSfees = 70421;

inline void star()
{
    cout<<"\n-------------------------------------***-------------------------------------\n";
}

int eligiblefees(string str)
{
    if (str == "OPEN")
        return OPENfees;
    else if (str == "SC" or str == "ST")
        return SCfees;
    else if (str == "OBC" or str == "NT1" or str == "NT2" or str == "NT3" or str == "SBC" or str == "VJDT")
        return OBCfees;
    else
        return OPENfees;
}

long long int putprn(string branch)
{
    if (branch == "IT")
        return ++ITprn;
    else if (branch == "CIVIL")
        return ++CIVILprn;
    else if (branch == "ENTC")
        return ++ENTCprn;
    else if (branch == "ELECTRICAL")
        return ++ELEprn;
    else if (branch == "MECHANICAL")
        return ++MECHprn;
    else
        return 0;
}

bool validmail(char str[])
{
    int slength = strlen(str);
    char str2[] = "@gmail.com";
    for (int i = slength, j = strlen(str2); j > 0; j--, i--)
    {
        if (str[i] != str2[j])
            return false;
    }
    return true;
}

class Student
{
protected:
    int age, year;
    char name[30], email[40], phoneNo[10], street[20], city[20], state[20];
    char zipCode[6], caste[5], parentNo[10], dob[10], ctime[50], cdate[50];
    char branch[10];
    long long int prn;
    int total, fyfees, syfees, tyfees, btechfees, pendingfees;
    float fycgpa, sycgpa, tycgpa, btechcgpa;

public:
    void getData()
    {
        cout << "Enter Name                 : ";
        fflush(stdin);
        cin.getline(name, 30);

        cout << "Enter Branch               : ";
        cin >> branch;

    pt1:
        cout << "Enter Email                : ";
        cin >> email;
        if (!validmail(email))
        {
            cout << "Please enter valid email address!!!\n";
            goto pt1;
        }

    pt2:
        cout << "Enter student Phone No     : ";
        cin.ignore();
        cin >> phoneNo;
        if (strlen(phoneNo) != 10)
        {
            cout << "Enter valid mobile number!!!\n";
            goto pt2;
        }

    pt3:
        cout << "Enter Parent Phone No      : ";
        fflush(stdin);
        cin >> parentNo;
        if (strlen(parentNo) != 10)
        {
            cout << "Enter valid mobile number!!!\n";
            goto pt3;
        }

        cout << "State                      : ";
        fflush(stdin);
        cin.getline(state, 20);

        cout << "District                   : ";
        fflush(stdin);
        cin.getline(city, 20);

        cout << "Town                       : ";
        fflush(stdin);
        cin.getline(street, 20);

        cout << "Zip Code                   : ";
        cin >> zipCode;

        cout << "Date of Birth              : ";
        cin >> dob;

        cout << "Age                        : ";
        cin >> age;

        cout << "Caste                      : ";
        cin >> caste;

        strcpy(ctime, __TIME__);
        strcpy(cdate, __DATE__);
        year = 1;
    }

    void fy_getdata()
    {
        getData();
        prn = putprn(branch);
        fyfees = eligiblefees(caste);
    }

    void sy_getdata()
    {
        long long int x;
        step1:
        cout << "Enter the PRN number: ";
        cin >> x;
        if (isstudent(x))
        {
            update_cgpa(1, x);
            cout<<"Admission Confirmed!!!\n";
        }
        else
        {cout<<"Student Record Not Found.\n";
        goto step1;}
    }

    void ty_getdata()
    {
        long long int x;
        step2:
        cout << "Enter the PRN number: ";
        cin >> x;
        if (isstudent(x))
        {
            update_cgpa(2, x);
            cout<<"Admission Confirmed!!!\n";
        }
        else
        {cout<<"Student Record Not Found.\n";
        goto step2;}
    }

    void btech_getdata()
    {
        long long int x;
        step3:
        cout << "Enter the PRN number: ";
        cin >> x;
        if (isstudent(x))
        {
            update_cgpa(3, x);
            cout<<"Admission Confirmed!!!\n";
        }
        else
        {cout<<"Student Record Not Found.\n";
        goto step3;}
    }

    void display()
    {
        cin.ignore();
        cout << "Student Name             : " << name << endl;
        cout << "Branch                   : " << branch << endl;
        cout << "Email                    : " << email << endl;
        cout << "Student Phone No         : " << phoneNo << endl;
        cout << "Parent Phone No          : " << parentNo << endl;
        cout << "Address                  : " << state << ", " << city << ", " << street << ", " << zipCode << endl;
        cout << "Date of Birth            : " << dob << endl;
        cout << "Age                      : " << age << endl;
        cout << "Caste                    : " << caste << endl;
        cout << "PRN                      : " << prn << endl;
        cout << "Admission Date           : " << cdate << " " << ctime << endl;
        star();
    }

    void store_data()
    {
        ofstream obj;
        obj.open("StudentData.txt", ios::app);
        obj.write((char *)this, sizeof(*this));
        obj.close();
    }

    // if student is present in college or not
    bool isstudent(long long int no)
    {
        ifstream obj;
        obj.open("StudentData.txt", ios::in);
        obj.read((char *)this, sizeof(*this));
        bool flag = false;
        while (!obj.eof())
        {
            if (prn == no)
            {
                flag = true;
                return flag;
            }
            obj.read((char *)this, sizeof(*this));
        }
        return flag;
    }

    // to update the cgpa after each year
    void update_cgpa(int a, long long int b)
    {
        fstream obj;
        obj.open("StudentData.txt", ios::in | ios::out | ios::ate);
        obj.seekg(0);
        obj.read((char *)this, sizeof(*this));
        while (!obj.eof())
        {
            if (b == prn)
            {
                cout << "Enter your CGPA: ";
                switch (a)
                {
                case 1:
                    cin >> fycgpa;
                    syfees = eligiblefees(caste);
                    strcpy(ctime, __TIME__);
                    strcpy(cdate, __DATE__);
                    year = 2;
                    break;
                case 2:
                    cin >> sycgpa;
                    tyfees = eligiblefees(caste);
                    strcpy(ctime, __TIME__);
                    strcpy(cdate, __DATE__);
                    year = 3;
                    break;
                case 3:
                    cin >> tycgpa;
                    btechfees = eligiblefees(caste);
                    strcpy(ctime, __TIME__);
                    strcpy(cdate, __DATE__);
                    year = 4;
                    break;
                case 4:
                    cin >> btechcgpa;
                    break;
                default:
                    break;
                }
                int pos = obj.tellp();
                obj.seekp(pos - sizeof(*this));
                obj.write((char *)this, sizeof(*this));
            }
            obj.read((char *)this, sizeof(*this));
        }
        obj.close();
    }

    // for paying fees
    void pay_fees(long long int b)
    {
        int paid;
        fstream obj;
        bool flag = false;
        obj.open("StudentData.txt", ios::in | ios::out | ios::ate);
        obj.seekg(0);
        obj.read((char *)this, sizeof(*this));
        while (!obj.eof())
        {
            if (b == prn)
            {
                flag = true;
                switch (year)
                {
                case 1:
                    cout << "Total Payable Fees: " << fyfees << endl;
                pay1:
                    cout << "Enter the amount to pay: ";
                    cin >> paid;
                    if (paid <= fyfees and paid >= 0)
                    {
                        fyfees -= paid;
                        total = fyfees;
                        pendingfees = total;
                    }
                    else
                    {
                        cout << "Enter Valid Amount!!!\n";
                        goto pay1;
                    }
                    break;
                case 2:
                    total = syfees + pendingfees;
                    cout << "Total Payable Fees: " << total << endl;
                    cout << "Pending Fees: " << pendingfees << endl;
                    cout << "SY Fees: " << syfees << endl;
                    cout << "Enter the amount to pay: ";
                    cin >> paid;
                pay2:
                    if (paid <= total and paid >= 0)
                    {
                        if (paid > pendingfees)
                        {
                            syfees = syfees - (paid - pendingfees);
                            pendingfees = 0;
                        }
                        else
                            pendingfees -= paid;
                    }
                    else
                    {
                        cout << "Enter Valid Amount\n";
                        goto pay2;
                    }
                    cout << "Total Payable Fees: " << syfees + pendingfees << endl;
                    cout << "Pending Fees: " << pendingfees << endl;
                    cout << "SY Fees: " << syfees << endl;
                    break;
                case 3:
                    if (syfees > 0)
                        pendingfees = total;
                    else if (syfees == 0)
                        pendingfees = 0;
                    total = tyfees + pendingfees;
                    cout << "Total Payable Fees: " << total << endl;
                    cout << "Pending Fees: " << pendingfees << endl;
                    cout << "TY Fees: " << tyfees << endl;
                    cout << "Enter the amount to pay: ";
                    cin >> paid;
                pay3:
                    if (paid <= total or paid >= 0)
                    {
                        if (paid > pendingfees)
                        {
                            tyfees = tyfees - (paid - pendingfees);
                            pendingfees = 0;
                        }
                        else
                            pendingfees -= paid;
                    }
                    else
                    {
                        cout << "Enter Valid Amount\n";
                        goto pay3;
                    }
                    cout << "Total Payable Fees: " << tyfees + pendingfees << endl;
                    cout << "Pending Fees: " << pendingfees << endl;
                    cout << "SY Fees: " << tyfees << endl;
                    break;
                case 4:
                    if (tyfees > 0)
                        pendingfees = total;
                    else if (tyfees == 0)
                        pendingfees = 0;
                    total = btechfees + pendingfees;
                    cout << "Total Payable Fees: " << total << endl;
                    cout << "Pending Fees: " << pendingfees << endl;
                    cout << "TY Fees: " << btechfees << endl;
                    cout << "Enter the amount to pay: ";
                    cin >> paid;
                pay4:
                    if (paid <= total or paid >= 0)
                    {
                        if (paid > pendingfees)
                        {
                            btechfees = btechfees - (paid - pendingfees);
                            pendingfees = 0;
                        }
                        else
                            pendingfees -= paid;
                    }
                    else
                    {
                        cout << "Enter Valid Amount\n";
                        goto pay4;
                    }
                    cout << "Pending Fees        : " << pendingfees << endl;
                    cout << "SY Fees             : " << btechfees << endl;
                    cout << "Total Payable Fees  : " << btechfees + pendingfees << endl;
                    break;
                default:
                    break;
                }
                int pos = obj.tellp();
                obj.seekp(pos - sizeof(*this));
                obj.write((char *)this, sizeof(*this));
            }
            obj.read((char *)this, sizeof(*this));
        }
        if(!flag)
        cout<<"Enter Valid PRN Number.\n";
        obj.close();
    }

    void update_data()
    {
        long long int a;
        Student temp;
        cout << "Enter the PRN number of student: ";
        cin >> a;
        bool flag = false;
        fstream obj;
        obj.open("StudentData.txt", ios::in | ios::out | ios::ate | ios::binary);
        obj.seekg(0);
        obj.read((char *)&temp, sizeof(temp));
        while (!obj.eof())
        {
            if (a == temp.prn)
            {
                flag = true;
                int opt;
                cout << "Select the field you want to edit|n";
                cout << "1. Name" << endl
                     << "2. Email" << endl
                     << "3. Student Mobile No" << endl
                     << "4. Parent Mobile No" << endl
                     << "5. Address" << endl
                     << "6. Date of Birth" << endl
                     << "7. Age" << endl
                     << "8. Caste" << endl;
                cin>>opt;
                switch(opt)
                {
                    case 1:
                    cout<<"Enter Name: ";
                    fflush(stdin);
                    cin.getline(temp.name,30);
                    break;
                    case 2:
                    pt1:
                    cout<<"Enter email: ";
                    cin>>temp.email;
                    if (!validmail(temp.email))
                    {
                        cout << "Please enter valid email address!!!\n";
                        goto pt1;
                    }
                    break;
                    case 3:
                    pt2:
                    cout<<"Enter Student Mobile Number: ";
                    cin>>temp.phoneNo;
                    if (strlen(temp.phoneNo) != 10)
                    {
                        cout << "Enter valid mobile number!!!\n";
                        goto pt2;
                    }
                    break;
                    case 4:
                    pt3:
                    cout<<"Enter Parents Mobile Number: ";
                    cin>>temp.parentNo;
                    if (strlen(temp.parentNo) != 10)
                    {
                        cout << "Enter valid mobile number!!!\n";
                        goto pt3;
                    }
                    break;
                    case 5:
                    cout<<"State: ";
                    fflush(stdin);
                    cin.getline(temp.state,20);
                    cout<<"City: ";
                    fflush(stdin);
                    cin.getline(temp.city,20);
                    cout<<"Town: ";
                    fflush(stdin);
                    cin.getline(temp.street,20);
                    cout<<"Zip Code: ";
                    cin>>zipCode;
                    break;
                    case 6:
                    cout<<"Enter Date of Birth: ";
                    cin>>temp.dob;
                    break;
                    case 7:
                    cout<<"Enter age: ";
                    cin>>temp.age;
                    break;
                    case 8:
                    cout<<"Caste: ";
                    cin>>temp.caste;
                    break;
                    default:
                    cout<<"Enter valid option\n";
                }
                int pos = obj.tellp();
                obj.seekp(pos - sizeof(*this));
                obj.write((char*)&temp, sizeof(temp));
            }
            obj.read((char*)&temp, sizeof(temp));
        }
        obj.close();
        if(flag)
        cout<<"Record Updated Successfullt!!!\n";
        else
        cout<<"Sorry... Data not found...\n";
    }

    void search_data()
    {
        long long int roll;
        cout<<"Enter the PRN number: ";
        cin>>roll;
        ifstream obj;
        obj.open("StudentData.txt", ios::in);
        obj.read((char*)this, sizeof(*this));
        bool flag = true;
        while(!obj.eof())
        {
            if(roll == prn)
            {
                display();
                flag = false;
            }
            obj.read((char*)this, sizeof(*this));
        }
        if(flag)
        cout<<"Sorry...Data Not Found...\n";
        obj.close();
    }
};

int main()
{
    int opt1, opt2, opt3, opt4, opt5;
    long long int y;
    Student obj;
    cout<<"Welcome to GCEK Admission Portal"<<endl<<endl;
    while(1)
    {
        cout<<"\n\n------------ MENU ------------\n\n";
        cout<<"1. Admission.\n"
            <<"2. Pay Fees.\n"
            <<"3. Search Record.\n"
            <<"4. Update Record.\n"
            <<"5. Exit\n";
        cout<<"Your Choice: ";
        cin>>opt1;
        switch(opt1)
        {
            case 1:
            cout<<"\n\n------------ MENU ------------\n\n";
            cout<<"1. First Year"<<endl
                <<"2. Second Year"<<endl
                <<"3. Third Year"<<endl
                <<"4. Fourth Year"<<endl;
            cout<<"Your Choice: ";
            cin>>opt2;
            switch(opt2)
            {
                case 1:
                obj.fy_getdata();
                obj.store_data();
                cout<<"Your Admission is Confirmed!!!\n";
                star();
                break;
                case 2:
                obj.sy_getdata();
                star();
                break;
                case 3:
                obj.ty_getdata();
                star();
                break;
                case 4:
                obj.btech_getdata();
                star();
                break;
                default:
                cout<<"Enter valid option\n";
            }
            break;
            case 2:
            cout<<"Enter PRN: ";
            cin>>y;
            obj.pay_fees(y);
            star();
            break;
            case 3:
            obj.search_data();
            break;
            case 4:
            obj.update_data();
            star();
            break;
            case 5:
            cout<<"Thank You!!!"<<endl;
            star();
            exit(0);
            break;
            default:
            cout<<"Enter Valid Option!!!"<<endl;
        }
    }
    return 0;
}