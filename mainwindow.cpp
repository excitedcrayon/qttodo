#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QString>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // add business logic here from TaskManager
    ui->taskTableWidget->setColumnCount(4);
    ui->taskTableWidget->setHorizontalHeaderLabels({"ID", "Name", "Description","Completed"});
    ui->taskTableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->taskTableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->taskTableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // connect UI button add new Task
    connect(ui->taskAddButton, &QPushButton::clicked, this, [this](){
        // get task name
        std::string name = ui->taskNameLine->text().toStdString();
        // get task description
        std::string description = ui->taskDescLine->text().toStdString();

        // add to list
        taskManager.addTaskToList(name, description);

        updateTaskTable();

        // clear input field
        ui->taskNameLine->clear();
        ui->taskDescLine->clear();
    });

    // connect UI button delete Task
    connect(ui->taskDeleteButton, &QPushButton::clicked, this, [this](){
        bool ok;

        QString getId = QInputDialog::getText(
            this, // parent widget
            "Enter Id of Task", // dialog title
            "Id", // label
            QLineEdit::Normal, // echo mode, (Password for hidden text)
            "", // default blank text
            &ok // track whether ok is clicked
        );

        if ( ok && !getId.isEmpty() ) {

            bool isNumber;
            int id = getId.toInt(&isNumber);

            if (isNumber) {
                // std::cout << "Id of task to delete is: " << id << std::endl;
                taskManager.deleteTaskInList(id); // remove element from vector
                updateTaskTable(); // update table
            } else {
                // Optional: Warn the user they didn't enter a valid number
                QMessageBox::warning(this, "Invalid Input", "Please enter a numeric Task ID.");
            }

        }

    });

    connect(ui->taskTableWidget, &QTableWidget::clicked, this, [this](const QModelIndex& index){
        if ( !index.isValid() ) return;

        // Show confirmation popup
        QMessageBox::StandardButton reply = QMessageBox::question(
            this,
            "Update Task",
            "Are you sure the task is complete?",
            QMessageBox::Yes | QMessageBox::No
        );

        int clickedRow = index.row();
        int idSibling = index.siblingAtColumn(0).data().toInt();
        std::string nameSibling = index.siblingAtColumn(1).data().toString().toStdString();
        std::string descSibling = index.siblingAtColumn(2).data().toString().toStdString();
        std::string completeSibling = index.siblingAtColumn(3).data().toString().toStdString();

        /** -- debug statement
        std::cout << "Clicked Row: " << clickedRow << std::endl;
        std::cout << "Sibling Id At Row: " << clickedRow << " is :" << idSibling << std::endl;
        std::cout << "Sibling Name At Row: " << clickedRow << " is :" << nameSibling << std::endl;
        std::cout << "Sibling Desc At Row: " << clickedRow << " is :" << descSibling << std::endl;
        std::cout << "Sibling Complete At Row: " << clickedRow << " is :" << completeSibling << std::endl;
        **/

        // update table widgets
        if ( reply != QMessageBox::Yes ){
            // stop update or update the value back to "No" if it was previously "Yes"
            ui->taskTableWidget->item(clickedRow, 3)->setText("No");
            // update task as complete in vector
            taskManager.updateTaskInList(idSibling, "No");
            return;
        } else {
            ui->taskTableWidget->item(clickedRow, 3)->setText("Yes");
            // update task as complete in vector
            taskManager.updateTaskInList(idSibling, "Yes");
        }

    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::updateTaskTable(){

    ui->taskTableWidget->setRowCount(0);

    for(const Task& task : taskManager.getTasks()) {

        int row = ui->taskTableWidget->rowCount();
        ui->taskTableWidget->insertRow(row);

        ui->taskTableWidget->setItem(row, 0, new QTableWidgetItem(QString::number(task.id)));
        ui->taskTableWidget->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(task.name)));
        ui->taskTableWidget->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(task.description)));
        ui->taskTableWidget->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(task.complete)));
    }
}