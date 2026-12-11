#include "loginwidget.h"
#include "signupdialog.h"

loginWidget::loginWidget(databaseHelper* dbHelper, QWidget *parent)
    : QWidget(parent)
{

    //assign database helper ptr to databaseHelper
    this->dbHelper = dbHelper;

    //create main layout for login page
    loginLayout = new QVBoxLayout(this);

    //create text box for name and password
    loginLabel = new QLabel("<h2>Meal and calorie tracker</h2>", this);

    //add name and password input textbox
    usernameBox = new QLineEdit(this);
    passwordBox = new QLineEdit(this);

    usernameBox->setPlaceholderText("Enter name");
    passwordBox->setPlaceholderText("Enter password");

    //store line inputs in vector
    inputFields.push_back(usernameBox);
    inputFields.push_back(passwordBox);

    //create layout for horizontal buttons
    buttonLayout = new QHBoxLayout();

    //add login and sign up buttons
    loginButton = new QPushButton("login", this);
    signUpButton = new QPushButton("Sign up", this);


    //add buttons to horizontal layout
    buttonLayout->addWidget(loginButton);
    buttonLayout->addWidget(signUpButton);
    //add labels and input boxes to main layout

    loginLayout->addWidget(loginLabel);
    loginLayout->addWidget(usernameBox);
    loginLayout->addWidget(passwordBox);
    loginLayout->addLayout(buttonLayout);

    connect(loginButton, &QPushButton::clicked, this, &loginWidget::loginClicked);
    connect(signUpButton, &QPushButton::clicked, this, &loginWidget::signUpClicked);
}

void loginWidget::loginClicked()
{
    //if database manager ptr isnt given in constructor were unable to querry the database so return and print error
    if(dbHelper == nullptr)
    {
        QMessageBox::warning(this, "Error: ", " Unable to query database as the database helper ptr was not given");
        return;
    }

    //check for valid input from boxes
    //TODO: could use try catch to make sure vector doesnt throw out of bounds if not input given
    const QString nameInput = inputFields.at(0)->text().trimmed();
    const QString passwordInput = inputFields.at(1)->text().trimmed();

    if(nameInput.isEmpty() || passwordInput.isEmpty())
    {
        //TODO: Add emit status to say login failed dont forget
        QMessageBox::warning(this, "Error: ", "Please provide input to both username and password text boxes");
        return;
    }

    bool loginsucceed = dbHelper->verifyUser(nameInput, passwordInput);

    if (loginsucceed)
    {
        passwordBox->clear();
        emit loginSucceeded(nameInput);
    }
    else
    {
        QMessageBox::warning(this, "Login Failed", "Account not found.");
    }
}

void loginWidget::signUpClicked()
{
    if (dbHelper == nullptr) {
        QMessageBox::warning(this, "Error", "Database helper is not available.");
        return;
    }
/*
    //if text box is empty dont call sign up box
    if(inputFields.at(0)->text().isEmpty() || inputFields.at(1)->text().isEmpty())
    {
        //TODO: Add emit status to say login failed dont forget
        QMessageBox::warning(this, "Error: ", "Please provide input to both username and password text boxes");
        return;
    }
*/

    signupDialog dialog(dbHelper, this);
    if (dialog.exec() == QDialog::Accepted) {
        qDebug() << "New user registered via sign-up dialog.";
    }
}