#ifndef SIGNUPDIALOG_H
#define SIGNUPDIALOG_H

#include "databasehelper.h"
#include <QDialog>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

class signupDialog : public QDialog
{
     Q_OBJECT

public:
    explicit signupDialog(databaseHelper* dbPtr = nullptr, QWidget *parent = nullptr);
    ~signupDialog() = default;

private slots:
    void createAccountClicked();

private:
    //main layout for signup page
    QVBoxLayout* signupLayout = nullptr;

    QLabel* nameLabel = nullptr;
    QLineEdit* nameInput = nullptr;

    QLabel* passwordLabel = nullptr;
    QLineEdit* passwordInput = nullptr;

    QLabel* ageLabel= nullptr;
    QLineEdit* ageInput = nullptr;

    QLabel* weightLabel = nullptr;
    QLineEdit* weightInput = nullptr;

    //horizontal box layout for buttons
    QHBoxLayout* signupButtonsLayout = nullptr;

    QPushButton* createAccButton = nullptr;
    QPushButton* cancelAccButton = nullptr;

    //ptr to database handler object
    databaseHelper* dbPtr = nullptr;

};

#endif // SIGNUPDIALOG_H
