#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <Status.h>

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
            return SUCCESS;
        }
        return NOT_FOUND;
    }

    int readLinesFile(vector<string> &lines)
    {
        if (!fileExists())
            return NOT_FOUND;

        ifstream output(fileName);
        string line;
        while (getline(output, line))
        {
            lines.push_back(line);
        }
        output.close();
        return SUCCESS;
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