#include "mainwindow.h"
#include "connections.h"
#include <QToolBar>
#include <QAction>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QStatusBar>
#include <QLabel>
#include <QRegularExpression>
#include <QFontComboBox>
#include <QComboBox>
#include <QTextCharFormat>
#include <QTextCursor>
#include <QFont>
#include <QIcon>
#include <QStyle>
#include <QMenuBar>
#include <QMenu>
#include <QApplication>
#include <QDockWidget>
#include <QTreeWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("TextEditor");
    resize(1200, 750);

    textEdit = new QTextEdit(this);
    setCentralWidget(textEdit);
     
    fileExplorer =
    new QDockWidget(
        "Files",
        this
    );

   fileTree = new QTreeView();

   fileModel = new QFileSystemModel(this);

   fileModel->setRootPath("");

    fileTree->setModel(fileModel);

    fileExplorer->setWidget(fileTree);
     fileTree->hideColumn(1);
    fileTree->hideColumn(2);
    fileTree->hideColumn(3);

    addDockWidget(
        Qt::LeftDockWidgetArea,
        fileExplorer
);
    
    QFile styleFile("Styles/style.qss");

    if(styleFile.open(QFile::ReadOnly))
    {
        QString styleSheet =
            QTextStream(&styleFile).readAll();

        qApp->setStyleSheet(styleSheet);
    }

    // Menu Bar
    QMenu *fileMenu = menuBar()->addMenu("File");
    QMenu *editMenu = menuBar()->addMenu("Edit");
    QMenu *formatMenu = menuBar()->addMenu("Format");
    QMenu *viewMenu = menuBar()->addMenu("View");
    QMenu *helpMenu = menuBar()->addMenu("Help");

    // Status Bar
    wordLabel = new QLabel("Words: 0");
    positionLabel = new QLabel("Ln 1, Col 1 | UTF-8");
    viewMenu->addAction(
    fileExplorer->toggleViewAction()
    );
    statusBar()->addWidget(wordLabel);
    statusBar()->addPermanentWidget(positionLabel);

    // Main Toolbar
    QToolBar *toolBar = addToolBar("Main Toolbar");

    toolBar->setIconSize(QSize(20,20));
    toolBar->setToolButtonStyle(
        Qt::ToolButtonTextUnderIcon
    );

    // FILE ACTIONS
    openFolderAction =
    toolBar->addAction(
        QIcon("icons/open_folder.png"),
        "Open Folder"
    );
    newAction =
        toolBar->addAction(
            QIcon("icons/new.png"),
            "New"
        );

    openAction =
        toolBar->addAction(
            QIcon("icons/open_file.png"),
            "Open"
        );

    saveAction =
        toolBar->addAction(
            QIcon("icons/save.png"),
            "Save"
        );

    toolBar->addSeparator();

    copyAction =
        toolBar->addAction(
            QIcon("icons/copy.png"),
            "Copy"
        );

    cutAction =
        toolBar->addAction(
            QIcon("icons/cut.png"),
            "Cut"
        );

    pasteAction =
        toolBar->addAction(
            QIcon("icons/paste.png"),
            "Paste"
        );

    toolBar->addSeparator();

    exitAction =
        toolBar->addAction(
            QIcon("icons/exit.png"),
            "Exit"
        );
    forwardAction =
    viewMenu->addAction(
        QIcon("icons/forward.png"),
        "Next"  
    );
   backAction =
    viewMenu->addAction(
        QIcon("icons/backward.png"),
        "Previous"
    );
    // FORMAT TOOLBAR
    QToolBar *formatToolBar =
        addToolBar("Format Toolbar");

    boldAction =
        formatToolBar->addAction(
            QIcon("icons/bold.png"),
            ""
        );
    boldAction->setCheckable(true);

    italicAction =
        formatToolBar->addAction(
            QIcon("icons/italic.png"),
            ""
        );
    italicAction->setCheckable(true);

    underlineAction =
        formatToolBar->addAction(
            QIcon("icons/underline.png"),
            ""
        );
    underlineAction->setCheckable(true);

    
    formatToolBar->addSeparator();
    alignLeftAction =
    formatToolBar->addAction(
        QIcon("icons/align-left.png"),
        ""
    );

alignCenterAction =
    formatToolBar->addAction(
        QIcon("icons/center.png"),
        ""
    );

alignRightAction =
    formatToolBar->addAction(
        QIcon("icons/align-right.png"),
        ""
    );

justifyAction =
    formatToolBar->addAction(
        QIcon("icons/justify.png"),
        ""
    );
findAction =
    editMenu->addAction(
        QIcon("icons/find.png"),
        "Find"
    );

replaceAction =
    editMenu->addAction(
        QIcon("icons/replace.png"),
        "Replace"
    );
    //Shortcuts
    findAction->setShortcut(
    QKeySequence("Ctrl+F")
    );
    replaceAction->setShortcut(
    QKeySequence("Ctrl+R")
    );
    backAction->setShortcut(
    QKeySequence("Alt+Left")
    );
    forwardAction->setShortcut(
    QKeySequence("Alt+Right")
    );
    saveAction->setShortcut(
        QKeySequence("Ctrl+S")
    );
    openFolderAction->setShortcut(
        QKeySequence("Ctrl+O")
    );
    // Menus
    fileMenu->addAction(newAction);
    fileMenu->addAction(openAction);
    fileMenu->addAction(saveAction);
    fileMenu->addAction(openFolderAction);
    fileMenu->addSeparator();

    fileMenu->addAction(exitAction);

    editMenu->addAction(copyAction);
    editMenu->addAction(cutAction);
    editMenu->addAction(pasteAction);

    formatMenu->addAction(boldAction);
    formatMenu->addAction(italicAction);
    formatMenu->addAction(underlineAction);
    // ->addAction(backAction);
    // viewMenu->addAction(forwardAction);
    // Font Controls
    formatToolBar->addSeparator();

    QLabel *fontLabel =
        new QLabel("Font:");

    formatToolBar->addWidget(fontLabel);

    fontBox = new QFontComboBox();
    fontBox->setFixedWidth(180);

    formatToolBar->addWidget(fontBox);

    QLabel *sizeLabel =
        new QLabel("Size:");

    formatToolBar->addWidget(sizeLabel);

    sizeBox = new QComboBox();

    sizeBox->setFixedWidth(60);

    sizeBox->addItems({
        "8",
        "10",
        "12",
        "14",
        "16",
        "18",
        "20",
        "24",
        "28",
        "32"
    });

    sizeBox->setCurrentText("14");

    formatToolBar->addWidget(sizeBox);

    formatToolBar->setMovable(false);
    formatToolBar->setContentsMargins(
        5, 5, 5, 5
    );

    // Setup all  connections
    setupConnections(this);
}