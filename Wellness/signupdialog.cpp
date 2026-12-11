#include "signupdialog.h"
#include <QString>
#include <QMessageBox>

signupDialog::signupDialog(databaseHelper* dbPtr, QWidget *parent)
    :QDialog(parent) //do i need this and what is it
{
    //recieves pointer to database helper class to insert into its table
    this->dbPtr = dbPtr;

    this->setWindowTitle("Sign Up Page");
    this->resize(300,350);

    //create main layout
    signupLayout = new QVBoxLayout(this);

    //name box and label
    nameLabel = new QLabel("Name", this);
    nameInput = new QLineEdit(this);
    nameInput->setPlaceholderText("Enter your name");

    //password box and label
    passwordLabel = new QLabel("Password", this);
    passwordInput = new QLineEdit(this);
    passwordInput->setPlaceholderText("Enter password");

    //Age box and label
    ageLabel = new QLabel("Age", this);
    ageInput = new QLineEdit(this);
    ageInput->setPlaceholderText("Enter your age");

    //weight box and label
    weightLabel = new QLabel("Weight in pounds", this);
    weightInput = new QLineEdit(this);
    weightInput->setPlaceholderText("Please enter a whole number ex: 117 or 229");

    //sign up buttons and layout
    signupButtonsLayout = new QHBoxLayout();

    createAccButton = new QPushButton("Create Account", this);
    cancelAccButton = new QPushButton("Cancel", this);

    //addbuttons to horizontal layout
    signupButtonsLayout->addWidget(createAccButton);
    signupButtonsLayout->addWidget(cancelAccButton);

    //add buttons and labels to the main layout

    signupLayout->addWidget(nameLabel);
    signupLayout->addWidget(nameInput);
    signupLayout->addWidget(passwordLabel);
    signupLayout->addWidget(passwordInput);
    signupLayout->addWidget(ageLabel);
    signupLayout->addWidget(ageInput);
    signupLayout->addWidget(weightLabel);
    signupLayout->addWidget(weightInput);
    signupLayout->addLayout(signupButtonsLayout);

    connect(createAccButton, &QPushButton::clicked, this, &signupDialog::createAccountClicked);
    connect(cancelAccButton, &QPushButton::clicked, this, &QDialog::reject);
}

void signupDialog::createAccountClicked()
{
    //if database manager ptr isnt given in constructor were unable to querry the database so return and print error
    if(dbPtr == nullptr)
    {
        QMessageBox::warning(this, "Error: ", " Unable to query database as the database helper ptr was not given");
        return;
    }

    const QString name = nameInput->text().trimmed();
    const QString password = passwordInput->text().trimmed();
    const int age = ageInput->text().toInt();
    const float weight = weightInput->text().toFloat();

    if(name.isEmpty() || password.isEmpty() || age <= 0 || age > 100 || ageInput->text().isEmpty() || weight <= 0 || weight > 500 ||weightInput->text().isEmpty())
    {
        QMessageBox::warning(this, "Error creating account" , "No fields can be empty and weight cannot surpass 500 ");
        return;
    }

    bool adduserSuccess = dbPtr->addUser(name, password, age, weight);
    //if user is added successfully a true value will be returned to adduserSuccess

    if(adduserSuccess)
    {
        QMessageBox::information(this, "Success!" , "Users account created");
        //closes dialog box
        accept();
        return;
    }
    else
    {
        QMessageBox::warning(this, "Error" , " Account could not be created");
        return;
    }
}
