#include "mainwindow.h"
#include "ui_mainwindow.h"

void MainWindow::LoadJSON(std::vector<ElementStruct>& outputDatabase, const std::string& filePath, std::vector<std::string>& typesBase)
{
    std::ifstream readFile(filePath);
    if(!readFile.is_open())
    {
        qWarning() << "File is not opened!";
        return;
    }

    json j;
    readFile >> j;

    if(j.is_array())
    {
        outputDatabase.clear();
        outputDatabase.reserve(j.size());
        int currentId = 0;

        for(const auto& item : j)
        {
            ElementStruct el;
            el.id = currentId++;

            std::string typeName = item.value<std::string>("Наименование", "Ошибка чтения");
            el.type = QString::fromStdString(typeName);

            //Создаем массив возможных категорий
            std::string categoryName = item.value<std::string>("Категория", "Ошибка чтения");

            //закоментированный ниже код добавляет в список выбора все варианты из наименований
            // if(std::find(typesBase.begin(), typesBase.end(), typeName) == typesBase.end())
            // {
            //     typesBase.push_back(typeName);
            // }

            //добавление списка вариантов для выбора в ComboBox, например "112 Токарные пластины"
            if(std::find(typesBase.begin(), typesBase.end(), categoryName) == typesBase.end())
            {
                typesBase.push_back(categoryName);
            }
            el.category = QString::fromStdString(categoryName);


            std::string articulName = item.value<std::string>("Артикул", "Ошибка чтения");
            el.articul = QString::fromStdString(articulName);

            QStringList searchTerms;
            searchTerms.append(el.type.toLower());

            if (item.contains("Артикул")) {
                QString sku = QString::fromStdString(item["Артикул"].get<std::string>());
                el.rawData["Артикул"] = sku;
                searchTerms.append(sku.toLower());
            }

            if (item.contains("Цена и наличие")) {
                el.rawData["Цена и наличие"] = QString::fromStdString(item["Цена и наличие"].get<std::string>());
            }
            if (item.contains("Сопутствующие документы/ссылки")) {
                el.rawData["Ссылка"] = QString::fromStdString(item["Сопутствующие документы/ссылки"].get<std::string>());
            }

            //Содержание технических характеристик
            if(item.contains("Технические характеристики") && item["Технические характеристики"].is_object())
            {
                auto techProps = item["Технические характеристики"];
                QVariantMap qTechMap; // Для сохранения внутренней структуры в rawData

                for (auto& [key, value] : techProps.items()) {
                    QString qKey = QString::fromStdString(key);

                    if (value.is_number()) {
                        double numVal = value.get<double>();
                        qTechMap[qKey] = numVal;

                        // Ключ приводим к нижнему регистру для удобства UI поиска (например: "dc", "lu")
                        el.numbers[qKey.toLower()] = numVal;
                    }
                    else if (value.is_string()) {
                        QString strVal = QString::fromStdString(value.get<std::string>());
                        qTechMap[qKey] = strVal;

                        el.textInformation[qKey] = strVal.toLower();
                        //qDebug() << qKey << ": " << strVal;
                        // Текстовые характеристики (например, "3xD", "цилиндрический хвостовик") отправляем в поисковую строку
                        searchTerms.append(strVal.toLower());
                    }
                    else if (value.is_boolean()) {
                        bool boolVal = value.get<bool>();
                        qTechMap[qKey] = boolVal;
                        searchTerms.append(boolVal ? "true" : "false");
                    }
                }
                el.rawData["Технические характеристики"] = qTechMap;
            }
            // Склеиваем все текстовые параметры элемента в единый буфер поиска
            // el.textSearchBuffer = searchTerms.join(" ");
            outputDatabase.push_back(std::move(el));
        }
    }
}

