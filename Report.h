#ifndef REPORT_H
#define REPORT_H

#include <vector>
#include <string>
#include "Finance.h"

using namespace std;

class Report {
public:
    static double getTotalAmount(const vector<Finance*>& records) {
        double total = 0;
        for (Finance* f : records) {
            total += f->getAmount();
        }
        return total;
    }

    static vector<Finance*> filterByCategory(const vector<Finance*>& records, string category) {
        vector<Finance*> filtered;
        for (Finance* finance : records) {
            if (finance->getType() == category) {
                filtered.push_back(finance);
            }
        }
        return filtered;
    }

    static vector<Finance*> filterByMonth(const vector<Finance*>& records, string monthYear) {
        vector<Finance*> filtered;
        for (Finance* finance : records) {
            if (finance->getDate().substr(0, 7) == monthYear) {
                filtered.push_back(finance);
            }
        }
        return filtered;
    }
};

#endif