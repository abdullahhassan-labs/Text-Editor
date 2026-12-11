#include "connections.h"
#include "mainwindow.h"
#include <QObject>
#include <QAction>
#include <QWidget>
#include <QTextEdit>
#include <QInputDialog>
#include <QMessageBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QFileSystemModel>
#include <QTreeView>
#include <QModelIndex>
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>
#include <QTextCharFormat>
#include <QTextCursor>
#include <QFont>
#include <QDir>
#include <QFileInfoList>
#include <QTreeWidgetItem>
#include <QDockWidget>
#include <QTreeWidget>
#include <QTextDocument>

void setupConnections(MainWindow *window)
{
    // New
    QObject::connect(window->newAction,
                     &QAction::triggered,
                     window->textEdit,
                     &QTextEdit::clear);

    // Copy
    QObject::connect(window->copyAction,
                     &QAction::triggered,
                     window->textEdit,
                     &QTextEdit::copy);

    // Cut
    QObject::connect(window->cutAction,
                     &QAction::triggered,
                     window->textEdit,
                     &QTextEdit::cut);

    // Paste
    QObject::connect(window->pasteAction,
                     &QAction::triggered,
                     window->textEdit,
                     &QTextEdit::paste);

    // Exit
    QObject::connect(window->exitAction,
                     &QAction::triggered,
                     window,
                     &QWidget::close);

    // Save
    QObject::connect(window->saveAction,
                 &QAction::triggered,
                 window,
                 [window]()
{
    QString fileName =
        window->currentFilePath;

    if(fileName.isEmpty())
    {
        fileName =
            QFileDialog::getSaveFileName(
                window,
                "Save File",
                "",
                "Text Editor Documents (*.ted)"
            );

        if(fileName.isEmpty())
            return;

        if(!fileName.endsWith(".ted"))
        {
            fileName += ".ted";
        }

        window->currentFilePath =
            fileName;
    }

    QFile file(fileName);

    if(file.open(QIODevice::WriteOnly))
    {
        QTextStream out(&file);

        out << window->textEdit->toHtml();

        file.close();
    }
});

    // Open
    QObject::connect(window->openAction,
                 &QAction::triggered,
                 window,
                 [window]()
{
    QString fileName =
        QFileDialog::getOpenFileName(
            window,
            "Open File",
            "",
            "Text Editor Documents (*.ted)"
        );
    if(fileName.isEmpty())
        return;
        //Stack
        if(!window->currentFilePath.isEmpty())
{
    window->backStack.push(
        window->currentFilePath
    );
}

while(!window->forwardStack.empty())
{
    window->forwardStack.pop();
}
    window->currentFilePath = fileName;
    QFile file(fileName);

    if(file.open(QIODevice::ReadOnly))
    {
        QTextStream in(&file);

        QString content = in.readAll();

        window->textEdit->setHtml(content);

        file.close();
    }
});

    // Font family
    QObject::connect(window->fontBox,
                     &QFontComboBox::currentFontChanged,
                     window,
                     [window](const QFont &font)
    {
        QTextCharFormat format;

        format.setFontFamilies(
            {font.family()}
        );

        QTextCursor cursor =
            window->textEdit->textCursor();

        cursor.mergeCharFormat(format);

        window->textEdit
            ->mergeCurrentCharFormat(format);
    });

    // Font size
    QObject::connect(window->sizeBox,
                     &QComboBox::currentTextChanged,
                     window,
                     [window](const QString &size)
    {
        QTextCharFormat format;

        format.setFontPointSize(
            size.toDouble()
        );

        QTextCursor cursor =
            window->textEdit->textCursor();

        cursor.mergeCharFormat(format);

        window->textEdit
            ->mergeCurrentCharFormat(format);
    });

    // Word counter
    QObject::connect(window->textEdit,
                     &QTextEdit::textChanged,
                     window,
                     [window]()
    {
        QString text =
            window->textEdit->toPlainText();

        int words =
            text.split(
                QRegularExpression("\\s+"),
                Qt::SkipEmptyParts
            ).count();

        int chars = text.length();

        window->wordLabel->setText(
            QString(
                "Words: %1 | Characters: %2"
            )
            .arg(words)
            .arg(chars)
        );
    });

    // Bold
    QObject::connect(window->boldAction,
                     &QAction::toggled,
                     window,
                     [window](bool checked)
    {
        QTextCharFormat format;

        format.setFontWeight(
            checked
            ? QFont::Bold
            : QFont::Normal
        );

        QTextCursor cursor =
            window->textEdit->textCursor();

        cursor.mergeCharFormat(format);

        window->textEdit
            ->mergeCurrentCharFormat(format);
    });

    // Italic
    QObject::connect(window->italicAction,
                     &QAction::toggled,
                     window,
                     [window](bool checked)
    {
        QTextCharFormat format;

        format.setFontItalic(checked);

        QTextCursor cursor =
            window->textEdit->textCursor();

        cursor.mergeCharFormat(format);

        window->textEdit
            ->mergeCurrentCharFormat(format);
    });

    // Underline
    QObject::connect(window->underlineAction,
                     &QAction::toggled,
                     window,
                     [window](bool checked)
    {
        QTextCharFormat format;

        format.setFontUnderline(checked);

        QTextCursor cursor =
            window->textEdit->textCursor();

        cursor.mergeCharFormat(format);

        window->textEdit
            ->mergeCurrentCharFormat(format);
    });
//open folder
 QObject::connect(
    window->openFolderAction,
    &QAction::triggered,
    window,
    [window]()
    {
        QString folder =
            QFileDialog::getExistingDirectory(
                window,
                "Open Folder"
            );

        if(folder.isEmpty())
            return;

        QModelIndex index =
            window->fileModel->setRootPath(folder);

        window->fileTree->setRootIndex(index);
    }
);
//file view in explorer
QObject::connect(
    window->fileTree,
    &QTreeView::doubleClicked,
    window,
    [window](const QModelIndex &index)
    {
        QString path =
            window->fileModel->filePath(index);

        QFileInfo info(path);

        if(info.isDir())
            return;

        QFile file(path);

       if(file.open(QIODevice::ReadOnly))
{
    // Push current file to Back history
    if(!window->currentFilePath.isEmpty())
    {
        window->backStack.push(
            window->currentFilePath
        );
    }

    // New file opened -> clear Forward history
    while(!window->forwardStack.empty())
    {
        window->forwardStack.pop();
    }

    QTextStream in(&file);

    window->textEdit->setHtml(
        in.readAll()
    );

    window->currentFilePath = path;

    file.close();
}
    }
);
//right align
QObject::connect(
    window->alignRightAction,
    &QAction::triggered,
    window,
    [window]()
{
    window->textEdit->setAlignment(
        Qt::AlignRight
    );
});
//left align
QObject::connect(
    window->alignLeftAction,
    &QAction::triggered,
    window,
    [window]()
{
    window->textEdit->setAlignment(
        Qt::AlignLeft
    );
});
//Align centre
QObject::connect(
    window->alignCenterAction,
    &QAction::triggered,
    window,
    [window]()
{
    window->textEdit->setAlignment(
        Qt::AlignCenter
    );
});
//justify
QObject::connect(
    window->justifyAction,
    &QAction::triggered,
    window,
    [window]()
{
    window->textEdit->setAlignment(
        Qt::AlignJustify
    );
});
//Back Action
QObject::connect(
    window->backAction,
    &QAction::triggered,
    window,
    [window]()
{
    if(window->backStack.empty())
        return;

    window->forwardStack.push(
        window->currentFilePath
    );

    QString previousFile =
        window->backStack.top();

    window->backStack.pop();

    QFile file(previousFile);

    if(file.open(QIODevice::ReadOnly))
    {
        QTextStream in(&file);

        QString content =
            in.readAll();

        if(previousFile.endsWith(".ted"))
        {
            window->textEdit->setHtml(content);
        }
        else
        {
            window->textEdit->setPlainText(content);
        }

        window->currentFilePath =
            previousFile;

        file.close();
    }
});
//Forward action
QObject::connect(
    window->forwardAction,
    &QAction::triggered,
    window,
    [window]()
{
    if(window->forwardStack.empty())
        return;

    window->backStack.push(
        window->currentFilePath
    );

    QString nextFile =
        window->forwardStack.top();

    window->forwardStack.pop();

    QFile file(nextFile);

    if(file.open(QIODevice::ReadOnly))
    {
        QTextStream in(&file);

        QString content =
            in.readAll();

        if(nextFile.endsWith(".ted"))
        {
            window->textEdit->setHtml(content);
        }
        else
        {
            window->textEdit->setPlainText(content);
        }

        window->currentFilePath =
            nextFile;

        file.close();
    }
});
//find function
QObject::connect(
    window->findAction,
    &QAction::triggered,
    window,
    [window]()
{
    bool ok;

    QString searchText =
        QInputDialog::getText(
            window,
            "Find",
            "Find:",
            QLineEdit::Normal,
            "",
            &ok
        );

    if(!ok || searchText.isEmpty())
        return;

    if(!window->textEdit->find(searchText))
    {
        // Restart from beginning
        QTextCursor cursor =
            window->textEdit->textCursor();

        cursor.movePosition(
            QTextCursor::Start
        );

        window->textEdit->setTextCursor(
            cursor
        );

        if(!window->textEdit->find(searchText))
        {
            QMessageBox::information(
                window,
                "Find",
                "Text not found."
            );
        }
    }
});
//Replace Function
QObject::connect(
    window->replaceAction,
    &QAction::triggered,
    window,
    [window]()
{
    bool ok;

    QString findText =
        QInputDialog::getText(
            window,
            "Replace",
            "Find:",
            QLineEdit::Normal,
            "",
            &ok
        );

    if(!ok || findText.isEmpty())
        return;

    QString replaceText =
        QInputDialog::getText(
            window,
            "Replace",
            "Replace With:",
            QLineEdit::Normal,
            "",
            &ok
        );

    if(!ok)
        return;

    QTextDocument *doc =
    window->textEdit->document();

    QTextCursor cursor(doc);

    while(!(cursor =
            doc->find(
                findText,
                cursor
            )).isNull())
    {
        cursor.insertText(
            replaceText
        );
    }
    });
}