std::string MainWindow::getPortableJsonPath(std::string catalogType)
{
    // 1. Получаем директорию, откуда запущен .exe
    QDir appDir(QCoreApplication::applicationDirPath());

    // 2. Обрабатываем особенность запуска из Qt Creator во время разработки.
    // Факт: qmake часто собирает .exe во вложенные папки debug/release.
    // Нам нужно подняться на уровень выше, чтобы оказаться в корне сборки.
    if (appDir.dirName().toLower() == "debug" || appDir.dirName().toLower() == "release") {
        appDir.cdUp();
    }

    if(catalogType == "tools")
    {
        catalogType = "tools_catalog.json";
    }else if(catalogType == "equipment")
    {
        catalogType = "equipment_catalog.json";
    }

    std::string bufferPath = "include/JSON-files/" + catalogType;

    QString jsonPath = appDir.absoluteFilePath(QString::fromStdString(bufferPath));

    if (!QFile::exists(jsonPath)) {
        qWarning() << "Файл базы данных не найден по пути:" << jsonPath;
        // Здесь можно показать предупреждение пользователю
    }
    return jsonPath.toStdString();
}

//============================================================================================================

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->radioButton->setChecked(true);

    //Чтение файлов
    LoadJSON(toolsDatabase, getPortableJsonPath("tools"), toolsTypeBase);
    LoadJSON(equipmentDatabase, getPortableJsonPath("equipment"), equipmentTypeBase);

    //Только после того как прочитали файл транслируем в QStringList категории
    qList_equipmentTypeBase.reserve(equipmentTypeBase.size());
    qList_toolsTypeBase.reserve(toolsTypeBase.size());
    for(const auto& str : toolsTypeBase)
    {
        qList_toolsTypeBase.append(QString::fromStdString(str));
        //qDebug()<<QString::fromStdString(str);
    }
    for(const auto& str : equipmentTypeBase)
    {
        qList_equipmentTypeBase.append(QString::fromStdString(str));
        //qDebug()<<QString::fromStdString(str);
    }

    //Предварительный выбор
    selectedDatabase = &toolsDatabase;
    ui->categoryComboBox->clear();
    ui->categoryComboBox->addItems(qList_toolsTypeBase);

    // 1. Создаем исходную модель данных (оборачиваем массив)
    mySourceModel = new ToolTableModel(*selectedDatabase, this);

    // 2. Создаем наш кастомный фильтр
    myFilterModel = new ToolFilterProxyModel(this);

    // 3. Устанавливаем исходную модель как источник данных для фильтра
    myFilterModel->setSourceModel(mySourceModel);

    // 4. Передаем фильтр в визуальную таблицу (QTableView)
    ui->tableView->setModel(myFilterModel);



    //ВИД ТАБЛИЦЫ
    // Получаем указатель на горизонтальный заголовок таблицы
    QHeaderView *header = ui->tableView->horizontalHeader();

    //скрыть номера справа
    ui->tableView->verticalHeader()->setVisible(false);

    // Столбец 0 (Наименование) - заставляем растягиваться на свободное место
    header->setSectionResizeMode(0, QHeaderView::Stretch);

    // Столбец 1 (Артикул) - также растягивается на свободное место
    header->setSectionResizeMode(1, QHeaderView::Stretch);

    // Столбец 2 (Цена) - делаем компактным
    // Вариант А: Ширина подстраивается точно под длину самого длинного текста в столбце (цифры цены)
    header->setSectionResizeMode(2, QHeaderView::ResizeToContents);

    /*
// Вариант Б: Если хочешь задать ширину третьего столбца фиксированной в пикселях
header->setSectionResizeMode(2, QHeaderView::Fixed);
ui->tableView->setColumnWidth(2, 100); // 100 пикселей
*/
}



MainWindow::~MainWindow()
{
    delete ui;
}



//--------------------------------------------------------------------------------------------

void MainWindow::on_radioButton_clicked()
{
    if(ui->radioButton->isChecked())
    {
        selectedDatabase = &toolsDatabase;
        qDebug("инструмент");
        ui->categoryComboBox->clear();
        ui->categoryComboBox->addItems(qList_toolsTypeBase);
    }
}


void MainWindow::on_radioButton_2_clicked()
{
    if(ui->radioButton_2->isChecked())
    {
        selectedDatabase = &equipmentDatabase;
        qDebug("оснастка");
        ui->categoryComboBox->clear();
        ui->categoryComboBox->addItems(qList_equipmentTypeBase);
    }
}

