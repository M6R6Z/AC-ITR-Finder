#ifndef STRINGTOCATEGORY_H
#define STRINGTOCATEGORY_H

#include <QString>
#include <QMap>
enum class Category{
    TokarPlast,
    KanavPlastEGB,
    KanavPlastS,
    KanavPlast,
    RezbPlast,
    VstavkiEXS,
    FrezerPlast,
    MonolitFrez,
    RezboFrez,
    FrezerGolov,
    PlastForSverlSMP,
    MonolitSverl,

    TokarDerzhav,
    KanavDerzhavEGB,
    KanavDerzhavS,
    KanavDerzhav,
    RezbDerzhav,
    OpravEXS,
    FrezerKorpus,
    DiskFrez,
    HvostovikiGolovok,
    KorpusSverl,
    FrezerOprav,
    CangiER,
    CilindrVtulkiGidro,
    ShtrevelBolt,

    Unknown

};
static const  QMap<QString, Category> stringToCategory = {
    {"112 Токарные пластины", Category::TokarPlast},
    {"122 Канавочные пластины EGB", Category::KanavPlastEGB},
    {"122 Канавочные пластины S", Category::KanavPlastS},
    {"122 Канавочные пластины", Category::KanavPlast},
    {"132 Резьбовые пластины", Category::RezbPlast},
    {"142 Вставки EXS", Category::VstavkiEXS},
    {"212 Фрезерные пластины", Category::FrezerPlast},
    {"220 Монолитные фрезы", Category::MonolitFrez},
    {"240 Резьбофрезы", Category::RezboFrez},
    {"250 Фрезерные головки", Category::FrezerGolov},
    {"312 Пластины для сверл СМП", Category::PlastForSverlSMP},
    {"320 Монолитные сверла", Category::MonolitSverl},

    {"111 Токарные державки", Category::TokarDerzhav},
    {"121 Канавочные державки EGB", Category::KanavDerzhavEGB},
    {"121 Канавочные державки S", Category::KanavDerzhavS},
    {"121 Канавочные державки", Category::KanavDerzhav},
    {"131 Резьбовые державки", Category::RezbDerzhav},
    {"140 Номенклатура оправок EXS", Category::OpravEXS},
    {"211 Фрезерные корпуса", Category::FrezerKorpus},
    {"221 Дисковые фрезы", Category::DiskFrez},
    {"251 Хвостовики головок", Category::HvostovikiGolovok},
    {"311 Корпуса сверл", Category::KorpusSverl},
    {"410 Фрезерные оправки", Category::FrezerOprav},
    {"440 Цанги ER", Category::CangiER},
    {"440 Цилиндрические втулки гидро", Category::CilindrVtulkiGidro},
    {"440 Штревельные болты", Category::ShtrevelBolt}
};
#endif // STRINGTOCATEGORY_H
