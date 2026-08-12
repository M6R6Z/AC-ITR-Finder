#ifndef TOOLTABLEMODEL_H
#define TOOLTABLEMODEL_H

#include <structures.h>

#include <QAbstractTableModel>
//#include <vector>

class ToolTableModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    // Передаем ссылку (const std::vector&), чтобы не копировать весь массив в памяти
    explicit ToolTableModel(const std::vector<ElementStruct>& data, QObject *parent = nullptr);

    // Обязательные методы для переопределения
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
private:
    const std::vector<ElementStruct>& m_data; // Ссылка на оригинальную базу
};

#endif // TOOLTABLEMODEL_H
