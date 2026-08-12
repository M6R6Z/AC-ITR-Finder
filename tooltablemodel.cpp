#include <tooltablemodel.h>

ToolTableModel::ToolTableModel(const std::vector<ElementStruct>& data, QObject* parent) : QAbstractTableModel(parent), m_data(data) {}

int ToolTableModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) return 0;
    return static_cast<int>(m_data.size());
}

int ToolTableModel::columnCount(const QModelIndex &parent) const
{
    if(parent.isValid()) return 0;
    return 3;
}

QVariant ToolTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= static_cast<int>(m_data.size()))
        return QVariant();

    const ElementStruct& el = m_data[index.row()];

    // Qt::DisplayRole - это запрос текста для отрисовки на экране
    if (role == Qt::DisplayRole) {
        if (index.column() == 0) return el.type;       // Первая колонка
        if (index.column() == 1) return el.articul;    // Вторая колонка
    }

    // Qt::UserRole - это наш внутренний запрос. Мы отдаем всю структуру целиком,
    // чтобы ToolFilterProxyModel мог прочитать из нее rawData, textSearchBuffer и numbers.
    if (role == Qt::UserRole) {
        return QVariant::fromValue(el);
    }

    return QVariant();
}

// Задает заголовки столбцов
QVariant ToolTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
        if (section == 0) return "Наименование";
        if (section == 1) return "Артикул";
        if (section == 2) return "Цена";
    }
    return QAbstractTableModel::headerData(section, orientation, role);
}