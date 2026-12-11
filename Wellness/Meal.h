#ifndef MEAL_H
#define MEAL_H

#include <QString>

struct Meal {
    QString name;
    int calories = 0;
    float price = 0.0f;
    QString goalFocus;
};
#endif // MEAL_H
