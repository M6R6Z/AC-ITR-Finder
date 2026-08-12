#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <QString>
#include <QVariantMap>
#include <QHash>
#include <QMetaType>

struct ElementStruct{
    int id;
    QString type;
    QString category;
    QString articul;
    QVariantMap rawData; //информация для вывода на экран

    // QString textSearchBuffer;   // Сюда пойдут Наименование, Артикул, CTPT, ADINTMS, ULDR и т.д.
    QHash<QString, QString> textInformation;
    QHash<QString, double> numbers; // Сюда пойдут числовые ISO-параметры (DC, LU, DCONMS, OAL, LF)
};

struct SearchCriteria {
    QString type; // пока не используется
    QString category; // указывает на исходный файл
    //QString searchText;
    QHash<QString, double> numericRanges; //числовые параметры
    QHash<QString, QString> textValues; //текстовые параметры
};
Q_DECLARE_METATYPE(ElementStruct)

#endif // STRUCTURES_H
