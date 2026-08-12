#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <structures.h>
#include <filterproxymodel.h>
#include <tooltablemodel.h>
#include <stringtocategory.h>

#include <QMainWindow>
#include <QHeaderView>
#include <QString>
#include <QDebug>
#include <QVariantMap>
#include <QHash>
#include <QSortFilterProxyModel>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QHeaderView>

#include <fstream> //компилятор врет — эта библиотека исользуется в файле mainwindow.cpp
#include <vector>
#include <include/json-develop/include/nlohmann/json.hpp>

using json = nlohmann::json;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
private slots:
    void on_radioButton_clicked();

    void on_radioButton_2_clicked();

    void on_searchButton_clicked();

    void on_categoryComboBox_currentTextChanged(const QString &arg1);

    void on_tableView_clicked(const QModelIndex &index);

private:
    ToolFilterProxyModel *myFilterModel;
    ToolTableModel *mySourceModel;

    void LoadJSON(std::vector<ElementStruct>& outputDatabase, const std::string& filePath, std::vector<std::string>& typesBase);

    void displayElementDetails(const ElementStruct& el);

    /**
     * @brief
     * @param "tools" or "equipment"
     * @return file path
     */
    std::string getPortableJsonPath(std::string catalogType);

    std::vector<ElementStruct>* selectedDatabase = nullptr;
    std::vector<ElementStruct> toolsDatabase;
    std::vector<ElementStruct> equipmentDatabase;

    std::vector<std::string> toolsTypeBase;
    std::vector<std::string> equipmentTypeBase;
    QStringList qList_toolsTypeBase;
    QStringList qList_equipmentTypeBase;

    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
