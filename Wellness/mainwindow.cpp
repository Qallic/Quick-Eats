#include "mainwindow.h"
#include "databasehelper.h"
#include "loginwidget.h"
#include "Meal.h"

#include <QStackedWidget>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QLabel>
#include <QProgressBar>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QMessageBox>
#include <QDate>
#include <algorithm>
#include <cmath>

MainWindow::MainWindow(databaseHelper *db, QWidget *parent)
    : QMainWindow(parent), dbHelper(db)
{
    stackedWidget = new QStackedWidget(this);
    loginView = new loginWidget(dbHelper, this);
    mealsPage = new QWidget(this);

    setupMealsPage();

    stackedWidget->addWidget(loginView);
    stackedWidget->addWidget(mealsPage);
    setCentralWidget(stackedWidget);

    connect(loginView, &loginWidget::loginSucceeded, this, &MainWindow::onLoginSucceeded);
    connect(addMealButton, &QPushButton::clicked, this, &MainWindow::onAddMealClicked);
    connect(filterMealsButton, &QPushButton::clicked, this, &MainWindow::onFilterMealsClicked);
    connect(showAllButton, &QPushButton::clicked, this, &MainWindow::onShowAllMealsClicked);
    connect(logSelectedMealButton, &QPushButton::clicked, this, &MainWindow::onLogSelectedMealClicked);
    connect(saveTargetsButton, &QPushButton::clicked, this, &MainWindow::onSaveTargetsClicked);

    resize(480, 740);
}

MainWindow::~MainWindow() = default;

void MainWindow::setupMealsPage()
{
    QVBoxLayout *layout = new QVBoxLayout(mealsPage);

    // Daily summary section
    layout->addWidget(new QLabel("Today's Calorie & Budget Summary", mealsPage));

    calorieSummaryLabel = new QLabel("Calories: 0 / 2000 cal", mealsPage);
    calorieProgressBar = new QProgressBar(mealsPage);
    calorieProgressBar->setRange(0, 100);
    calorieProgressBar->setValue(0);

    budgetSummaryLabel = new QLabel("Budget: $0.00 / $25.00", mealsPage);
    budgetProgressBar = new QProgressBar(mealsPage);
    budgetProgressBar->setRange(0, 100);
    budgetProgressBar->setValue(0);

    layout->addWidget(calorieSummaryLabel);
    layout->addWidget(calorieProgressBar);
    layout->addWidget(budgetSummaryLabel);
    layout->addWidget(budgetProgressBar);

    QHBoxLayout *targetsLayout = new QHBoxLayout();
    calorieLimitSpinBox = new QSpinBox(mealsPage);
    calorieLimitSpinBox->setRange(500, 10000);
    calorieLimitSpinBox->setSingleStep(50);
    calorieLimitSpinBox->setValue(2000);
    calorieLimitSpinBox->setPrefix("Cal Limit: ");

    dailyBudgetSpinBox = new QDoubleSpinBox(mealsPage);
    dailyBudgetSpinBox->setRange(1.00, 500.00);
    dailyBudgetSpinBox->setSingleStep(1.00);
    dailyBudgetSpinBox->setDecimals(2);
    dailyBudgetSpinBox->setValue(25.00);
    dailyBudgetSpinBox->setPrefix("Budget $: ");

    saveTargetsButton = new QPushButton("Save Targets", mealsPage);

    targetsLayout->addWidget(calorieLimitSpinBox);
    targetsLayout->addWidget(dailyBudgetSpinBox);
    targetsLayout->addWidget(saveTargetsButton);
    layout->addLayout(targetsLayout);

    // Add meal section
    layout->addWidget(new QLabel("Add a Meal", mealsPage));

    mealNameEdit = new QLineEdit(mealsPage);
    mealNameEdit->setPlaceholderText("Meal name ex: Chicken Bowl");

    caloriesEdit = new QLineEdit(mealsPage);
    caloriesEdit->setPlaceholderText("Calories ex: 550");

    priceEdit = new QLineEdit(mealsPage);
    priceEdit->setPlaceholderText("Price ex: 11.50");

    goalFocusEdit = new QLineEdit(mealsPage);
    goalFocusEdit->setPlaceholderText("Goal focus ex: High Protein");

    addMealButton = new QPushButton("Add Meal", mealsPage);

    layout->addWidget(mealNameEdit);
    layout->addWidget(caloriesEdit);
    layout->addWidget(priceEdit);
    layout->addWidget(goalFocusEdit);
    layout->addWidget(addMealButton);

    // Filter & list section
    layout->addWidget(new QLabel("Filter Meals", mealsPage));

    maxCaloriesEdit = new QLineEdit(mealsPage);
    maxCaloriesEdit->setPlaceholderText("Max calories ex: 700");

    maxPriceEdit = new QLineEdit(mealsPage);
    maxPriceEdit->setPlaceholderText("Max price ex: 15.00");

    filterMealsButton = new QPushButton("Show Matching Meals", mealsPage);
    showAllButton = new QPushButton("Show All Meals", mealsPage);
    logSelectedMealButton = new QPushButton("Log Selected Meal Today", mealsPage);

    layout->addWidget(maxCaloriesEdit);
    layout->addWidget(maxPriceEdit);
    layout->addWidget(filterMealsButton);
    layout->addWidget(showAllButton);
    layout->addWidget(logSelectedMealButton);

    mealListWidget = new QListWidget(mealsPage);
    layout->addWidget(mealListWidget, 1);
}

