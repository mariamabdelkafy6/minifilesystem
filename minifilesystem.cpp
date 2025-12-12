#include <QApplication>
#include <QWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QIntValidator>
#include <QGroupBox>
#include <QDesktopServices>
#include <QUrl>
#include <QString>
#include "MiniFileSystem.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Mini File System - Real Files");
    window.resize(650, 550);

    MiniFileSystem mfs;

    QMessageBox::information(&window, "File System Path",
                             QString("Files will be stored in:\n%1").arg(QString::fromStdString(mfs.getBasePath())));

    QGroupBox *inputGroup = new QGroupBox("File Information");
    QVBoxLayout *inputLayout = new QVBoxLayout();

    QLineEdit *nameInput = new QLineEdit();
    nameInput->setPlaceholderText("Enter file name (e.g. myfile.txt)");
    nameInput->setMaxLength(255);

    QLineEdit *sizeInput = new QLineEdit();
    sizeInput->setPlaceholderText("Enter file size in bytes");
    sizeInput->setValidator(new QIntValidator(1, INT_MAX, &window));

    inputLayout->addWidget(new QLabel("📄 File Name:"));
    inputLayout->addWidget(nameInput);
    inputLayout->addWidget(new QLabel("📏 File Size (bytes):"));
    inputLayout->addWidget(sizeInput);
    inputGroup->setLayout(inputLayout);

    QGroupBox *btnGroup = new QGroupBox("Actions");
    QVBoxLayout *btnLayout = new QVBoxLayout();

    QHBoxLayout *row1 = new QHBoxLayout();
    QPushButton *createBtn = new QPushButton("➕ Create File");
    QPushButton *displayBtn = new QPushButton("📋 Display Files");
    QPushButton *refreshBtn = new QPushButton("🔄 Refresh");
    row1->addWidget(createBtn);
    row1->addWidget(displayBtn);
    row1->addWidget(refreshBtn);

    QHBoxLayout *row2 = new QHBoxLayout();
    QPushButton *searchBtn = new QPushButton("🔍 Search File");
    QPushButton *openBtn = new QPushButton("📖 Open File");
    QPushButton *deleteBtn = new QPushButton("🗑️ Delete File");
    row2->addWidget(searchBtn);
    row2->addWidget(openBtn);
    row2->addWidget(deleteBtn);

    QHBoxLayout *row3 = new QHBoxLayout();
    QPushButton *totalBtn = new QPushButton("💾 Total Size");
    QPushButton *openFolderBtn = new QPushButton("📁 Open Folder");
    QPushButton *clearBtn = new QPushButton("🧹 Clear Output");
    row3->addWidget(totalBtn);
    row3->addWidget(openFolderBtn);
    row3->addWidget(clearBtn);

    btnLayout->addLayout(row1);
    btnLayout->addLayout(row2);
    btnLayout->addLayout(row3);
    btnGroup->setLayout(btnLayout);

    QGroupBox *outputGroup = new QGroupBox("Output");
    QVBoxLayout *outputLayout = new QVBoxLayout();

    QTextEdit *output = new QTextEdit();
    output->setReadOnly(true);
    output->setPlaceholderText("Output will appear here...");

    outputLayout->addWidget(output);
    outputGroup->setLayout(outputLayout);

    QVBoxLayout *mainLayout = new QVBoxLayout();
    mainLayout->addWidget(inputGroup);
    mainLayout->addWidget(btnGroup);
    mainLayout->addWidget(outputGroup, 1);

    window.setLayout(mainLayout);

    auto print = [output](QString text, QString color = "black") {
        output->setTextColor(QColor(color));
        output->append(text);
        output->setTextColor(QColor("black"));


        QTextCursor cursor = output->textCursor();
        cursor.movePosition(QTextCursor::End);
        output->setTextCursor(cursor);
    };

    auto validate = [nameInput, sizeInput, &window](bool needSize = true) -> bool {
        if (nameInput->text().trimmed().isEmpty()) {
            QMessageBox::warning(&window, "Input Error", "⚠️ Please enter a file name!");
            nameInput->setFocus();
            return false;
        }

        if (needSize && sizeInput->text().trimmed().isEmpty()) {
            QMessageBox::warning(&window, "Input Error", "⚠️ Please enter a file size!");
            sizeInput->setFocus();
            return false;
        }

        return true;
    };


    QObject::connect(createBtn, &QPushButton::clicked, [&]() {
        if (!validate(true)) return;

        string name = nameInput->text().trimmed().toStdString();
        int size = sizeInput->text().toInt();

        if (size <= 0) {
            QMessageBox::warning(&window, "Invalid Size", "⚠️ Size must be greater than 0!");
            return;
        }

        string result = mfs.createFile(name, size);
        print(QString::fromStdString(result),
              result.find("successfully") != string::npos ? "green" : "red");

        if (result.find("successfully") != string::npos) {
            nameInput->clear();
            sizeInput->clear();
            nameInput->setFocus();
        }
    });

    QObject::connect(displayBtn, &QPushButton::clicked, [&]() {
        string result = mfs.displayFiles();
        print(QString::fromStdString(result), "blue");
    });

    QObject::connect(refreshBtn, &QPushButton::clicked, [&]() {
        string result = mfs.displayFiles();
        print("🔄 Refreshed!", "darkCyan");
        print(QString::fromStdString(result), "blue");
    });

    QObject::connect(searchBtn, &QPushButton::clicked, [&]() {
        if (!validate(false)) return;

        string name = nameInput->text().trimmed().toStdString();
        string result = mfs.searchFile(name);
        print(QString::fromStdString(result),
              result.find("not found") != string::npos ? "red" : "green");
    });

    QObject::connect(openBtn, &QPushButton::clicked, [&]() {
        if (!validate(false)) return;

        string name = nameInput->text().trimmed().toStdString();
        string result = mfs.openFile(name);
        print(QString::fromStdString(result),
              result.find("not found") != string::npos ? "red" : "darkGreen");
    });

    QObject::connect(deleteBtn, &QPushButton::clicked, [&]() {
        if (!validate(false)) return;

        string name = nameInput->text().trimmed().toStdString();

        QMessageBox::StandardButton reply = QMessageBox::question(
            &window, "Confirm Deletion",
            QString("⚠️ Are you sure you want to delete '%1'?\n\nThis will permanently delete the file from disk!")
                .arg(QString::fromStdString(name)),
            QMessageBox::Yes | QMessageBox::No
            );

        if (reply == QMessageBox::Yes) {
            string result = mfs.deleteFile(name);
            print(QString::fromStdString(result),
                  result.find("successfully") != string::npos ? "green" : "red");

            if (result.find("successfully") != string::npos) {
                nameInput->clear();
                nameInput->setFocus();
            }
        }
    });

    QObject::connect(totalBtn, &QPushButton::clicked, [&]() {
        string result = mfs.getTotalSize();
        print(QString::fromStdString(result), "darkBlue");
    });

    QObject::connect(openFolderBtn, &QPushButton::clicked, [&]() {
        QString path = QString::fromStdString(mfs.getBasePath());
        QDesktopServices::openUrl(QUrl::fromLocalFile(path));
        print("📁 Opening folder: " + path, "darkCyan");
    });

    QObject::connect(clearBtn, &QPushButton::clicked, [output]() {
        output->clear();
    });

    QObject::connect(nameInput, &QLineEdit::returnPressed, createBtn, &QPushButton::click);
    QObject::connect(sizeInput, &QLineEdit::returnPressed, createBtn, &QPushButton::click);

    window.show();

    print("🚀 Mini File System Started!", "darkGreen");
    print(QString::fromStdString(mfs.displayFiles()), "blue");

    return app.exec();
}
