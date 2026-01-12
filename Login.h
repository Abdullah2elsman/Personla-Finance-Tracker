// This class exists for scalability purpose.

#include "FileHandler.h"
#include "User.h"
class Login
{
private:
    FileHandler *file;
    User *user;

public:
    Login()
    {
        file = new FileHandler("users.txt");
        user = __null;
    }

    int loginUser(string userName, string password)
    {
        if(!file->fileExists()){
            file->writeToFile("root:123", 1);
        }
        /*
            1- check if the file is exists or what if not create file with username root and password 123
            2- read the file and check if user exist or not
            3- (optional) put id to the user
        */

        
    }
};