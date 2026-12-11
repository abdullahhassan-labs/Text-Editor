#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTextEdit>
#include <QLabel>
#include <QFontComboBox>
#include <QComboBox>
#include <QAction>
#include <QTreeView>
#include <QFileSystemModel>
#include <QDockWidget>
#include <QString> 
#include <stack>
using namespace std; 
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

    // Widgets
    QTextEdit *textEdit;

    QLabel *wordLabel;
    QLabel *positionLabel;

    QFontComboBox *fontBox;
    QComboBox *sizeBox;

    // File Actions
    QAction *newAction;
    QAction *openAction;
    QAction *saveAction;
    QAction *copyAction;
    QAction *cutAction;
    QAction *pasteAction;
    QAction *exitAction;

    // Format Actions
    QAction *boldAction;
    QAction *italicAction;
    QAction *underlineAction;
    QAction *openFolderAction;
    QAction *alignLeftAction;
    QAction *alignCenterAction;
    QAction *alignRightAction;
    QAction *justifyAction;
    //File Explorer
    QTreeView *fileTree;
    QFileSystemModel *fileModel;
    QDockWidget *fileExplorer;
    //store file path
    QString currentFilePath;
    //Stack
    stack<QString> backStack;
    stack<QString> forwardStack;
    QAction *backAction;
    QAction *forwardAction;
    //Search and replace Action
    QAction *findAction;
    QAction *replaceAction;
};

#endif