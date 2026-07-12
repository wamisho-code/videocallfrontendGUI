#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QStackedWidget* pages=ui->stackedWidget;
    pages->setCurrentIndex(0);
    manager = new QNetworkAccessManager(this);
    request.setUrl(QUrl("http://127.0.0.1:8000/api/save-person"));
    request.setHeader(
        QNetworkRequest::ContentTypeHeader,
        "application/json");
    connect(manager, &QNetworkAccessManager::finished, this, &MainWindow::handleNetworkReply);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    QString username=ui->username->text();
    QString email=ui->email->text();
    QString password=ui->password->text();
    if(!username.isEmpty() && !email.isEmpty() && !password.isEmpty() && email.contains("@")){
        QJsonObject json;

        json["userName"] = username;
        json["email"] = email;
        json["password"]=password;

        QByteArray data = QJsonDocument(json).toJson();
        request.setUrl(QUrl(baseUrl+"/register"));
        manager->post(request, data);
    }
}


void MainWindow::on_pushButton_2_clicked()
{
    QString username=ui->username->text();
    QString email=ui->email->text();
    QString password=ui->password->text();
    if(!username.isEmpty() && !email.isEmpty() && !password.isEmpty() && email.contains("@")){
        QJsonObject json;

        json["userName"] = username;
        json["email"] = email;
        json["password"]=password;

        QByteArray data = QJsonDocument(json).toJson();
        qDebug() << data;
        request.setUrl(QUrl(baseUrl+"/login"));
        manager->post(request, data);
    }
}

void MainWindow::handleNetworkReply(QNetworkReply *reply)
{
    // Always schedule the reply object for safe memory deletion
    reply->deleteLater();

    // Check if a network error occurred (e.g., Server Offline, Timeout)
    if (reply->error() != QNetworkReply::NoError) {
        qDebug() << "Network Error:" << reply->errorString();
        // If your Spring backend throws an error, read its global @ExceptionHandler message:
        qDebug() << "Server Error Payload:" << reply->readAll();
        return;
    }

    // Read the incoming server response body
    QByteArray responseData = reply->readAll();
    QUrl requestUrl = reply->url();

    // Handle REGISTER response (Backend returns plain String text)
    if (requestUrl.path().endsWith("/register")) {
        QString message = QString::fromUtf8(responseData);
        qDebug() << "Registration Response text:" << message;
        if(message=="User registered successfully")
            ui->stackedWidget->setCurrentIndex(1);
        // Example: ui->statusLabel->setText(message);
    }

    // Handle LOGIN response (Backend returns a User JSON Object)
    else if (requestUrl.path().endsWith("/login")) {
        QJsonDocument jsonDoc = QJsonDocument::fromJson(responseData);
        if (!jsonDoc.isNull() && jsonDoc.isObject()) {
            QJsonObject userObject = jsonDoc.object();

            // Extract fields returned by your Spring Boot User object
            QString username = userObject["userName"].toString();
            QString email = userObject["email"].toString();

            qDebug() << "Successfully logged in user:" << username << "with email:" << email;

            // Trigger your navigation logic here (e.g., swap to home page on QStackedWidget)
            // ui->stackedWidget->setCurrentIndex(1);
        } else {
            qDebug() << "Login response was not valid JSON data.";
        }
    }
}
