// This class exists for scalability purpose.

#ifndef USER_H
#define USER_H

#include <string>
using namespace std;
class User
{
private:
    string firstName, lastName, userName, password;
    int age;

public:
    int setFirstName(string firstName)
    {
        int result = verify(firstName);

        if (result != 1)
        {
            return result;
        }
        this->firstName = firstName;

        return 1;
    }

    string getFirstName()
    {
        return firstName;
    }

    int setLastName(string lastName)
    {
        int result = verify(lastName);
        if (result != 1)
        {
            return result;
        }
        this->lastName = lastName;
        return 1;
    }

    string getLastName()
    {
        return lastName;
    }

    int setUserName(string userName)
    {
        int result = verifyUserName(userName);
    }

private:
    int verify(string name)
    {
        if (name.empty())
        {
            return 0; // Empty
        }

        if (name.length() < 3)
        {
            return -1; // Short
        }

        if (name.length() > 20)
        {
            return -2; // Long
        }
        return 1;
    }
    int verifyUserName(string userName)
    {
        int result = verify(userName);
        if (result != 1)
        {
            return result;
        }
        return 1;
        // my own username functionality after doing File Handling Operations;
    }

    int verifyPassword(string password)
    {
        int result = verify(password);
        if (result != 1)
        {
            return result;
        }
        return 1;

        // my own password functionality after doing File Handling Operations;
    }
};

#endif