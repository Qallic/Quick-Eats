#include "mainwindow.h"
#include "loginwidget.h"
#include "databasehelper.h"
#include <QApplication>
#include <QDebug>
#include <QMenu>
#include <QMenuBar>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    //MainWindow w;



    //check if database is made
    databaseHelper *dbManager = new databaseHelper("databasetest.db");

    //creates the tables and opens the database connection
    if(dbManager->createTable())
    {
        qDebug() << "Tables created";
    }
    else
    {
        qDebug() << "Error: failed to create tables";
        return 1;
    }


    MainWindow w(dbManager);

    //Menu bar for exproting
    w.menuBar();
    w.setWindowTitle("Wellness and Meal Tracker");


    w.show();
    return QApplication::exec();
}




