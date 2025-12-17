#include "mainwindow.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QDate>
#include <QMessageBox>
#include <QGroupBox>
#include <QFormLayout>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)  {
    setupUI();
    loadFromJson();
    if (contacts.isEmpty()) {
        loadDefaultData();
    }
    updateTable();

    setWindowTitle("Телефонная книга");
    resize(1150, 600);
}

void MainWindow::saveToJson() {
    QJsonArray jsonArray;
    for (const Contact &contact : contacts) {
        jsonArray.append(contact.toJson());
    }

    QJsonDocument doc(jsonArray);
    QFile file("phonebook.json");
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
    }
}

void MainWindow::loadFromJson() {
    QFile file("phonebook.json");
    if (!file.exists()) return;

    if (file.open(QIODevice::ReadOnly)) {
        QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        QJsonArray jsonArray = doc.array();

        contacts.clear();
        for (const QJsonValue &value : jsonArray) {
            contacts.append(Contact::fromJson(value.toObject()));
        }
        file.close();
    }
}

void MainWindow::autoSave() {
    saveToJson();
}

void MainWindow::setupUI() {
    QWidget *mainWidget = new QWidget();
    setCentralWidget(mainWidget);

    QVBoxLayout *layout = new QVBoxLayout(mainWidget);
    table = new QTableWidget(mainWidget);
    table->setColumnCount(8);
    table->setHorizontalHeaderLabels(
        {"№",
            "Номер телефона",
            "ФИО",
            "E-mail",
            "День рождения",
            "Дата внесения данных",
            "Редактировать",
            "Удалить"
        });

    table->setSortingEnabled(true);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);

    //============== Add panel =================

    QHBoxLayout *inputLayout = new QHBoxLayout();

    number_edit = new QLineEdit(mainWidget);
    number_edit->setPlaceholderText("Номер телефона");

    name_edit = new QLineEdit(mainWidget);
    name_edit->setPlaceholderText("ФИО");

    email_edit = new QLineEdit(mainWidget);
    email_edit->setPlaceholderText("E-mail");

    birthday_edit = new QLineEdit(mainWidget);
    birthday_edit->setPlaceholderText("01.01.2000");

    QPushButton *add_button = new QPushButton("Добавить", mainWidget);

    inputLayout->addWidget(number_edit);
    inputLayout->addWidget(name_edit);
    inputLayout->addWidget(email_edit);
    inputLayout->addWidget(birthday_edit);
    inputLayout->addWidget(add_button);

    // =============== Search panel =================

    QHBoxLayout *searchLayout = new QHBoxLayout();

    search_edit = new QLineEdit(mainWidget);
    search_edit->setPlaceholderText("Поиск по всем полям...");

    QPushButton *search_button = new QPushButton("Найти", mainWidget);
    QPushButton *reset_button = new QPushButton("Сбросить", mainWidget);

    searchLayout->addWidget(search_edit);
    searchLayout->addWidget(search_button);
    searchLayout->addWidget(reset_button);

    layout->addLayout(searchLayout);
    layout->addWidget(table);
    layout->addLayout(inputLayout);

    connect(add_button, &QPushButton::clicked, this, &MainWindow::on_add_button_clicked);
    connect(search_button, &QPushButton::clicked, this, &MainWindow::on_search_button_clicked);
    connect(reset_button, &QPushButton::clicked, this, &MainWindow::on_reset_button_clicked);
}


