#ifndef TOOLFILTERPROXYMODEL_H
#define TOOLFILTERPROXYMODEL_H

#include <structures.h>
#include <QSortFilterProxyModel>
#include <QString>
#include <QHash>
#include <QPair>

class ToolFilterProxyModel : public QSortFilterProxyModel
{
    Q_OBJECT
public:
    ToolFilterProxyModel(QObject* parent = nullptr) : QSortFilterProxyModel(parent) {}

    void setSearchCriteria(const SearchCriteria& criteria)
    {
        // 1. Уведомляем движок Qt о том, что сейчас будут изменены параметры фильтрации
        beginFilterChange();

        // 2. Применяем новые критерии (записываем их в переменную класса)
        m_criteria = criteria;

        // 3. Уведомляем об окончании изменений. Именно в этот момент Qt запустит
        //    повторную фильтрацию и обновит интерфейс.
        endFilterChange();
    }

protected:
    bool filterAcceptsRow(int source_row, const QModelIndex &source_parent) const override {
        // 1. Получаем индекс в исходной модели
        QModelIndex index = sourceModel()->index(source_row, 0, source_parent);

        // 2. Получаем структуру ElementStruct из исходной модели
        // (Требуется, чтобы исходная табличная модель возвращала структуру через кастомную роль, например Qt::UserRole)
        QVariant data = sourceModel()->data(index, Qt::UserRole);

        if (!data.canConvert<ElementStruct>()) {
            return false; // Нет точных данных
        }

        ElementStruct el = data.value<ElementStruct>();

        // 3. Проверка категории (типа инструмента/оснастки)
        if (!el.category.isEmpty() && el.category != m_criteria.category) {
            //qDebug() << "отсеяно: " << el.category;
            return false;
        }
        //----------------------------------------------------------------------------
        // if(el.category != m_criteria.category)
        // {
        //     return false;
        // }
        //-------------------------------------------------------------------------------

        // 4. Полнотекстовый поиск по всем текстовым параметрам
        // if (!m_criteria.searchText.isEmpty()) {
        //     // Ищем введенный текст в заранее подготовленном буфере textSearchBuffer
        //     if (!el.textSearchBuffer.contains(m_criteria.searchText, Qt::CaseInsensitive)) {
        //         return false;
        //     }
        // }

        // ?. Поиск по текствым параметрам
        for(auto it = m_criteria.textValues.constBegin(); it != m_criteria.textValues.constEnd(); ++it)
        {
            QString paramName1 = it.key();
            QString paramName2 = paramName1 + ":"; //Проверка если вдруг параметр стоит с двоеточием

            if(!el.textInformation.contains(paramName1) && !el.textInformation.contains(paramName2))
            {
                //qDebug() << paramName;
                // for(auto it2 = el.textInformation.constBegin(); it2 != el.textInformation.constEnd(); ++it2)
                // {
                //     qDebug() << it.key();
                // }
                return false;
            }
            if(!el.textInformation.value(paramName1).contains(it.value().toLower()) && !el.textInformation.value(paramName2).contains(it.value().toLower()))
            {
                //qDebug() << el.textInformation.value(paramName1);
                return false;
            }
        }

        // // 5. Поиск по числовым параметрам (ISO-параметры)
        // // Проверяем QHash<QString, double> numbers
        // for (auto it = m_criteria.numericRanges.constBegin(); it != m_criteria.numericRanges.constEnd(); ++it) {
        //     QString paramName = it.key();

        //     // Если у инструмента вообще нет искомого параметра, отсеиваем его
        //     // if (!el.numbers.contains(paramName)) {
        //     //     return false;
        //     // }

        //     // Проверяем попадание в заданный диапазон
        //     double toolValue = el.numbers.value(paramName);
        //     if ( qAbs(toolValue - it.value()) < 0.001) {
        //         return false;
        //     }
        // }

        // Если элемент прошел все проверки (совпали все поля), возвращаем true
        return true;
    }

private:
    SearchCriteria m_criteria;
};
#endif // TOOLFILTERPROXYMODEL_H