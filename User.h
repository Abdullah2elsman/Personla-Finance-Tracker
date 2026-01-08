#include <string>
using namespace std;
class User
{
private:
    string firstName, secondName;
    int age;

public:
    User()
    {
    }

    int setFirstName(string firstName)
    {

        return 1;
    }

    string getFirstName()
    {
        return firstName;
    }

    int setSecondName(char *firstName)
    {

        return 1;
    }

    string getSecondName()
    {
        return firstName;
    }
};