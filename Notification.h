#ifndef NOTIFICATION_H
#define NOTIFICATION_H

class Notification {
public:

    int getBudgetAlertLevel(double currentSpent, double limit, double warningThreshold = 0.8) {
        if (limit <= 0) return -1; // There is no budget set

        if (currentSpent >= limit) {
            return 2; // Exceeded
        } 
        else if (currentSpent >= (limit * warningThreshold)) {
            return 1; // Warning
        }

        return 0; // Safe
    }

    double getSpendingPercentage(double currentSpent, double limit) {
        if (limit <= 0) return 0.0;
        return (currentSpent / limit) * 100.0;
    }
};

#endif