void MainWindow::on_searchButton_clicked()
{
    SearchCriteria criteria;

    //в критерий поиска записывается выбранная категория
    criteria.category = ui->categoryComboBox->currentText();

    //Собираем введенные данные
    switch(stringToCategory.value(ui->categoryComboBox->currentText(), Category::Unknown))
    {
        case Category::TokarPlast :
        {
            QString searchCriteria1 = ui->lineEdit_1->text();
            if(!searchCriteria1.isEmpty()) { criteria.textValues["CODE"] = searchCriteria1.toLower(); }
        } break;

        case Category::KanavPlastEGB :
        {

        }break;

        case Category::KanavPlastS :
        {

        }break;

        case Category::KanavPlast :
        {

        }break;

        case Category::RezbPlast :
        {

        }break;

        case Category::MonolitSverl :
        {

        }break;

        case Category::Unknown :
        {
            qDebug() << "ERROR unknown category!";
        }break;

    }

    //меняем источник
    delete mySourceModel;
    mySourceModel = nullptr;
    mySourceModel = new ToolTableModel(*selectedDatabase, this);
    myFilterModel->setSourceModel(mySourceModel);

    myFilterModel->setSearchCriteria(criteria);
}


void MainWindow::on_categoryComboBox_currentTextChanged(const QString &arg1)
{
    ui->lineEdit_1->clear();
    ui->lineEdit_1->setPlaceholderText("");
    switch(stringToCategory.value(arg1, Category::Unknown))
    {
    case Category::TokarPlast :
        qDebug() << "112 Токарные пластины";
        ui->lineEdit_1->setPlaceholderText("Введите код пластины");
        break;
    }
}

void MainWindow::displayElementDetails(const ElementStruct& el)
{
    // Очищаем старые данные
    ui->detailsTable->clearContents();
    ui->detailsTable->setRowCount(0);

    // Задаем 2 колонки: Характеристика и Значение
    ui->detailsTable->setColumnCount(2);
    ui->detailsTable->setHorizontalHeaderLabels({"Параметр", "Значение"});

    int row = 0;

    // Вспомогательная лямбда-функция для добавления строк, чтобы избежать дублирования кода
    auto addRowToTable = [&](const QString& key, const QString& value) {
        ui->detailsTable->insertRow(row);

        QTableWidgetItem *keyItem = new QTableWidgetItem(key);
        keyItem->setFlags(keyItem->flags() ^ Qt::ItemIsEditable);

        QTableWidgetItem *valItem = new QTableWidgetItem(value);
        valItem->setFlags(valItem->flags() ^ Qt::ItemIsEditable);

        ui->detailsTable->setItem(row, 0, keyItem);
        ui->detailsTable->setItem(row, 1, valItem);
        row++;
    };

    // Итерируемся по словарю с данными
    for (auto it = el.rawData.constBegin(); it != el.rawData.constEnd(); ++it) {

        // Проверяем, является ли текущее значение вложенным словарем (QVariantMap)
        if (it.value().userType() == QMetaType::QVariantMap) {

            QVariantMap nestedMap = it.value().toMap();

            // Распаковываем вложенный словарь технических характеристик
            for (auto nestedIt = nestedMap.constBegin(); nestedIt != nestedMap.constEnd(); ++nestedIt) {
                addRowToTable(nestedIt.key(), nestedIt.value().toString());
            }
        }
        else {
            // Если это обычная строка или число (Артикул, Ссылка и т.д.)
            addRowToTable(it.key(), it.value().toString());
        }
    }

    // Настройка ширины столбцов
    QHeaderView* header = ui->detailsTable->horizontalHeader();

    // Первый столбец подстраивается под длину текста
    header->setSectionResizeMode(0, QHeaderView::ResizeToContents);

    // Второй столбец растягивается на всю оставшуюся ширину
    header->setSectionResizeMode(1, QHeaderView::Stretch);
}

void MainWindow::on_tableView_clicked(const QModelIndex &index)
{
    if (!index.isValid()) return;

    // Преобразуем индекс отфильтрованной таблицы в индекс реальной базы данных
    QModelIndex sourceIndex = myFilterModel->mapToSource(index);

    // Получаем строку (индекс элемента в векторе)
    int row = sourceIndex.row();

    // Берем нужный элемент из базы (предполагается, что мы ищем в toolsDatabase)
    const ElementStruct& selectedElement = selectedDatabase->at(row);

    // Передаем данные для отображения
    displayElementDetails(selectedElement);
}