void MainWindow::onLoginSucceeded(const QString &username)
{
    currentUsername = username.trimmed();
    stackedWidget->setCurrentWidget(mealsPage);
    refreshDailySummary();
    onShowAllMealsClicked();
}

void MainWindow::refreshDailySummary()
{
    if (dbHelper == nullptr || currentUsername.isEmpty()) {
        return;
    }

    const QString todayIso = QDate::currentDate().toString(Qt::ISODate);
    const DailySummary summary = dbHelper->getDailySummary(currentUsername, todayIso);

    const QString calText = "Calories: " + QString::number(summary.caloriesLogged) + " / " + QString::number(summary.calorieLimit) + " cal";
    calorieSummaryLabel->setText(calText);

    const int calPercent = (summary.calorieLimit > 0) ? std::clamp(static_cast<int>(std::round((summary.caloriesLogged * 100.0) / summary.calorieLimit)), 0, 100) : 0;
    calorieProgressBar->setValue(calPercent);

    const QString budgetText = "Budget: $" + QString::number(summary.spentToday, 'f', 2) + " / $" + QString::number(summary.dailyBudget, 'f', 2);
    budgetSummaryLabel->setText(budgetText);

    const int budgetPercent = (summary.dailyBudget > 0.0) ? std::clamp(static_cast<int>(std::round((summary.spentToday * 100.0) / summary.dailyBudget)), 0, 100) : 0;
    budgetProgressBar->setValue(budgetPercent);

    calorieLimitSpinBox->setValue(summary.calorieLimit);
    dailyBudgetSpinBox->setValue(summary.dailyBudget);
}

void MainWindow::onSaveTargetsClicked()
{
    if (dbHelper == nullptr || currentUsername.isEmpty()) {
        QMessageBox::warning(this, "Error", "No active user session or database helper available.");
        return;
    }

    const int calLimit = calorieLimitSpinBox->value();
    const double budget = dailyBudgetSpinBox->value();

    if (!dbHelper->updateDailyTargets(currentUsername, calLimit, budget)) {
        QMessageBox::warning(this, "Database Error", "Could not update daily calorie and budget targets.");
        return;
    }

    refreshDailySummary();
    QMessageBox::information(this, "Targets Saved", "Your daily calorie limit and budget have been updated.");
}

