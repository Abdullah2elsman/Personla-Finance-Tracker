#ifndef STATUS_H
#define STATUS_H

enum Status
{
    // Success Group
    SUCCESS = 1,
    ADDED = 2,
    UPDATED = 3,
    DELETED = 4,

    // Error Group
    INVALID_AMOUNT = -1,
    INVALID_TYPE = -2,
    INVALID_DATE = -3,
    EXISTS = -4,
    NOT_FOUND = -5,
    FILE_ERROR = -6,
    FILE_OPEN_ERROR = -7,
};

#endif