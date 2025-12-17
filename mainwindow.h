#ifndef PHONEBOOK_MAINWINDOW_H
#define PHONEBOOK_MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QJsonArray>
#include <QLineEdit>
#include <QFile>
#include <QJsonObject>
#include <QPushButton>


class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = 0);
private slots:
    void on_add_button_clicked();
    void on_edit_button_clicked(int row);
    void on_del_button_clicked(int row);
    void on_search_button_clicked();
    void on_reset_button_clicked();
private:
    void saveToJson();
    void loadFromJson();
    void setupUI();
    void loadDefaultData();
    void updateTable();
    void addDeleteButton(int row);
    void addEditButton(int row);
    void autoSave();

    QTableWidget *table;
    QLineEdit *number_edit;
    QLineEdit *name_edit;
    QLineEdit *email_edit;
    QLineEdit *birthday_edit;
    QLineEdit *search_edit;

    struct Contact {
        int id;
        QString number;
        QString full_name;
        QString email;
        QDate birthday;
        QDate added_date;

        Contact(const QString &number, const QString &name, const QString &email, const QDate &birthday) {
            this->number = number;
            this->full_name = name;
            this->email = email;
            this->birthday = birthday;
            this->added_date = QDate::currentDate();
        }

        QJsonObject toJson() const {
            QJsonObject obj;
            obj["id"] = id;
            obj["number"] = number;
            obj["full_name"] = full_name;
            obj["email"] = email;
            obj["birthday"] = birthday.toString("dd.MM.yyyy");
            obj["added_date"] = added_date.toString("dd.MM.yyyy");
            return obj;
        }

        static Contact fromJson(const QJsonObject &json) {
            Contact contact(
                json["number"].toString(),
                json["full_name"].toString(),
                json["email"].toString(),
                QDate::fromString(json["birthday"].toString(), "dd.MM.yyyy")
            );
            contact.id = json["id"].toInt();
            contact.added_date = QDate::fromString(json["added_date"].toString(), "dd.MM.yyyy");
            return contact;
        }
    };
    QVector<Contact> contacts;
    QVector<Contact> default_contacts;

};


#endif //PHONEBOOK_MAINWINDOW_H