void MainWindow::loadDefaultData() {
    default_contacts.clear();

    QStringList numbers = {
        "+79138578277", "+79135005050", "+79993024070", "+79137622071", "+79232112210",
        "+79138233277", "+79136572830", "+79990109990", "+79567623441", "+79133456212"
    };

    QStringList names = {
        "Мазур Михаил Сергеевич", "Крылов Глеб Денисович", "Осинина Елена Владиславовна",
        "Пикулин Дмитрий Евгеньевич", "Юрьев Артем Александрович", "Лукашев Кирилл Романович",
        "Брусьянина Дарья Викторовна", "Храброва Софья Дмитриевна", "Антонов Артем Максимович",
        "Вытнов Дмитрий Александрович"
    };

    QStringList emails = {
        "mazur@mail.com", "kryov@mail.com", "osinina@mail.com", "pikulin@mail.com",
        "yuriev@mail.com", "lukashev@mail.com", "brusyanina@mail.com", "hrabrova@mail.com",
        "antonov@mail.com", "vitnov@mail.com"
    };

    QList<QDate > birthdays = {
        QDate(2005, 6, 17), QDate(2005, 10, 17), QDate(2005, 7, 7), QDate(2005, 2, 18),
        QDate(2005, 7, 12), QDate(2005, 2, 22), QDate(2005, 7, 24), QDate(2005, 9, 1),
        QDate(2005, 8, 8), QDate(2005, 3, 15),
    };

    for (int i = 0; i < numbers.size(); i++) {
        Contact contact(numbers[i], names[i], emails[i], birthdays[i]);
        contact.id = i + 1;
        default_contacts.append(contact);
    }
    contacts = default_contacts;
}

void MainWindow::updateTable() {
    table->setRowCount(contacts.size());
    for (int i = 0; i < contacts.size(); i++) {
        const Contact &contact = contacts[i];

        table->setItem(i, 0, new QTableWidgetItem(QString::number(contact.id)));
        table->setItem(i, 1, new QTableWidgetItem(contact.number));
        table->setItem(i, 2, new QTableWidgetItem(contact.full_name));
        table->setItem(i, 3, new QTableWidgetItem(contact.email));
        table->setItem(i, 4, new QTableWidgetItem(contact.birthday.toString("dd.MM.yyyy")));
        table->setItem(i, 5, new QTableWidgetItem(contact.added_date.toString("dd.MM.yyyy")));
        addEditButton(i);
        addDeleteButton(i);
    }
}

void MainWindow::addDeleteButton(int row) {
    QWidget *widget = new QWidget();
    QHBoxLayout *layout = new QHBoxLayout(widget);
    layout->setContentsMargins(5, 2, 5, 2);

    QPushButton *delete_button = new QPushButton("Удалить", widget);

    delete_button->setProperty("row", row);

    connect(delete_button, &QPushButton::clicked, [this, row]() {
        this->on_del_button_clicked(row);
    });

    layout->addWidget(delete_button);
    layout->setAlignment(Qt::AlignCenter);

    table->setCellWidget(row, 7, widget);
}

