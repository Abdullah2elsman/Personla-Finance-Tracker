#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <iostream>
#include <string>
#include <fstream>
#include <vector>

using namespace std;
class FileHandler
{
private:
    string fileName;

public:
    FileHandler(string fileName)
    {
        this->fileName = fileName;
    }

    int writeToFile(string text, int append = 0)
    {
        ofstream file;

        if (append)
        {
            file.open(fileName, ios::app);
        }
        else
        {
            file.open(fileName, ios::trunc);
        }

        if (file.is_open())
        {
            file << text << endl;
            file.close();
            return 1;
        }
        return 0;
    }

    int readFromFile(vector<string> &file)
    {
        if (!fileExists())
            return 0;

        ifstream output(fileName);
        string line;
        while (getline(output, line))
        {
            file.push_back(line);
        }
        output.close();
        return 1;
    }

    int fileExists()
    {
        ifstream file(fileName);
        return file.good();
    }

    void createFile()
    {
        ofstream file(fileName, ios::trunc);
        file.close();
    }
};

#endif