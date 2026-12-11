#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QString>
#include <vector>
#include <QMessageBox>
#include <QString>
#include <QMessageBox>
#include "databasehelper.h"

class loginWidget : public QWidget
{
    Q_OBJECT

public:
    explicit loginWidget(databaseHelper* dbHelper = nullptr, QWidget *parent = nullptr);
    ~loginWidget() = default;


signals:
    void loginSucceeded(const QString& username);
    void signUpRequest();


private slots:
    void loginClicked();
    void signUpClicked();    

private:

    QVBoxLayout *loginLayout = nullptr;
    QHBoxLayout *buttonLayout = nullptr;
    QLabel* loginLabel = nullptr;
    QLineEdit* usernameBox = nullptr;
    QLineEdit* passwordBox = nullptr;
    QPushButton* loginButton = nullptr;
    QPushButton* signUpButton = nullptr;
    std::vector<QLineEdit*> inputFields;

    //ptr to database helper class for sql queries
    databaseHelper *dbHelper = nullptr;
};



#endif // LOGINWIDGET_H
