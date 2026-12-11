#ifndef DATABASEHELPER_H
#define DATABASEHELPER_H

#include <QString>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <vector>
#include "Meal.h"
#include "DailySummary.h"

class databaseHelper
{
public:
    explicit databaseHelper(const QString& dbPath);
    ~databaseHelper();

    bool createTable();
    bool verifyUser(const QString& name, const QString& password);
    bool addUser(const QString& name, const QString& password, int age, float weight, int dailyCalorieLimit = 2000, double dailyBudget = 25.0);

    bool addMeal(const QString& username, const QString& name, int calories, float price, const QString& goal_focus);
    std::vector<Meal> getMeals(const QString& username, int maxCalories, float maxPrice);
    std::vector<Meal> showAllMeals(const QString& username);

    bool logMeal(const QString& username, const QString& mealName, int calories, double price, const QString& dateIso);
    DailySummary getDailySummary(const QString& username, const QString& dateIso);
    bool updateDailyTargets(const QString& username, int calorieLimit, double dailyBudget);

private:
    QString dbPath;
    QSqlDatabase db;
};

#endif // DATABASEHELPER_H