void MainWindow::addEditButton(int row) {
    QWidget *widget = new QWidget();
    QHBoxLayout *layout = new QHBoxLayout(widget);
    layout->setContentsMargins(5, 2, 5, 2);

    QPushButton *edit_button = new QPushButton("Редактировать", widget);

    edit_button->setToolTip("Редактировать строку");

    edit_button->setProperty("row", row);

    connect(edit_button, &QPushButton::clicked, [this, row]() {
        QDialog dialog(this);
        dialog.setWindowTitle("Редактирование контакта");
        dialog.setFixedSize(400, 250);

        QVBoxLayout *mainLayout = new QVBoxLayout(&dialog);

        Contact &contact = contacts[row];

        QGroupBox *groupBox = new QGroupBox("Редактировать контакт", &dialog);
        QFormLayout *formLayout = new QFormLayout(groupBox);

        // Поля для редактирования
        QLineEdit *numberEdit = new QLineEdit(contact.number, &dialog);
        QLineEdit *nameEdit = new QLineEdit(contact.full_name, &dialog);
        QLineEdit *emailEdit = new QLineEdit(contact.email, &dialog);
        QLineEdit *birthdayEdit = new QLineEdit(contact.birthday.toString("dd.MM.yyyy"), &dialog);

        formLayout->addRow("Номер телефона:", numberEdit);
        formLayout->addRow("ФИО:", nameEdit);
        formLayout->addRow("E-mail:", emailEdit);
        formLayout->addRow("День рождения:", birthdayEdit);

        groupBox->setLayout(formLayout);
        mainLayout->addWidget(groupBox);

        QDialogButtonBox *buttonBox = new QDialogButtonBox(
            QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);

        mainLayout->addWidget(buttonBox);

        connect(buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        connect(buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

        // Показываем диалог
        if (dialog.exec() == QDialog::Accepted) {
            // Проверяем данные
            QString birthdayStr = birthdayEdit->text().trimmed();
            QDate newDate = QDate::fromString(birthdayStr, "dd.MM.yyyy");
            if (!newDate.isValid()) {
                QMessageBox::warning(this, "Ошибка", "Некорректная дата рождения!");
                return;
            }

            // Обновляем контакт
            contact.number = numberEdit->text().trimmed();
            contact.full_name = nameEdit->text().trimmed();
            contact.email = emailEdit->text().trimmed();
            contact.birthday = newDate;

            // Обновляем таблицу
            table->item(row, 1)->setText(contact.number);
            table->item(row, 2)->setText(contact.full_name);
            table->item(row, 3)->setText(contact.email);
            table->item(row, 4)->setText(contact.birthday.toString("dd.MM.yyyy"));

            saveToJson(); // Сохраняем изменения

            QMessageBox::information(this, "Успех", "Контакт обновлен");
        }
    });

    layout->addWidget(edit_button);
    layout->setAlignment(Qt::AlignCenter);
    table->setCellWidget(row, 6, widget);
}


void MainWindow::on_add_button_clicked() {
    QString number = number_edit->text();
    QString name = name_edit->text();
    QString email = email_edit->text();
    QString birthday = birthday_edit->text();

    if (number.isEmpty() || name.isEmpty() || email.isEmpty() || birthday.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите все данные");
        return;
    }
    QDate birthday_date = QDate::fromString(birthday, "dd.MM.yyyy");
    if (!birthday_date.isValid()) {
        QMessageBox::warning(this, "Ошибка", "Некорректная дата рождения! \nИспользуйте формат ДД.ММ.ГГГГ");
        return;
    }
    Contact new_contact(number, name, email, birthday_date);
    new_contact.id = contacts.size() + 1;
    contacts.append(new_contact);
    updateTable();
    saveToJson();

    number_edit->clear();
    name_edit->clear();
    email_edit->clear();
    birthday_edit->clear();
}

void MainWindow::on_del_button_clicked(int current_row) {
    if (current_row < 0 || current_row >= contacts.size()) {
        QMessageBox::warning(this, "Ошибка", "Выберите существующий контакт");
        return;
    }
    contacts.removeAt(current_row);
    updateTable();
    saveToJson();
}

void MainWindow::on_edit_button_clicked(int current_row) {

    if (current_row < 0 || current_row >= contacts.size()) {
        QMessageBox::warning(this, "Ошибка", "Выберите существующий контакт");
        return;
    }
    Contact &curr_contact = contacts[current_row];
    number_edit->setText(curr_contact.number);
    name_edit->setText(curr_contact.full_name);
    email_edit->setText(curr_contact.email);
    birthday_edit->setText(curr_contact.birthday.toString("dd.MM.yyyy"));

    contacts.removeAt(current_row);
    updateTable();
}

void MainWindow::on_search_button_clicked() {
    QString search_text = search_edit->text().toLower();

    if (search_text.isEmpty()) {
        for (int i = 0; i < table->rowCount(); i++) {
            table->setRowHidden(i, false);
        }
    }

    for (int i = 0; i < table->rowCount(); i++) {
        bool found = false;
        for (int j = 0; j < 6; j++) {
            QTableWidgetItem *item = table->item(i, j);
            if (item->text().toLower().contains(search_text)) {
                found = true;
                break;
            }
        }
        table->setRowHidden(i, !found);
    }
}

void MainWindow::on_reset_button_clicked() {
    if (default_contacts.isEmpty()) {
        loadDefaultData();
    }
    contacts.clear();
    contacts = default_contacts;
    updateTable();
    saveToJson();
}