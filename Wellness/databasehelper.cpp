#include "databasehelper.h"
#include <exception>

databaseHelper::databaseHelper(const QString& dbPath)
{
    this->dbPath = dbPath;
}

databaseHelper::~databaseHelper()
{
    if (db.isOpen()) {
        db.close();
    }
}

bool databaseHelper::createTable()
{
    if (!QSqlDatabase::contains("qt_sql_default_connection")) {
        db = QSqlDatabase::addDatabase("QSQLITE");
    } else {
        db = QSqlDatabase::database();
    }

    db.setDatabaseName(dbPath);

    if (!db.open()) {
        qDebug() << "Error opening database:" << db.lastError().text();
        return false;
    }

    QSqlQuery query(db);

    bool usersOk = query.exec(
        "CREATE TABLE IF NOT EXISTS users ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "username TEXT NOT NULL UNIQUE, "
        "password TEXT NOT NULL, "
        "age INTEGER NOT NULL, "
        "weight REAL NOT NULL, "
        "daily_calorie_limit INTEGER NOT NULL DEFAULT 2000, "
        "daily_budget REAL NOT NULL DEFAULT 25.0)"
        );

    if (!usersOk) {
        qDebug() << "Error creating users table:" << query.lastError().text();
        return false;
    }

    bool mealsOk = query.exec(
        "CREATE TABLE IF NOT EXISTS meals ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "username TEXT NOT NULL, "
        "name TEXT NOT NULL, "
        "calories INTEGER NOT NULL, "
        "price REAL NOT NULL, "
        "goal_focus TEXT NOT NULL)"
        );

    if (!mealsOk) {
        qDebug() << "Error creating meals table:" << query.lastError().text();
        return false;
    }

    bool logsOk = query.exec(
        "CREATE TABLE IF NOT EXISTS meal_logs ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "username TEXT NOT NULL, "
        "meal_name TEXT NOT NULL, "
        "calories INTEGER NOT NULL, "
        "price REAL NOT NULL, "
        "logged_date TEXT NOT NULL)"
        );

    if (!logsOk) {
        qDebug() << "Error creating meal_logs table:" << query.lastError().text();
        return false;
    }

    return true;
}

bool databaseHelper::verifyUser(const QString& name, const QString& password)
{
    if (!db.isOpen()) {
        qDebug() << "Database is not open.";
        return false;
    }

    QSqlQuery query(db);
    query.prepare("SELECT id FROM users WHERE username = :username AND password = :password");
    query.bindValue(":username", name);
    query.bindValue(":password", password);

    if (!query.exec()) {
        qDebug() << "Error verifying user:" << query.lastError().text();
        return false;
    }

    if (query.next()) {
        qDebug() << "Login for" << name << "Successful";
        return true;
    }

    return false;
}

bool databaseHelper::addUser(const QString& name, const QString& password, int age, float weight, int dailyCalorieLimit, double dailyBudget)
{
    if (!db.isOpen()) {
        qDebug() << "Database is not open.";
        return false;
    }

    const double roundedBudget = std::round(dailyBudget * 100.0) / 100.0;

    QSqlQuery query(db);
    query.prepare(
        "INSERT INTO users(username, password, age, weight, daily_calorie_limit, daily_budget) "
        "VALUES (:username, :password, :age, :weight, :cal_limit, :budget)"
        );
    query.bindValue(":username", name);
    query.bindValue(":password", password);
    query.bindValue(":age", age);
    query.bindValue(":weight", static_cast<double>(weight));
    query.bindValue(":cal_limit", dailyCalorieLimit);
    query.bindValue(":budget", roundedBudget);

    if (!query.exec()) {
        qDebug() << "Error adding user into table:" << query.lastError().text();
        return false;
    }

    return true;
}

bool databaseHelper::addMeal(const QString& username, const QString& name, int calories, float price, const QString& goal_focus)
{
    if (!db.isOpen()) {
        qDebug() << "Database is not open.";
        return false;
    }

    const double roundedPrice = std::round(static_cast<double>(price) * 100.0) / 100.0;

    QSqlQuery query(db);
    query.prepare(
        "INSERT INTO meals(username, name, calories, price, goal_focus) "
        "VALUES (:username, :name, :calories, :price, :goal_focus)"
        );
    query.bindValue(":username", username);
    query.bindValue(":name", name);
    query.bindValue(":calories", calories);
    query.bindValue(":price", roundedPrice);
    query.bindValue(":goal_focus", goal_focus);

    if (!query.exec()) {
        qDebug() << "Error adding meal into meals table:" << query.lastError().text();
        return false;
    }

    return true;
}

