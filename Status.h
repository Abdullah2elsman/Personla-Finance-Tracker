#ifndef STATUS_H
#define STATUS_H

enum Status
{
    SUCCESS = 1,
    INVALID_AMOUNT,
    INVALID_TYPE,
    INVALID_DATE,
    EXISTS,
    NOT_FOUND,
    FILE_ERROR,
    FILE_OPEN_ERROR
};

#endif