void MainWindow::onAddMealClicked()
{
    if (dbHelper == nullptr || currentUsername.isEmpty()) {
        QMessageBox::warning(this, "Error", "Database helper or signed-in user is not available.");
        return;
    }

    const QString name = mealNameEdit->text().trimmed();
    bool calOk = false;
    bool priceOk = false;
    const int calories = caloriesEdit->text().trimmed().toInt(&calOk);
    const float price = priceEdit->text().trimmed().toFloat(&priceOk);
    const QString goalFocus = goalFocusEdit->text().trimmed();

    if (name.isEmpty() || !calOk || calories < 0 || !priceOk || price < 0.0f) {
        QMessageBox::warning(this, "Invalid Input", "Enter a valid meal name, non-negative calories, and non-negative price.");
        return;
    }

    if (!dbHelper->addMeal(currentUsername, name, calories, price, goalFocus)) {
        QMessageBox::warning(this, "Database Error", "Could not save meal to database.");
        return;
    }

    mealNameEdit->clear();
    caloriesEdit->clear();
    priceEdit->clear();
    goalFocusEdit->clear();

    if (!maxCaloriesEdit->text().trimmed().isEmpty() && !maxPriceEdit->text().trimmed().isEmpty()) {
        onFilterMealsClicked();
    } else {
        onShowAllMealsClicked();
    }
}

void MainWindow::onFilterMealsClicked()
{
    if (dbHelper == nullptr || currentUsername.isEmpty()) {
        QMessageBox::warning(this, "Error", "Database helper or signed-in user is not available.");
        return;
    }

    bool calOk = false;
    bool priceOk = false;
    const int maxCalories = maxCaloriesEdit->text().trimmed().toInt(&calOk);
    const float maxPrice = maxPriceEdit->text().trimmed().toFloat(&priceOk);

    if (!calOk || maxCalories < 0 || !priceOk || maxPrice < 0.0f) {
        QMessageBox::warning(this, "Invalid Filter", "Enter valid numbers for max calories and max price.");
        return;
    }

    refreshMealList(maxCalories, maxPrice);
}

void MainWindow::refreshMealList(int maxCalories, float maxPrice)
{
    const std::vector<Meal> meals = dbHelper->getMeals(currentUsername, maxCalories, maxPrice);
    renderMeals(meals, "No meals found under those calorie and price limits.");
}

void MainWindow::onShowAllMealsClicked()
{
    if (dbHelper == nullptr || currentUsername.isEmpty()) {
        QMessageBox::warning(this, "Error", "Database helper or signed-in user is not available.");
        return;
    }

    maxCaloriesEdit->clear();
    maxPriceEdit->clear();
    renderMeals(dbHelper->showAllMeals(currentUsername), "No meals saved in the database yet.");
}

void MainWindow::onLogSelectedMealClicked()
{
    if (dbHelper == nullptr || currentUsername.isEmpty()) {
        QMessageBox::warning(this, "Error", "Database helper or signed-in user is not available.");
        return;
    }

    const int row = mealListWidget->currentRow();
    if (row < 0 || row >= static_cast<int>(displayedMeals.size())) {
        QMessageBox::information(this, "Select a Meal", "Select a meal from the list first to log it for today.");
        return;
    }

    const Meal &selected = displayedMeals[static_cast<size_t>(row)];
    const QString todayIso = QDate::currentDate().toString(Qt::ISODate);

    if (!dbHelper->logMeal(currentUsername, selected.name, selected.calories, selected.price, todayIso)) {
        QMessageBox::warning(this, "Database Error", "Could not log meal for today.");
        return;
    }

    refreshDailySummary();
    const QString message = "Logged " + selected.name + " (" + QString::number(selected.calories) + " cal, $" + QString::number(selected.price, 'f', 2) + ") for " + todayIso + ".";
    QMessageBox::information(this, "Meal Logged", message);
}

void MainWindow::renderMeals(const std::vector<Meal> &meals, const QString &emptyMessage)
{
    mealListWidget->clear();
    displayedMeals = meals;

    for (const Meal &meal : meals) {
        const QString rowText = meal.name + " | " + QString::number(meal.calories) + " cal | $" + QString::number(meal.price, 'f', 2) + " | " + meal.goalFocus;
        mealListWidget->addItem(rowText);
    }

    if (meals.empty()) {
        mealListWidget->addItem(emptyMessage);
    }
}