std::vector<Meal> databaseHelper::getMeals(const QString& username, int maxCalories, float maxPrice)
{
    std::vector<Meal> validMeals;

    if (!db.isOpen()) {
        qDebug() << "Database is not open.";
        return validMeals;
    }

    const double roundedMaxPrice = std::round(static_cast<double>(maxPrice) * 100.0) / 100.0;

    QSqlQuery query(db);
    query.prepare(
        "SELECT name, calories, price, goal_focus FROM meals "
        "WHERE username = :username AND calories <= :maxCal AND price <= :maxPrice"
        );
    query.bindValue(":username", username);
    query.bindValue(":maxCal", maxCalories);
    query.bindValue(":maxPrice", roundedMaxPrice);

    if (!query.exec()) {
        qDebug() << "Error selecting meals from table:" << query.lastError().text();
        return validMeals;
    }

    try {
        while (query.next()) {
            Meal currentMeal;
            currentMeal.name = query.value(0).toString();
            currentMeal.calories = query.value(1).toInt();
            currentMeal.price = query.value(2).toFloat();
            currentMeal.goalFocus = query.value(3).toString();
            validMeals.push_back(currentMeal);
        }
    } catch (const std::exception &e) {
        qDebug() << "Exception while reading filtered meals:" << e.what();
        validMeals.clear();
    }

    return validMeals;
}

std::vector<Meal> databaseHelper::showAllMeals(const QString& username)
{
    std::vector<Meal> results;

    if (!db.isOpen()) {
        qDebug() << "Database is not open.";
        return results;
    }

    QSqlQuery query(db);
    query.prepare("SELECT name, calories, price, goal_focus FROM meals WHERE username = :username");
    query.bindValue(":username", username);

    if (!query.exec()) {
        qDebug() << "Error querying all meals:" << query.lastError().text();
        return results;
    }

    while (query.next()) {
        Meal currentMeal;
        currentMeal.name = query.value(0).toString();
        currentMeal.calories = query.value(1).toInt();
        currentMeal.price = query.value(2).toFloat();
        currentMeal.goalFocus = query.value(3).toString();
        results.push_back(currentMeal);
    }

    return results;
}

bool databaseHelper::logMeal(const QString& username, const QString& mealName, int calories, double price, const QString& dateIso)
{
    if (!db.isOpen()) {
        qDebug() << "Database is not open.";
        return false;
    }

    const double roundedPrice = std::round(price * 100.0) / 100.0;

    QSqlQuery query(db);
    query.prepare(
        "INSERT INTO meal_logs(username, meal_name, calories, price, logged_date) "
        "VALUES (:username, :meal_name, :calories, :price, :logged_date)"
        );
    query.bindValue(":username", username);
    query.bindValue(":meal_name", mealName);
    query.bindValue(":calories", calories);
    query.bindValue(":price", roundedPrice);
    query.bindValue(":logged_date", dateIso);

    if (!query.exec()) {
        qDebug() << "Error logging meal:" << query.lastError().text();
        return false;
    }

    return true;
}

DailySummary databaseHelper::getDailySummary(const QString& username, const QString& dateIso)
{
    DailySummary summary;

    if (!db.isOpen()) {
        qDebug() << "Database is not open.";
        return summary;
    }

    QSqlQuery userQuery(db);
    userQuery.prepare("SELECT daily_calorie_limit, daily_budget FROM users WHERE username = :username");
    userQuery.bindValue(":username", username);

    if (userQuery.exec() && userQuery.next()) {
        summary.calorieLimit = userQuery.value(0).toInt();
        summary.dailyBudget = userQuery.value(1).toDouble();
    }

    QSqlQuery logQuery(db);
    logQuery.prepare(
        "SELECT COALESCE(SUM(calories), 0), COALESCE(SUM(price), 0.0) "
        "FROM meal_logs WHERE username = :username AND logged_date = :logged_date"
        );
    logQuery.bindValue(":username", username);
    logQuery.bindValue(":logged_date", dateIso);

    if (logQuery.exec() && logQuery.next()) {
        summary.caloriesLogged = logQuery.value(0).toInt();
        summary.spentToday = logQuery.value(1).toDouble();
    }

    return summary;
}

bool databaseHelper::updateDailyTargets(const QString& username, int calorieLimit, double dailyBudget)
{
    if (!db.isOpen()) {
        qDebug() << "Database is not open.";
        return false;
    }

    const double roundedBudget = std::round(dailyBudget * 100.0) / 100.0;

    QSqlQuery query(db);
    query.prepare(
        "UPDATE users SET daily_calorie_limit = :cal_limit, daily_budget = :budget "
        "WHERE username = :username"
        );
    query.bindValue(":cal_limit", calorieLimit);
    query.bindValue(":budget", roundedBudget);
    query.bindValue(":username", username);

    if (!query.exec()) {
        qDebug() << "Error updating daily targets:" << query.lastError().text();
        return false;
    }

    return true;
}