#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <vector>
#include "Meal.h"

class QStackedWidget;
class QWidget;
class QLineEdit;
class QPushButton;
class QListWidget;
class QLabel;
class QProgressBar;
class QSpinBox;
class QDoubleSpinBox;
class databaseHelper;
class loginWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(databaseHelper *db, QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onLoginSucceeded(const QString &username);
    void onAddMealClicked();
    void onFilterMealsClicked();
    void onShowAllMealsClicked();
    void onLogSelectedMealClicked();
    void onSaveTargetsClicked();

private:
    void setupMealsPage();
    void refreshDailySummary();
    void refreshMealList(int maxCalories, float maxPrice);
    void renderMeals(const std::vector<Meal> &meals, const QString &emptyMessage);

    databaseHelper *dbHelper = nullptr;
    QString currentUsername;

    QStackedWidget *stackedWidget = nullptr;
    loginWidget *loginView = nullptr;
    QWidget *mealsPage = nullptr;

    // Daily calorie & budget tracker UI
    QLabel *calorieSummaryLabel = nullptr;
    QProgressBar *calorieProgressBar = nullptr;
    QLabel *budgetSummaryLabel = nullptr;
    QProgressBar *budgetProgressBar = nullptr;
    QSpinBox *calorieLimitSpinBox = nullptr;
    QDoubleSpinBox *dailyBudgetSpinBox = nullptr;
    QPushButton *saveTargetsButton = nullptr;

    // Add-meal inputs
    QLineEdit *mealNameEdit = nullptr;
    QLineEdit *caloriesEdit = nullptr;
    QLineEdit *priceEdit = nullptr;
    QLineEdit *goalFocusEdit = nullptr;
    QPushButton *addMealButton = nullptr;

    // Filter & list controls
    QLineEdit *maxCaloriesEdit = nullptr;
    QLineEdit *maxPriceEdit = nullptr;
    QPushButton *filterMealsButton = nullptr;
    QPushButton *showAllButton = nullptr;
    QPushButton *logSelectedMealButton = nullptr;

    // Results list
    QListWidget *mealListWidget = nullptr;
    std::vector<Meal> displayedMeals;
};

#endif // MAINWINDOW_H